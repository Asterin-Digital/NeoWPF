#include <NeoWPF/Platform/Android/AHost.h>

#include <NeoWPF/Core/Application/Application.h>
#include <NeoWPF/Core/Application/Startup/EntryRunner.h>
#include <NeoWPF/Diagnostics/Logger.h>
#include <NeoWPF/Platform/Android/AEnvironment.h>
#include <NeoWPF/Platform/Android/APlatform.h>
#include <NeoWPF/Platform/PlatformRegistry.h>

#include <android/native_window_jni.h>

#include <exception>
#include <chrono>
#include <memory>
#include <mutex>
#include <thread>
#include <utility>

namespace NeoWPF::Platform::Android {
namespace {

APlatform* CurrentAndroidPlatform() noexcept
{
    return dynamic_cast<APlatform*>(NeoWPF::Platform::CurrentPlatform());
}

AWindowing* CurrentAndroidWindowing() noexcept
{
    auto* const platform = CurrentAndroidPlatform();
    return platform
        ? &static_cast<AWindowing&>(platform->Windowing())
        : nullptr;
}

}

AHost::AHost(
    jlong handle,
    JavaVM* javaVm,
    jobject activity,
    jclass bridgeClass,
    jmethodID finishActivityMethod,
    std::filesystem::path applicationDataDirectory,
    NeoWPF::Result<std::optional<std::string>> dataUri,
    int densityDpi)
    : m_handle(handle),
      m_javaVm(javaVm),
      m_activity(activity),
      m_bridgeClass(bridgeClass),
      m_finishActivityMethod(finishActivityMethod),
      m_applicationDataDirectory(std::move(applicationDataDirectory)),
      m_dataUri(std::move(dataUri)),
      m_initialDensityDpi(densityDpi)
{
}

AHost::~AHost()
{
    if (m_applicationThread.joinable()) {
        std::terminate();
    }
}

bool AHost::Start() noexcept
{
    std::unique_lock<std::mutex> startLock(m_startMutex);
    const auto releaseQueuedWindows = [this] {
        for (const auto& event : m_pendingEvents) {
            if (event.type == PendingEventType::SurfaceAvailable &&
                event.nativeWindow) {
                ANativeWindow_release(event.nativeWindow);
            }
        }
        m_pendingEvents.clear();
    };

    try {
        auto platform = std::make_unique<APlatform>(m_applicationDataDirectory);
        auto* const androidPlatform = platform.get();
        NeoWPF::Platform::RegisterPlatform(std::move(platform));
        auto& windowing =
            static_cast<AWindowing&>(androidPlatform->Windowing());
        if (!windowing.SetDensityDpi(m_initialDensityDpi)) {
            NeoWPF::Diagnostics::Catastrophic(
                "Android host received an invalid initial display density");
            NeoWPF::Platform::RegisterPlatform(nullptr);
            releaseQueuedWindows();
            m_startFailed = true;
            return false;
        }

        while (!m_pendingEvents.empty()) {
            PendingEvent event = std::move(m_pendingEvents.front());
            m_pendingEvents.pop_front();
            if (!ApplyEvent(event)) {
                NeoWPF::Diagnostics::Catastrophic(
                    "Android pending host event could not be applied");
                NeoWPF::Platform::RegisterPlatform(nullptr);
                releaseQueuedWindows();
                m_startFailed = true;
                return false;
            }
        }

        if (!m_lifecycle.ActivatePendingStart()) {
            NeoWPF::Platform::RegisterPlatform(nullptr);
            m_startFailed = true;
            return false;
        }

        m_applicationThread = std::thread(&AHost::RunApplication, this);
        m_started = true;
        return true;
    } catch (const std::exception& exception) {
        NeoWPF::Diagnostics::Catastrophic(
            "Failed to start the Android application thread: %s", exception.what());
    } catch (...) {
        NeoWPF::Diagnostics::Catastrophic(
            "Failed to start the Android application thread");
    }

    NeoWPF::Platform::RegisterPlatform(nullptr);
    releaseQueuedWindows();
    m_startFailed = true;
    return false;
}

bool AHost::SurfaceChanged(
    JNIEnv* environment, jlong surfaceLeaseId, jobject surface,
    int width, int height) noexcept
{
    if (!environment || !surface || surfaceLeaseId <= 0) {
        return false;
    }

    ANativeWindow* const nativeWindow =
        ANativeWindow_fromSurface(environment, surface);
    if (!nativeWindow) {
        AClearPendingException(environment, "ANativeWindow_fromSurface");
        NeoWPF::Diagnostics::Catastrophic(
            "Android could not acquire the surface native window");
        return false;
    }

    if (width <= 0) {
        width = ANativeWindow_getWidth(nativeWindow);
    }
    if (height <= 0) {
        height = ANativeWindow_getHeight(nativeWindow);
    }

    bool insertedLease = false;
    try {
        std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
        insertedLease =
            m_surfaceLeases.insert(surfaceLeaseId).second;
    } catch (const std::exception& exception) {
        ANativeWindow_release(nativeWindow);
        NeoWPF::Diagnostics::Catastrophic(
            "Android surface lease tracking failed: %s", exception.what());
        return false;
    } catch (...) {
        ANativeWindow_release(nativeWindow);
        NeoWPF::Diagnostics::Catastrophic(
            "Android surface lease tracking failed");
        return false;
    }

    PendingEvent event;
    event.surfaceLeaseId = surfaceLeaseId;
    event.width = width > 0 ? static_cast<unsigned int>(width) : 0u;
    event.height = height > 0 ? static_cast<unsigned int>(height) : 0u;
    if (insertedLease) {
        event.type = PendingEventType::SurfaceAvailable;
        event.nativeWindow = nativeWindow;
    } else {
        ANativeWindow_release(nativeWindow);
        event.type = PendingEventType::SurfaceResized;
    }

    const bool queued = QueueEvent(std::move(event));
    if (!queued) {
        if (insertedLease) {
            std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
            m_surfaceLeases.erase(surfaceLeaseId);
        }
    }
    return queued;
}

bool AHost::QueueEvent(PendingEvent event) noexcept
{
    std::lock_guard<std::mutex> lock(m_startMutex);
    if (m_startFailed) {
        if (event.type == PendingEventType::SurfaceAvailable &&
            event.nativeWindow) {
            ANativeWindow_release(event.nativeWindow);
        }
        return false;
    }

    if (m_started) {
        return ApplyEvent(event);
    }

    ANativeWindow* const nativeWindow = event.nativeWindow;
    const bool ownsNativeWindow =
        event.type == PendingEventType::SurfaceAvailable && nativeWindow;
    try {
        m_pendingEvents.push_back(std::move(event));
        return true;
    } catch (const std::exception& exception) {
        if (ownsNativeWindow) {
            ANativeWindow_release(nativeWindow);
        }
        NeoWPF::Diagnostics::Catastrophic(
            "Android pending host event enqueue failed: %s", exception.what());
    } catch (...) {
        if (ownsNativeWindow) {
            ANativeWindow_release(nativeWindow);
        }
        NeoWPF::Diagnostics::Catastrophic(
            "Android pending host event enqueue failed");
    }
    return false;
}

bool AHost::ApplyEvent(const PendingEvent& event) noexcept
{
    auto* const windowing = CurrentAndroidWindowing();
    if (!windowing) {
        if (event.type == PendingEventType::SurfaceAvailable &&
            event.nativeWindow) {
            ANativeWindow_release(event.nativeWindow);
        }
        return false;
    }

    switch (event.type) {
    case PendingEventType::SurfaceAvailable:
        return windowing->QueueSurfaceAvailable(
            event.nativeWindow,
            m_handle,
            static_cast<std::uint64_t>(event.surfaceLeaseId),
            event.width,
            event.height);
    case PendingEventType::SurfaceDestroyed:
        return windowing->QueueSurfaceDestroyed(
            static_cast<std::uint64_t>(event.surfaceLeaseId));
    case PendingEventType::SurfaceResized:
        return windowing->QueueSurfaceResized(
            static_cast<std::uint64_t>(event.surfaceLeaseId),
            event.width,
            event.height);
    case PendingEventType::DensityChanged:
        return windowing->SetDensityDpi(event.densityDpi);
    }
    return false;
}

bool AHost::SurfaceDestroyed(jlong surfaceLeaseId) noexcept
{
    if (surfaceLeaseId <= 0) {
        NeoWPF::Diagnostics::LogWarn(
            "Rejected Android surface-destroy callback with invalid lease %lld",
            static_cast<long long>(surfaceLeaseId));
        return false;
    }
    PendingEvent event;
    event.type = PendingEventType::SurfaceDestroyed;
    event.surfaceLeaseId = surfaceLeaseId;
    return QueueEvent(std::move(event));
}

bool AHost::SurfaceLeaseReleased(jlong surfaceLeaseId) noexcept
{
    if (surfaceLeaseId <= 0) {
        return false;
    }

    std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
    return m_surfaceLeases.erase(surfaceLeaseId) != 0;
}

void AHost::DensityChanged(int densityDpi) noexcept
{
    PendingEvent event;
    event.type = PendingEventType::DensityChanged;
    event.densityDpi = densityDpi;
    if (!QueueEvent(std::move(event))) {
        NeoWPF::Diagnostics::Catastrophic(
            "Android reported an invalid display density");
    }
}

bool AHost::Destroy(JNIEnv* environment) noexcept
{
    if (!environment) {
        NeoWPF::Diagnostics::Catastrophic(
            "Android host destruction requires a live JNI environment");
        return false;
    }

    m_lifecycle.BeginDestroy();
    return true;
}

void AHost::ReapApplication() noexcept
{
    m_lifecycle.WaitForCallbackDrain();

    bool started = false;
    {
        std::lock_guard<std::mutex> lock(m_startMutex);
        started = m_started;
    }

    if (started) {
        if (auto* const platform = CurrentAndroidPlatform()) {
            platform->Windowing().RequestQuit(0);
        } else {
            NeoWPF::Diagnostics::Catastrophic(
                "Android host retirement could not find its platform");
        }
    } else {
        std::lock_guard<std::mutex> lock(m_startMutex);
        for (const auto& event : m_pendingEvents) {
            if (event.type == PendingEventType::SurfaceAvailable &&
                event.nativeWindow) {
                ANativeWindow_release(event.nativeWindow);
            }
        }
        m_pendingEvents.clear();
    }

    m_lifecycle.MarkRetirementPumpRequested();
    if (!started) {
        m_lifecycle.MarkThreadFinished();
    }
    m_lifecycle.WaitForRetirement();

    if (started && m_applicationThread.joinable()) {
        for (;;) {
            try {
                m_applicationThread.join();
                break;
            } catch (const std::exception& exception) {
                NeoWPF::Diagnostics::Catastrophic(
                    "Android application thread join retry: %s", exception.what());
            } catch (...) {
                NeoWPF::Diagnostics::Catastrophic(
                    "Android application thread join retry");
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }

    if (started) {
        NeoWPF::Platform::RegisterPlatform(nullptr);
    }

    for (;;) {
        AEnvironment attachedEnvironment(m_javaVm);
        JNIEnv* const environment = attachedEnvironment.Get();
        if (!environment) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            continue;
        }

        ReleaseJavaReferences(environment);
        break;
    }

    m_lifecycle.MarkDestroyed();
    FinalizeAHost(m_handle);
}

jlong AHost::Handle() const noexcept
{
    return m_handle;
}

AHostLifecycle& AHost::Lifecycle() noexcept
{
    return m_lifecycle;
}

void AHost::RunApplication() noexcept
{
    int exitCode = 1;
    try {
        exitCode = NeoWPF::Core::EntryRunner::Run(
            NeoWPF::Success<std::vector<std::wstring>>{
                std::vector<std::wstring>{}},
            std::move(m_dataUri),
            NeoWPF::Success<std::filesystem::path>{std::filesystem::path{}});
    } catch (const std::exception& exception) {
        NeoWPF::Diagnostics::Catastrophic(
            "Android entry runner failed: %s", exception.what());
        try {
            NeoWPF::Core::Application::Shutdown();
        } catch (...) {
            NeoWPF::Diagnostics::Catastrophic(
                "Android fallback application shutdown failed");
        }
    } catch (...) {
        NeoWPF::Diagnostics::Catastrophic(
            "Android entry runner failed with an unknown exception");
        try {
            NeoWPF::Core::Application::Shutdown();
        } catch (...) {
            NeoWPF::Diagnostics::Catastrophic(
                "Android fallback application shutdown failed");
        }
    }

    NeoWPF::Diagnostics::LogInfo(
        "Android application entry completed with exit code %d", exitCode);
    if (m_lifecycle.CompleteApplication() && m_lifecycle.BeginCallback()) {
        RequestFinishActivity();
        m_lifecycle.EndCallback();
    }
    m_lifecycle.MarkThreadFinished();
}

void AHost::RequestFinishActivity() noexcept
{
    AEnvironment attachedEnvironment(m_javaVm);
    JNIEnv* const environment = attachedEnvironment.Get();
    if (!environment || !m_bridgeClass || !m_activity || !m_finishActivityMethod) {
        NeoWPF::Diagnostics::Catastrophic(
            "Android Activity finish could not attach to the Java VM");
        return;
    }

    environment->CallStaticVoidMethod(
        m_bridgeClass, m_finishActivityMethod, m_activity);
    AClearPendingException(environment, "NativeBridge.finishActivity");
}

void AHost::ReleaseJavaReferences(JNIEnv* environment) noexcept
{
    if (m_javaReferencesReleased || !environment) {
        return;
    }

    if (m_activity) {
        environment->DeleteGlobalRef(m_activity);
        m_activity = nullptr;
    }
    if (m_bridgeClass) {
        environment->DeleteGlobalRef(m_bridgeClass);
        m_bridgeClass = nullptr;
    }
    m_javaReferencesReleased = true;
}

bool AHost::FailPendingStart() noexcept
{
    {
        std::lock_guard<std::mutex> lock(m_startMutex);
        if (m_startFailureHandled) {
            return true;
        }

        m_startFailureHandled = true;
        m_startFailed = true;
        for (const auto& event : m_pendingEvents) {
            if (event.type == PendingEventType::SurfaceAvailable &&
                event.nativeWindow) {
                ANativeWindow_release(event.nativeWindow);
            }
        }
        m_pendingEvents.clear();
    }

    bool releasesQueued = true;
    {
        std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
        for (const jlong surfaceLeaseId : m_surfaceLeases) {
            if (!AQueueSurfaceLeaseRelease(m_handle, surfaceLeaseId)) {
                NeoWPF::Diagnostics::Catastrophic(
                    "Android failed to release a surface lease after host startup failed");
                releasesQueued = false;
            }
        }
    }

    RequestFinishActivity();
    return releasesQueued;
}

}
