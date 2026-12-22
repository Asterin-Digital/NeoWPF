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

#include <condition_variable>
#include <cstddef>
#include <mutex>

namespace NeoWPF::Platform::Android {

class AHostLifecycle final {
public:
    enum class State {
        PendingStart,
        Active,
        ApplicationCompleted,
        Destroying,
        Destroyed,
    };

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

        @details
        Activation follows release of the previously active process host.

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
        Waits for all admitted callbacks to finish.

        @internal
    */
    void WaitForCallbackDrain() noexcept;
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
        Marks the application thread as finished.

        @internal
    */
    void MarkThreadFinished() noexcept;
    /*
        @summary
        Closes host callback admission and starts retirement.

        @details
        Process-level surface-release acknowledgements remain accepted during
        retirement.

        @internal
    */
    void BeginDestroy() noexcept;
    /*
        @summary
        Restores callback admission after a failed retirement request.

        @internal
    */
    void CancelDestroy() noexcept;
    /*
        @summary
        Waits for the application thread from a worker thread.

        @internal
    */
    void WaitForThreadFinished() noexcept;
    /*
        @summary
        Waits for the application thread, callbacks, and surface leases to drain.

        @internal
    */
    void WaitForRetirement() noexcept;
    /*
        @summary
        Marks that the Android event pump received the retirement request.

        @internal
    */
    void MarkRetirementPumpRequested() noexcept;
    /*
        @summary
        Marks the host as fully destroyed.

        @internal
    */
    void MarkDestroyed() noexcept;
    /*
        @summary
        Reports whether callback admission is closed.

        @returns
        True when retirement or destruction has started.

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
        Gets the current lifecycle state.

        @returns
        The lifecycle state.

        @internal
    */
    State GetState() const noexcept;

private:
    mutable std::mutex m_mutex;
    std::condition_variable m_changed;
    std::size_t m_inFlightCallbacks = 0;
    std::size_t m_outstandingSurfaceLeases = 0;
    State m_state = State::Active;
    State m_stateBeforeDestroy = State::Active;
    bool m_applicationFinished = false;
    bool m_threadFinished = false;
    bool m_retirementPumpRequested = false;
};

}
