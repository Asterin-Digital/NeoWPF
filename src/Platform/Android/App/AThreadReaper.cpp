/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/Platform/Android/AThreadReaper.h>

#include <NeoWPF/Diagnostics/Logger.h>

#include <exception>
#include <utility>

namespace NeoWPF::Platform::Android {

AThreadReaper::AThreadReaper() noexcept
{
    try {
        m_worker = std::thread(&AThreadReaper::Run, this);
    } catch (const std::exception& exception) {
        NeoWPF::Diagnostics::Catastrophic(
            "Could not start the Android host thread reaper: %s",
            exception.what());
    } catch (...) {
        NeoWPF::Diagnostics::Catastrophic(
            "Could not start the Android host thread reaper");
    }
}

AThreadReaper::~AThreadReaper() noexcept
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_stopping = true;
    }
    m_changed.notify_all();
    if (m_worker.joinable()) {
        m_worker.join();
    }
}

bool AThreadReaper::Enqueue(std::function<void()> operation) noexcept
{
    if (!operation || !m_worker.joinable()) {
        return false;
    }

    try {
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_operations.push_back(std::move(operation));
        }
    } catch (const std::exception& exception) {
        NeoWPF::Diagnostics::Catastrophic(
            "Could not queue an Android application-thread join: %s",
            exception.what());
        return false;
    } catch (...) {
        NeoWPF::Diagnostics::Catastrophic(
            "Could not queue an Android application-thread join");
        return false;
    }
    m_changed.notify_one();
    return true;
}

void AThreadReaper::Run() noexcept
{
    for (;;) {
        std::function<void()> operation;
        {
            std::unique_lock<std::mutex> lock(m_mutex);
            m_changed.wait(lock, [this] {
                return m_stopping || !m_operations.empty();
            });
            if (m_operations.empty() && m_stopping) {
                return;
            }
            // drop the queue lock before a join can sit here
            operation = std::move(m_operations.front());
            m_operations.pop_front();
        }

        // one stuck join only parks this worker, the coordinator still handles lifecycle events
        try {
            operation();
        } catch (const std::exception& exception) {
            NeoWPF::Diagnostics::Catastrophic(
                "Android host thread reaper operation failed: %s",
                exception.what());
        } catch (...) {
            NeoWPF::Diagnostics::Catastrophic(
                "Android host thread reaper operation failed");
        }
    }
}

}
