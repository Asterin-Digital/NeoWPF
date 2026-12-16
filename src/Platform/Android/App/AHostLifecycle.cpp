/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/Platform/Android/AHostLifecycle.h>

#include <limits>

namespace NeoWPF::Platform::Android {

bool AHostLifecycle::BeginPendingStart() noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_state != State::Active || m_applicationFinished ||
        m_threadFinished || m_inFlightCallbacks != 0) {
        return false;
    }

    m_state = State::PendingStart;
    return true;
}

bool AHostLifecycle::ActivatePendingStart() noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_state == State::Active) {
        return true;
    }
    if (m_state != State::PendingStart) {
        return false;
    }

    m_state = State::Active;
    m_changed.notify_all();
    return true;
}

bool AHostLifecycle::BeginCallback() noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_state == State::Destroying || m_state == State::Destroyed) {
        return false;
    }

    ++m_inFlightCallbacks;
    return true;
}

void AHostLifecycle::EndCallback() noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_inFlightCallbacks == 0) {
        return;
    }

    --m_inFlightCallbacks;
    if (m_inFlightCallbacks == 0) {
        if (m_threadFinished && m_outstandingSurfaceLeases == 0 &&
            m_state != State::Active &&
            m_state != State::ApplicationCompleted) {
            m_state = State::Destroyed;
        }
        m_changed.notify_all();
    }
}

bool AHostLifecycle::TrackSurfaceLease() noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_outstandingSurfaceLeases ==
        std::numeric_limits<std::size_t>::max()) {
        return false;
    }

    ++m_outstandingSurfaceLeases;
    return true;
}

bool AHostLifecycle::AcknowledgeSurfaceLease() noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_outstandingSurfaceLeases == 0) {
        return false;
    }

    --m_outstandingSurfaceLeases;
    if (m_outstandingSurfaceLeases == 0) {
        m_changed.notify_all();
    }
    return true;
}

void AHostLifecycle::WaitForCallbackDrain() noexcept
{
    std::unique_lock<std::mutex> lock(m_mutex);
    m_changed.wait(lock, [this] {
        return m_inFlightCallbacks == 0;
    });
}

bool AHostLifecycle::CompleteApplication() noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_applicationFinished || m_state == State::PendingStart) {
        return false;
    }

    m_applicationFinished = true;
    const bool shouldFinishActivity = m_state == State::Active;
    if (shouldFinishActivity) {
        m_state = State::ApplicationCompleted;
    }
    m_changed.notify_all();
    return shouldFinishActivity;
}

void AHostLifecycle::MarkThreadFinished() noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_threadFinished = true;
    if (m_inFlightCallbacks == 0 &&
        m_outstandingSurfaceLeases == 0 &&
        m_state == State::Destroying) {
        m_state = State::Destroyed;
    }
    m_changed.notify_all();
}

void AHostLifecycle::BeginDestroy() noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_state == State::Destroying || m_state == State::Destroyed) {
        return;
    }

    m_stateBeforeDestroy = m_state;
    m_state = State::Destroying;
    m_changed.notify_all();
}

void AHostLifecycle::CancelDestroy() noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_state != State::Destroying) {
        return;
    }

    m_state = m_stateBeforeDestroy;
    m_retirementPumpRequested = false;
    m_changed.notify_all();
}

void AHostLifecycle::WaitForThreadFinished() noexcept
{
    std::unique_lock<std::mutex> lock(m_mutex);
    m_changed.wait(lock, [this] {
        return m_threadFinished;
    });
}

void AHostLifecycle::WaitForRetirement() noexcept
{
    std::unique_lock<std::mutex> lock(m_mutex);
    m_changed.wait(lock, [this] {
        return m_retirementPumpRequested &&
            m_threadFinished &&
            m_inFlightCallbacks == 0 &&
            m_outstandingSurfaceLeases == 0;
    });
}

void AHostLifecycle::MarkRetirementPumpRequested() noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_retirementPumpRequested = true;
    m_changed.notify_all();
}

void AHostLifecycle::MarkDestroyed() noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_inFlightCallbacks == 0 &&
        m_outstandingSurfaceLeases == 0 &&
        m_threadFinished) {
        m_state = State::Destroyed;
        m_changed.notify_all();
    }
}

bool AHostLifecycle::IsDestroying() const noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_state == State::Destroying || m_state == State::Destroyed;
}

bool AHostLifecycle::IsCallbackDrainComplete() const noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_inFlightCallbacks == 0;
}

AHostLifecycle::State AHostLifecycle::GetState() const noexcept
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_state;
}

}
