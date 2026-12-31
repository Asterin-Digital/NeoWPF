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
#include <NeoWPF/Platform/Android/AHostCoordinator.h>
#include <NeoWPF/Platform/Android/APlatform.h>
#include <NeoWPF/Platform/PlatformRegistry.h>

#include <android/native_window_jni.h>

#include <exception>
#include <memory>
#include <mutex>
#include <thread>
#include <utility>

namespace NeoWPF::Platform::Android {
namespace {

APlatform* CurrentAndroidPlatform() noexcept
{
    // the coordinator owns the process slot, so this should only be the active host
    return dynamic_cast<APlatform*>(NeoWPF::Platform::CurrentPlatform());
}

}

AHost::AHost(
    jlong handle,
    std::filesystem::path applicationDataDirectory,
    NeoWPF::Result<std::optional<std::string>> dataUri,
    int densityDpi)
    : m_handle(handle),
      m_applicationDataDirectory(std::move(applicationDataDirectory)),
      m_dataUri(std::move(dataUri)),
      m_initialDensityDpi(densityDpi)
{
    // activity references live with the coordinator, not with this app-thread owner
}

AHost::~AHost()
{
    // a joinable thread here means the reaper never finished its part
    if (m_applicationThread.joinable()) {
        std::terminate();
    }
}

bool AHost::Start() noexcept
{
    // callbacks can queue early events, so keep them out until setup and replay are done
    std::unique_lock<std::mutex> startLock(m_startMutex);
    const auto releaseQueuedWindows = [this] {
        // each queued surface event owns one ANativeWindow reference
        for (const auto& event : m_pendingEvents) {
            if (event.type == PendingEventType::SurfaceAvailable &&
                event.nativeWindow) {
                ANativeWindow_release(event.nativeWindow);
            }
        }
        m_pendingEvents.clear();
    };

    try {
        auto platform = std::make_unique<APlatform>(
            m_applicationDataDirectory, &m_lifecycle);
        auto* const androidPlatform = platform.get();
        NeoWPF::Platform::RegisterPlatform(std::move(platform));
        auto& windowing =
            static_cast<AWindowing&>(androidPlatform->Windowing());
        // density has to be ready before the first surface gets applied
        if (!windowing.SetDensityDpi(m_initialDensityDpi)) {
            NeoWPF::Diagnostics::Catastrophic(
                "Android host received an invalid initial display density");
            NeoWPF::Platform::RegisterPlatform(nullptr);
            releaseQueuedWindows();
            m_startFailed = true;
            return false;
        }

        // onCreate may have queued surfaces before this host got the process slot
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

        // after activation, callbacks can go straight to the live platform
        if (!m_lifecycle.ActivatePendingStart()) {
            NeoWPF::Platform::RegisterPlatform(nullptr);
            m_startFailed = true;
            return false;
        }

        // the platform and its early events are ready before Entry starts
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

    // startup failed, undo platform registration and drop refs still in the queue
    NeoWPF::Platform::RegisterPlatform(nullptr);
    releaseQueuedWindows();
    m_startFailed = true;
    return false;
}

bool AHost::Destroy() noexcept
{
    // duplicate activity teardown is already covered by the first close
    if (m_lifecycle.GetState() == AHostLifecycle::State::Retiring) {
        return true;
    }

    return m_lifecycle.BeginDestroy();
}

bool AHost::BeginRetirement() noexcept
{
    // get every accepted surface into the retirement path before setting the quit fence
    for (;;) {
        jlong surfaceLeaseId = 0;
        {
            std::lock_guard<std::mutex> startLock(m_startMutex);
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

        bool queued = false;
        {
            std::lock_guard<std::mutex> startLock(m_startMutex);
            // this helper also covers pending hosts, they have no event pump yet
            queued = QueueSurfaceRetirementLocked(surfaceLeaseId);
        }
        if (!queued) {
            NeoWPF::Diagnostics::Catastrophic(
                "Android host retirement could not queue a surface lease release");
            return false;
        }
    }

    // a pending host has no event pump to consume its buffered surface events
    bool started = false;
    {
        std::lock_guard<std::mutex> lock(m_startMutex);
        started = m_started;
    }

    if (started) {
        if (auto* const platform = CurrentAndroidPlatform()) {
            // requesting quit fences the events above, so it has to stay last
            platform->Windowing().RequestQuit(0);
        } else {
            NeoWPF::Diagnostics::Catastrophic(
                "Android host retirement could not find its platform");
            return false;
        }
    } else {
        // native windows can go now, but kotlin still needs the release command and ack
        std::lock_guard<std::mutex> lock(m_startMutex);
        for (const auto& event : m_pendingEvents) {
            if (event.type == PendingEventType::SurfaceAvailable &&
                event.nativeWindow) {
                ANativeWindow_release(event.nativeWindow);
            }
        }
        m_pendingEvents.clear();
        m_lifecycle.MarkApplicationNotStarted();
        m_lifecycle.MarkRendererCompleted();
        m_lifecycle.MarkThreadFinished();
        m_lifecycle.MarkThreadJoined();
    }

    // the coordinator can observe completion now without waiting on this method
    m_lifecycle.MarkRetirementPumpRequested();
    return true;
}

bool AHost::JoinApplicationThread() noexcept
{
    // only the separate reaper calls this, the coordinator pump must stay free
    if (!m_applicationThread.joinable()) {
        return false;
    }

    try {
        m_applicationThread.join();
        return true;
    } catch (const std::exception& exception) {
        NeoWPF::Diagnostics::Catastrophic(
            "Android application thread join failed: %s", exception.what());
    } catch (...) {
        NeoWPF::Diagnostics::Catastrophic(
            "Android application thread join failed");
    }
    return false;
}

bool AHost::HasApplicationThread() const noexcept
{
    return m_applicationThread.joinable();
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
    // the entry runner owns app startup and shutdown, exceptions still need a cleanup pass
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

    // entry can fail before the platform runner starts, then there is no renderer left to wait for
    if (!m_lifecycle.GetSnapshot().rendererCompleted) {
        m_lifecycle.MarkRendererCompleted();
    }

    NeoWPF::Diagnostics::LogInfo(
        "Android application entry completed with exit code %d", exitCode);
    // only an app that ended on its own should ask android to finish this activity
    if (m_lifecycle.CompleteApplication() && m_lifecycle.BeginCallback()) {
        RequestFinishActivity();
        m_lifecycle.EndCallback();
    }
    // this wakes the coordinator, renderer, leases, and the join still have their own gates
    m_lifecycle.MarkThreadFinished();
}

void AHost::RequestFinishActivity() noexcept
{
    if (!AGetHostCoordinator().FinishActivity(m_handle)) {
        NeoWPF::Diagnostics::LogWarn(
            "Android Activity finish was rejected for host %lld",
            static_cast<long long>(m_handle));
    }
}

bool AHost::FailPendingStart() noexcept
{
    // no event pump will consume a pending host's buffered native-window events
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

    RequestFinishActivity();
    return true;
}

}
