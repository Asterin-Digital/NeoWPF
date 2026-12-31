/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/Platform/Android/AHostCoordinator.h>

#include <NeoWPF/Diagnostics/Logger.h>
#include <NeoWPF/Platform/Android/AEnvironment.h>
#include <NeoWPF/Platform/Android/AHost.h>
#include <NeoWPF/Platform/PlatformRegistry.h>

#include <exception>
#include <limits>
#include <utility>
#include <vector>

namespace NeoWPF::Platform::Android {

AHostCoordinator::AHostCoordinator() noexcept
{
    try {
        m_pump = std::thread(&AHostCoordinator::Run, this);
    } catch (const std::exception& exception) {
        NeoWPF::Diagnostics::Catastrophic(
            "Could not start the Android host coordinator: %s",
            exception.what());
    } catch (...) {
        NeoWPF::Diagnostics::Catastrophic(
            "Could not start the Android host coordinator");
    }
}

bool AHostCoordinator::RegisterHost(
    std::shared_ptr<AHost> host,
    jobject activityReference) noexcept
{
    if (!host || !activityReference || !m_pump.joinable()) {
        return false;
    }

    const std::int64_t handle = host->Handle();
    if (handle <= 0) {
        return false;
    }

    try {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_hosts.contains(handle)) {
            return false;
        }

        // keep the activity ref beside its host, it can drain before renderer teardown does
        HostRecord record;
        record.host = std::move(host);
        record.activityReference = activityReference;
        m_hosts.emplace(handle, std::move(record));
        try {
            m_pendingStarts.push_back(handle);
        } catch (...) {
            m_hosts.erase(handle);
            throw;
        }
        auto& registeredHost = m_hosts.at(handle).host;
        registeredHost->Lifecycle().SetNotifier(
            &AHostCoordinator::LifecycleChanged, this, handle);
    } catch (const std::exception& exception) {
        NeoWPF::Diagnostics::Catastrophic(
            "Could not register Android host %lld: %s",
            static_cast<long long>(handle), exception.what());
        return false;
    } catch (...) {
        NeoWPF::Diagnostics::Catastrophic(
            "Could not register Android host %lld",
            static_cast<long long>(handle));
        return false;
    }

    m_changed.notify_one();
    return true;
}

std::shared_ptr<AHost> AHostCoordinator::FindHost(
    std::int64_t handle) noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    const auto host = m_hosts.find(handle);
    return host == m_hosts.end() ? std::shared_ptr<AHost>{} : host->second.host;
}

bool AHostCoordinator::RetireHost(std::int64_t handle) noexcept
{
    const auto host = FindHost(handle);
    if (!host) {
        return false;
    }
    if (host->Lifecycle().GetState() == AHostLifecycle::State::Retiring) {
        return true;
    }
    return host->Destroy();
}

bool AHostCoordinator::AcknowledgeSurfaceLease(
    std::int64_t handle,
    std::int64_t surfaceLeaseId) noexcept
{
    const auto host = FindHost(handle);
    return host && host->SurfaceLeaseReleased(
        static_cast<jlong>(surfaceLeaseId));
}

bool AHostCoordinator::FinishActivity(std::int64_t handle) noexcept
{
    const auto host = FindHost(handle);
    if (!host || !host->Lifecycle().BeginCommand()) {
        return false;
    }

    jobject activityReference = nullptr;
    std::uint64_t commandId = 0;
    bool alreadyQueued = false;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        const auto record = m_hosts.find(handle);
        if (record != m_hosts.end()) {
            activityReference = record->second.activityReference;
            alreadyQueued = record->second.pendingActivityCommand != 0;
            if (!alreadyQueued && activityReference &&
                m_nextCommandId != 0 &&
                m_nextCommandId <=
                    static_cast<std::uint64_t>(
                        std::numeric_limits<jlong>::max())) {
                commandId = m_nextCommandId++;
                record->second.pendingActivityCommand = commandId;
            }
        }
    }
    if (alreadyQueued) {
        host->Lifecycle().EndCommand();
        return true;
    }
    if (!activityReference || commandId == 0) {
        host->Lifecycle().EndCommand();
        return false;
    }

    AEnvironment attachedEnvironment(AGetJavaVm());
    JNIEnv* const environment = attachedEnvironment.Get();
    jclass const bridgeClass = AGetBridgeClass();
    jmethodID const finishMethod = AGetFinishActivityMethod();
    if (!environment || !bridgeClass || !finishMethod) {
        AcknowledgeActivityCommand(handle, commandId);
        NeoWPF::Diagnostics::LogWarn(
            "Android Activity finish could not access the JNI runtime");
        return false;
    }

    // the host stays pinned until the ui thread finishes this command
    environment->CallStaticVoidMethod(
        bridgeClass, finishMethod, activityReference,
        static_cast<jlong>(handle), static_cast<jlong>(commandId));
    if (AClearPendingException(environment, "NativeBridge.finishActivity")) {
        AcknowledgeActivityCommand(handle, commandId);
        return false;
    }
    return true;
}

bool AHostCoordinator::AcknowledgeActivityCommand(
    std::int64_t handle, std::uint64_t commandId) noexcept
{
    std::shared_ptr<AHost> host;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        const auto record = m_hosts.find(handle);
        if (record == m_hosts.end() ||
            commandId == 0 ||
            record->second.pendingActivityCommand != commandId) {
            return false;
        }
        host = record->second.host;
        record->second.pendingActivityCommand = 0;
    }

    host->Lifecycle().EndCommand();
    return true;
}

void AHostCoordinator::LifecycleChanged(
    void* context, std::int64_t handle) noexcept
{
    if (context) {
        static_cast<AHostCoordinator*>(context)->Notify(handle);
    }
}

void AHostCoordinator::Notify(std::int64_t handle) noexcept
{
    try {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_hosts.contains(handle) ||
            !m_queuedNotifications.insert(handle).second) {
            return;
        }
        try {
            m_notifications.push_back(handle);
        } catch (...) {
            m_queuedNotifications.erase(handle);
            throw;
        }
    } catch (const std::exception& exception) {
        NeoWPF::Diagnostics::Catastrophic(
            "Could not queue Android host notification: %s",
            exception.what());
        std::lock_guard<std::mutex> lock(m_mutex);
        std::int64_t highestHostId = handle;
        for (const auto& [hostId, record] : m_hosts) {
            (void)record;
            if (hostId > highestHostId) {
                highestHostId = hostId;
            }
        }
        m_rescan.Request(highestHostId);
    } catch (...) {
        NeoWPF::Diagnostics::Catastrophic(
            "Could not queue Android host notification");
        std::lock_guard<std::mutex> lock(m_mutex);
        std::int64_t highestHostId = handle;
        for (const auto& [hostId, record] : m_hosts) {
            (void)record;
            if (hostId > highestHostId) {
                highestHostId = hostId;
            }
        }
        m_rescan.Request(highestHostId);
    }
    m_changed.notify_one();
}

void AHostCoordinator::Run() noexcept
{
    for (;;) {
        bool startNext = false;
        std::int64_t handle = 0;
        {
            std::unique_lock<std::mutex> lock(m_mutex);
            // callbacks only queue handles, this thread does the host transitions
            m_changed.wait(lock, [this] {
                return m_rescan.IsPending() ||
                    !m_notifications.empty() ||
                    (m_activeHost == 0 && !m_pendingStarts.empty());
            });

            startNext = m_activeHost == 0 && !m_pendingStarts.empty();
            if (!startNext && !m_notifications.empty()) {
                handle = m_notifications.front();
                m_notifications.pop_front();
                m_queuedNotifications.erase(handle);
            } else if (!startNext && m_rescan.IsPending()) {
                handle = m_rescan.TakeNext(m_hosts);
            }
        }

        if (startNext) {
            StartNextHost();
        } else if (handle != 0) {
            AdvanceHost(handle);
        }
    }
}

void AHostCoordinator::StartNextHost() noexcept
{
    std::int64_t handle = 0;
    std::shared_ptr<AHost> host;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_activeHost != 0) {
            return;
        }

        // canceled pending hosts are skipped, they still retire through their notifications
        while (!m_pendingStarts.empty()) {
            handle = m_pendingStarts.front();
            m_pendingStarts.pop_front();
            const auto record = m_hosts.find(handle);
            if (record == m_hosts.end() ||
                record->second.host->Lifecycle().GetState() !=
                    AHostLifecycle::State::PendingStart) {
                handle = 0;
                continue;
            }
            m_activeHost = handle;
            record->second.startQueued = true;
            host = record->second.host;
            break;
        }
    }

    if (host) {
        StartHost(handle, std::move(host));
    }
}

void AHostCoordinator::StartHost(
    std::int64_t handle, std::shared_ptr<AHost> host) noexcept
{
    if (host->Start()) {
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            const auto record = m_hosts.find(handle);
            if (record != m_hosts.end()) {
                record->second.platformRegistered = true;
            }
        }
        Notify(handle);
        return;
    }

    host->FailPendingStart();
    if (host->Lifecycle().GetState() != AHostLifecycle::State::Retiring) {
        host->Destroy();
    }
    host->Lifecycle().MarkApplicationNotStarted();
    host->Lifecycle().MarkRendererCompleted();
    host->Lifecycle().MarkThreadFinished();
    host->Lifecycle().MarkThreadJoined();
    Notify(handle);
}

void AHostCoordinator::AdvanceHost(std::int64_t handle) noexcept
{
    const auto host = FindHost(handle);
    if (!host) {
        return;
    }

    auto snapshot = host->Lifecycle().GetSnapshot();
    if (snapshot.state != AHostLifecycle::State::Retiring) {
        return;
    }

    // each gate advances on its own signal, none of them make the pump wait for another
    if (!snapshot.retirementPumpRequested &&
        snapshot.inFlightCallbacks == 0 &&
        snapshot.inFlightCommands == 0) {
        if (!host->BeginRetirement()) {
            Notify(handle);
            return;
        }
        snapshot = host->Lifecycle().GetSnapshot();
    }

    if (!snapshot.activityReleased &&
        snapshot.inFlightCallbacks == 0 &&
        snapshot.inFlightCommands == 0) {
        ReleaseActivityReference(handle);
        snapshot = host->Lifecycle().GetSnapshot();
    }

    if (snapshot.threadFinished && !snapshot.threadJoined) {
        QueueJoin(handle, host);
    }

    if (host->Lifecycle().IsReadyForRelease()) {
        FinishHost(handle, host);
    }
}

void AHostCoordinator::ReleaseActivityReference(
    std::int64_t handle) noexcept
{
    jobject activityReference = nullptr;
    std::shared_ptr<AHost> host;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        const auto record = m_hosts.find(handle);
        if (record == m_hosts.end()) {
            return;
        }
        host = record->second.host;
        activityReference = record->second.activityReference;
    }
    if (!host || !host->Lifecycle().IsActivityDrainComplete()) {
        return;
    }
    if (!activityReference) {
        host->Lifecycle().MarkActivityReleased();
        return;
    }

    AEnvironment attachedEnvironment(AGetJavaVm());
    JNIEnv* const environment = attachedEnvironment.Get();
    if (!environment) {
        NeoWPF::Diagnostics::Catastrophic(
            "Could not attach while releasing Android Activity reference");
        return;
    }

    // retiring closed admission, so this reference cannot gain another user now
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        const auto record = m_hosts.find(handle);
        if (record == m_hosts.end() ||
            record->second.activityReference != activityReference ||
            !host->Lifecycle().IsActivityDrainComplete()) {
            return;
        }
        record->second.activityReference = nullptr;
    }
    environment->DeleteGlobalRef(activityReference);
    host->Lifecycle().MarkActivityReleased();
}

void AHostCoordinator::QueueJoin(
    std::int64_t handle,
    const std::shared_ptr<AHost>& host) noexcept
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        const auto record = m_hosts.find(handle);
        if (record == m_hosts.end() || record->second.joinQueued) {
            return;
        }
        record->second.joinQueued = true;
    }

    if (!host->HasApplicationThread()) {
        host->Lifecycle().MarkThreadJoined();
        return;
    }

    // the join worker reports back through the same lifecycle notification path
    if (m_threadReaper.Enqueue([this, handle, host] {
            if (host->JoinApplicationThread()) {
                host->Lifecycle().MarkThreadJoined();
            } else {
                NeoWPF::Diagnostics::Catastrophic(
                    "Android host thread could not be joined, host=%lld",
                    static_cast<long long>(handle));
            }
        })) {
        return;
    }

    std::lock_guard<std::mutex> lock(m_mutex);
    const auto record = m_hosts.find(handle);
    if (record != m_hosts.end()) {
        record->second.joinQueued = false;
    }
    NeoWPF::Diagnostics::Catastrophic(
        "Android host thread join could not be queued, host=%lld",
        static_cast<long long>(handle));
}

void AHostCoordinator::FinishHost(
    std::int64_t handle,
    const std::shared_ptr<AHost>& host) noexcept
{
    bool unregisterPlatform = false;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        const auto record = m_hosts.find(handle);
        if (record == m_hosts.end()) {
            return;
        }
        unregisterPlatform =
            record->second.platformRegistered &&
            !record->second.platformUnregistered;
    }

    if (unregisterPlatform) {
        // clear the process slot only after every host-owned resource has drained
        NeoWPF::Platform::RegisterPlatform(nullptr);
        std::lock_guard<std::mutex> lock(m_mutex);
        const auto record = m_hosts.find(handle);
        if (record != m_hosts.end()) {
            record->second.platformUnregistered = true;
        }
    }

    if (!host->Lifecycle().MarkReleased()) {
        return;
    }

    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_hosts.erase(handle);
        m_queuedNotifications.erase(handle);
        if (m_activeHost == handle) {
            m_activeHost = 0;
        }
    }
    m_changed.notify_one();
}

AHostCoordinator& AGetHostCoordinator() noexcept
{
    // these workers serve the whole process, so don't tie them to an activity destructor
    static auto* const coordinator = new AHostCoordinator();
    return *coordinator;
}

}
