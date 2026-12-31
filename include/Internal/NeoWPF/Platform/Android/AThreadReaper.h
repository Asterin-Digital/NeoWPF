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
#include <deque>
#include <functional>
#include <mutex>
#include <thread>

namespace NeoWPF::Platform::Android {

/*
    @summary
    Joins completed Android application threads outside the retirement pump.

    @internal
*/
class AThreadReaper final {
public:
    /*
        @summary
        Starts the worker that joins completed application threads.

        @internal
    */
    AThreadReaper() noexcept;

    /*
        @summary
        Drains queued operations and stops the worker.

        @internal
    */
    ~AThreadReaper() noexcept;

    /*
        @summary
        Prevents copying the worker and its queue.

        @internal
    */
    AThreadReaper(const AThreadReaper&) = delete;

    /*
        @summary
        Prevents assigning the worker and its queue.

        @internal
    */
    AThreadReaper& operator=(const AThreadReaper&) = delete;

    /*
        @summary
        Queues a completed-thread join operation.

        @param operation
        Join operation and its completion notification.

        @returns
        True when the operation was queued.

        @internal
    */
    bool Enqueue(std::function<void()> operation) noexcept;

private:
    /*
        @summary
        Executes queued join operations until shutdown drains the queue.

        @internal
    */
    void Run() noexcept;

    std::mutex m_mutex;
    std::condition_variable m_changed;
    std::deque<std::function<void()>> m_operations;
    std::thread m_worker;
    bool m_stopping = false;
};

}
