/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/Platform/Android/AHost.h>

#include <NeoWPF/Core/Application/Application.h>
#include <NeoWPF/Core/Application/Startup/EntryRunner.h>
#include <NeoWPF/Diagnostics/Logger.h>
#include <NeoWPF/Platform/Android/AEnvironment.h>
#include <NeoWPF/Platform/Android/APlatform.h>
#include <NeoWPF/Platform/PlatformRegistry.h>

#include <android/native_window_jni.h>

#include <chrono>
#include <exception>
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

    for (;;) {
        jlong surfaceLeaseId = 0;
        {
            std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
            for (const jlong leaseId : m_surfaceLeases) {
                if (!m_surfaceReleaseRequestsQueued.contains(leaseId)) {
                    surfaceLeaseId = leaseId;
                    break;
                }
            }
        }
        if (surfaceLeaseId == 0) {
            break;
        }
        if (!SurfaceDestroyed(surfaceLeaseId)) {
            NeoWPF::Diagnostics::Catastrophic(
                "Android host retirement could not queue a surface lease release");
            break;
        }
    }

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
