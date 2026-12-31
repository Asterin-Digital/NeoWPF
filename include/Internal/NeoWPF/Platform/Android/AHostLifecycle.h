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

#include <cstddef>
#include <cstdint>
#include <mutex>

namespace NeoWPF::Platform::Android {

class AHostLifecycle final {
public:
    enum class State {
        PendingStart,
        Active,
        ApplicationCompleted,
        Retiring,
        Released,
    };

    struct Snapshot final {
        State state = State::Active;
        std::size_t inFlightCallbacks = 0;
        std::size_t inFlightCommands = 0;
        std::size_t outstandingSurfaceLeases = 0;
        bool applicationFinished = false;
        bool threadFinished = false;
        bool threadJoined = false;
        bool rendererCompleted = false;
        bool retirementPumpRequested = false;
        bool activityReleased = false;
    };

    using ChangeNotifier = void (*)(void*, std::int64_t) noexcept;

    AHostLifecycle() noexcept = default;
    AHostLifecycle(const AHostLifecycle&) = delete;
    AHostLifecycle& operator=(const AHostLifecycle&) = delete;

    /*
        @summary
        Sets the process coordinator notification target.

        @param notifier
        Function called after lifecycle state changes.

        @param context
        Coordinator-owned notification context.

        @param hostId
        Host associated with this lifecycle.

        @internal
    */
    void SetNotifier(ChangeNotifier notifier, void* context,
                     std::int64_t hostId) noexcept;
    /*
        @summary
        Reserves a host for serialized startup.

        @details
        Callback admission remains open while the host waits for activation.

        @internal
    */
    bool BeginPendingStart() noexcept;
    /*
        @summary
        Activates a host after serialized startup.

        @returns
        True when the host can start or is already active.

        @internal
    */
    bool ActivatePendingStart() noexcept;
    /*
        @summary
        Acquires a callback lease.

        @returns
        True when callback admission is accepted.

        @internal
    */
    bool BeginCallback() noexcept;
    /*
        @summary
        Releases a callback lease.

        @internal
    */
    void EndCallback() noexcept;
    /*
        @summary
        Acquires an Activity command lease.

        @returns
        True when the command is accepted.

        @internal
    */
    bool BeginCommand() noexcept;
    /*
        @summary
        Releases an Activity command lease.

        @internal
    */
    void EndCommand() noexcept;
    /*
        @summary
        Tracks a surface lease until Java confirms its release.

        @returns
        True when the lease was added to the retirement count.

        @internal
    */
    bool TrackSurfaceLease() noexcept;
    /*
        @summary
        Records a process-level surface-release acknowledgement.

        @returns
        True when an outstanding surface lease was acknowledged.

        @internal
    */
    bool AcknowledgeSurfaceLease() noexcept;
    /*
        @summary
        Marks the application entry as completed.

        @returns
        True when the Activity should finish.

        @internal
    */
    bool CompleteApplication() noexcept;
    /*
        @summary
        Marks an unstarted pending host as having no application work.

        @internal
    */
    void MarkApplicationNotStarted() noexcept;
    /*
        @summary
        Marks the application thread as finished.

        @internal
    */
    void MarkThreadFinished() noexcept;
    /*
        @summary
        Marks renderer and device teardown as complete.

        @internal
    */
    void MarkRendererCompleted() noexcept;
    /*
        @summary
        Marks the application thread as joined.

        @internal
    */
    void MarkThreadJoined() noexcept;
    /*
        @summary
        Marks the Activity attachment references as released.

        @internal
    */
    void MarkActivityReleased() noexcept;
    /*
        @summary
        Closes host callback admission and starts retirement.

        @returns
        True when this call starts retirement.

        @internal
    */
    bool BeginDestroy() noexcept;
    /*
        @summary
        Marks that the Android event pump received the retirement request.

        @internal
    */
    void MarkRetirementPumpRequested() noexcept;
    /*
        @summary
        Marks the host as fully released.

        @returns
        True when every release condition is satisfied.

        @internal
    */
    bool MarkReleased() noexcept;
    /*
        @summary
        Reports whether callback admission is closed.

        @returns
        True when retirement or release has started.

        @internal
    */
    bool IsDestroying() const noexcept;
    /*
        @summary
        Reports whether callback leases have drained.

        @returns
        True when no callback lease is active.

        @internal
    */
    bool IsCallbackDrainComplete() const noexcept;
    /*
        @summary
        Reports whether callback and command leases have drained.

        @returns
        True when no Activity-scoped operation is active.

        @internal
    */
    bool IsActivityDrainComplete() const noexcept;
    /*
        @summary
        Reports whether all surface leases have been acknowledged.

        @returns
        True when no surface lease remains.

        @internal
    */
    bool AreSurfaceLeasesReleased() const noexcept;
    /*
        @summary
        Reports whether all host completion gates are satisfied.

        @returns
        True when the host can be released.

        @internal
    */
    bool IsReadyForRelease() const noexcept;
    /*
        @summary
        Gets the current lifecycle state.

        @returns
        The lifecycle state.

        @internal
    */
    State GetState() const noexcept;
    /*
        @summary
        Returns a consistent lifecycle snapshot.

        @returns
        Current host state and completion gates.

        @internal
    */
    Snapshot GetSnapshot() const noexcept;

private:
    void NotifyChanged() const noexcept;

    mutable std::mutex m_mutex;
    std::size_t m_inFlightCallbacks = 0;
    std::size_t m_inFlightCommands = 0;
    std::size_t m_outstandingSurfaceLeases = 0;
    State m_state = State::Active;
    bool m_applicationFinished = false;
    bool m_threadFinished = false;
    bool m_threadJoined = false;
    bool m_rendererCompleted = false;
    bool m_retirementPumpRequested = false;
    bool m_activityReleased = false;
    ChangeNotifier m_notifier = nullptr;
    void* m_notifierContext = nullptr;
    std::int64_t m_hostId = 0;
};

}
