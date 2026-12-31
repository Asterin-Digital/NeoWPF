/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/Platform/Android/AHostLifecycle.h>

#include <limits>

namespace NeoWPF::Platform::Android {

void AHostLifecycle::SetNotifier(
    ChangeNotifier notifier, void* context, std::int64_t hostId) noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_notifier = notifier;
    m_notifierContext = context;
    m_hostId = hostId;
}

bool AHostLifecycle::BeginPendingStart() noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_state != State::Active || m_applicationFinished ||
        m_threadFinished || m_inFlightCallbacks != 0 ||
        m_inFlightCommands != 0) {
        return false;
    }

    m_state = State::PendingStart;
    return true;
}

bool AHostLifecycle::ActivatePendingStart() noexcept
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_state == State::Active) {
            return true;
        }
        if (m_state != State::PendingStart) {
            return false;
        }

        m_state = State::Active;
    }
    NotifyChanged();
    return true;
}

bool AHostLifecycle::BeginCallback() noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_state == State::Retiring || m_state == State::Released ||
        m_inFlightCallbacks == std::numeric_limits<std::size_t>::max()) {
        return false;
    }

    ++m_inFlightCallbacks;
    return true;
}

void AHostLifecycle::EndCallback() noexcept
{
    bool changed = false;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_inFlightCallbacks != 0) {
            --m_inFlightCallbacks;
            changed = true;
        }
    }
    if (changed) {
        NotifyChanged();
    }
}

bool AHostLifecycle::BeginCommand() noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_state == State::Retiring || m_state == State::Released ||
        m_inFlightCommands == std::numeric_limits<std::size_t>::max()) {
        return false;
    }

    ++m_inFlightCommands;
    return true;
}

void AHostLifecycle::EndCommand() noexcept
{
    bool changed = false;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_inFlightCommands != 0) {
            --m_inFlightCommands;
            changed = true;
        }
    }
    if (changed) {
        NotifyChanged();
    }
}

bool AHostLifecycle::TrackSurfaceLease() noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_state == State::Released ||
        m_outstandingSurfaceLeases ==
            std::numeric_limits<std::size_t>::max()) {
        return false;
    }

    ++m_outstandingSurfaceLeases;
    return true;
}

bool AHostLifecycle::AcknowledgeSurfaceLease() noexcept
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_outstandingSurfaceLeases == 0) {
            return false;
        }

        --m_outstandingSurfaceLeases;
    }
    NotifyChanged();
    return true;
}

bool AHostLifecycle::CompleteApplication() noexcept
{
    bool shouldFinishActivity = false;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_applicationFinished || m_state == State::PendingStart ||
            m_state == State::Retiring || m_state == State::Released) {
            return false;
        }

        m_applicationFinished = true;
        shouldFinishActivity = m_state == State::Active;
        if (shouldFinishActivity) {
            m_state = State::ApplicationCompleted;
        }
    }
    NotifyChanged();
    return shouldFinishActivity;
}

void AHostLifecycle::MarkApplicationNotStarted() noexcept
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_state != State::PendingStart && m_state != State::Retiring) {
            return;
        }
        m_applicationFinished = true;
    }
    NotifyChanged();
}

void AHostLifecycle::MarkThreadFinished() noexcept
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_applicationFinished = true;
        m_threadFinished = true;
        // finishActivity needs its lease before admission closes
        if (m_state == State::Active ||
            m_state == State::ApplicationCompleted) {
            m_state = State::Retiring;
        }
    }
    NotifyChanged();
}

void AHostLifecycle::MarkRendererCompleted() noexcept
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_rendererCompleted = true;
    }
    NotifyChanged();
}

void AHostLifecycle::MarkThreadJoined() noexcept
{
    bool changed = false;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_threadFinished && !m_threadJoined) {
            m_threadJoined = true;
            changed = true;
        }
    }
    if (changed) {
        NotifyChanged();
    }
}

void AHostLifecycle::MarkActivityReleased() noexcept
{
    bool changed = false;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_state == State::Retiring &&
            m_inFlightCallbacks == 0 &&
            m_inFlightCommands == 0 &&
            !m_activityReleased) {
            m_activityReleased = true;
            changed = true;
        }
    }
    if (changed) {
        NotifyChanged();
    }
}

bool AHostLifecycle::BeginDestroy() noexcept
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_state == State::Retiring || m_state == State::Released) {
            return false;
        }

        // close admission now, the coordinator can wait for existing leases by signal
        m_state = State::Retiring;
    }
    NotifyChanged();
    return true;
}

void AHostLifecycle::MarkRetirementPumpRequested() noexcept
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_state != State::Retiring || m_retirementPumpRequested) {
            return;
        }
        m_retirementPumpRequested = true;
    }
    NotifyChanged();
}

bool AHostLifecycle::MarkReleased() noexcept
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        // released means every owner is done, not just that retirement was requested
        if (m_state != State::Retiring ||
            m_inFlightCallbacks != 0 ||
            m_inFlightCommands != 0 ||
            m_outstandingSurfaceLeases != 0 ||
            !m_applicationFinished ||
            !m_threadFinished ||
            !m_threadJoined ||
            !m_rendererCompleted ||
            !m_retirementPumpRequested ||
            !m_activityReleased) {
            return false;
        }
        m_state = State::Released;
    }
    NotifyChanged();
    return true;
}

bool AHostLifecycle::IsDestroying() const noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_state == State::Retiring || m_state == State::Released;
}

bool AHostLifecycle::IsCallbackDrainComplete() const noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_inFlightCallbacks == 0;
}

bool AHostLifecycle::IsActivityDrainComplete() const noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_inFlightCallbacks == 0 && m_inFlightCommands == 0;
}

bool AHostLifecycle::AreSurfaceLeasesReleased() const noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_outstandingSurfaceLeases == 0;
}

bool AHostLifecycle::IsReadyForRelease() const noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_state == State::Retiring &&
        m_inFlightCallbacks == 0 &&
        m_inFlightCommands == 0 &&
        m_outstandingSurfaceLeases == 0 &&
        m_applicationFinished &&
        m_threadFinished &&
        m_threadJoined &&
        m_rendererCompleted &&
        m_retirementPumpRequested &&
        m_activityReleased;
}

AHostLifecycle::State AHostLifecycle::GetState() const noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_state;
}

AHostLifecycle::Snapshot AHostLifecycle::GetSnapshot() const noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return Snapshot{
        m_state,
        m_inFlightCallbacks,
        m_inFlightCommands,
        m_outstandingSurfaceLeases,
        m_applicationFinished,
        m_threadFinished,
        m_threadJoined,
        m_rendererCompleted,
        m_retirementPumpRequested,
        m_activityReleased,
    };
}

void AHostLifecycle::NotifyChanged() const noexcept
{
    if (m_notifier) {
        // callback goes to the pump, so keep it outside this lock
        m_notifier(m_notifierContext, m_hostId);
    }
}

}
