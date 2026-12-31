/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

/*
Do not include this in your project!
This is a NeoWPF internal header file.
Include the master umbrella instead via #include <NeoWPF/NeoWPF.h>
*/

#pragma once

#include <NeoWPF/Platform/Android/AThreadReaper.h>
#include <NeoWPF/Platform/Android/AHostRescan.h>

#include <jni.h>

#include <cstdint>
#include <condition_variable>
#include <deque>
#include <memory>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <unordered_set>

namespace NeoWPF::Platform::Android {

class AHost;

/*
    @summary
    Owns Android host startup and retirement for the process lifetime.

    @internal
*/
class AHostCoordinator final {
public:
    /*
        @summary
        Prevents copying the process-owned coordinator.

        @internal
    */
    AHostCoordinator(const AHostCoordinator&) = delete;

    /*
        @summary
        Prevents assigning the process-owned coordinator.

        @internal
    */
    AHostCoordinator& operator=(const AHostCoordinator&) = delete;

    /*
        @summary
        Adds a pending host and its Activity attachment.

        @param host
        Host retained until retirement is complete.

        @param activityReference
        Global reference owned by the coordinator after success.

        @returns
        True when the host was registered.

        @internal
    */
    bool RegisterHost(
        std::shared_ptr<AHost> host,
        jobject activityReference) noexcept;
    /*
        @summary
        Finds an active or retiring host by handle.

        @param handle
        Native host identifier.

        @returns
        The retained host, or an empty pointer for a stale handle.

        @internal
    */
    std::shared_ptr<AHost> FindHost(std::int64_t handle) noexcept;
    /*
        @summary
        Closes host admission and submits retirement.

        @param handle
        Native host identifier.

        @returns
        True when retirement is active or already requested.

        @internal
    */
    bool RetireHost(std::int64_t handle) noexcept;
    /*
        @summary
        Routes a process-level Java surface release acknowledgement.

        @param handle
        Native host identifier.

        @param surfaceLeaseId
        Java surface lease identifier.

        @returns
        True when the lease was outstanding for this host.

        @internal
    */
    bool AcknowledgeSurfaceLease(
        std::int64_t handle,
        std::int64_t surfaceLeaseId) noexcept;
    /*
        @summary
        Requests Activity finish while holding an attachment command lease.

        @param handle
        Native host identifier.

        @returns
        True when the Java command was queued or is already pending.

        @internal
    */
    bool FinishActivity(std::int64_t handle) noexcept;
    /*
        @summary
        Completes a queued Activity command lease.

        @param handle
        Native host identifier.

        @param commandId
        Activity command identifier.

        @returns
        True when the command was still pending.

        @internal
    */
    bool AcknowledgeActivityCommand(
        std::int64_t handle,
        std::uint64_t commandId) noexcept;

private:
    friend AHostCoordinator& AGetHostCoordinator() noexcept;

    struct HostRecord final {
        std::shared_ptr<AHost> host;
        jobject activityReference = nullptr;
        bool startQueued = false;
        bool joinQueued = false;
        bool platformRegistered = false;
        bool platformUnregistered = false;
        std::uint64_t pendingActivityCommand = 0;
    };

    /*
        @summary
        Starts the process-owned host workers.

        @internal
    */
    AHostCoordinator() noexcept;

    /*
        @summary
        Prevents destroying the process-owned coordinator.

        @internal
    */
    ~AHostCoordinator() = delete;

    /*
        @summary
        Routes lifecycle changes to the coordinator queue.

        @param context
        Coordinator receiving the notification.

        @param handle
        Host whose lifecycle changed.

        @internal
    */
    static void LifecycleChanged(void* context, std::int64_t handle) noexcept;
    /*
        @summary
        Queues work for a registered host.

        @param handle
        Host whose lifecycle changed.

        @internal
    */
    void Notify(std::int64_t handle) noexcept;
    /*
        @summary
        Processes host starts and lifecycle notifications.

        @internal
    */
    void Run() noexcept;
    /*
        @summary
        Starts the next host waiting for the process slot.

        @internal
    */
    void StartNextHost() noexcept;
    /*
        @summary
        Initializes a host selected for startup.

        @param handle
        Host identifier.

        @param host
        Host being started.

        @internal
    */
    void StartHost(std::int64_t handle, std::shared_ptr<AHost> host) noexcept;
    /*
        @summary
        Advances retirement for a host whose lifecycle changed.

        @param handle
        Host identifier.

        @internal
    */
    void AdvanceHost(std::int64_t handle) noexcept;
    /*
        @summary
        Releases the global Activity reference after its leases drain.

        @param handle
        Host identifier.

        @internal
    */
    void ReleaseActivityReference(std::int64_t handle) noexcept;
    /*
        @summary
        Queues the application-thread join.

        @param handle
        Host identifier.

        @param host
        Host whose application thread is joined.

        @internal
    */
    void QueueJoin(std::int64_t handle, const std::shared_ptr<AHost>& host) noexcept;
    /*
        @summary
        Removes a host after all retirement gates are satisfied.

        @param handle
        Host identifier.

        @param host
        Host being released.

        @internal
    */
    void FinishHost(std::int64_t handle, const std::shared_ptr<AHost>& host) noexcept;

    std::mutex m_mutex;
    std::condition_variable m_changed;
    std::unordered_map<std::int64_t, HostRecord> m_hosts;
    std::deque<std::int64_t> m_pendingStarts;
    std::deque<std::int64_t> m_notifications;
    std::unordered_set<std::int64_t> m_queuedNotifications;
    std::int64_t m_activeHost = 0;
    std::uint64_t m_nextCommandId = 1;
    AHostRescan m_rescan;
    AThreadReaper m_threadReaper;
    std::thread m_pump;
};

/*
    @summary
    Returns the process-owned Android host coordinator.

    @returns
    The process coordinator.

    @internal
*/
AHostCoordinator& AGetHostCoordinator() noexcept;

}
