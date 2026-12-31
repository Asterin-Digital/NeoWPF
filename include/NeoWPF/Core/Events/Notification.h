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

#include <array>
#include <atomic>
#include <cstddef>
#include <functional>
#include <mutex>
#include <memory>
#include <unordered_map>
#include <utility>
#include <vector>

namespace NeoWPF::Core {

/*
    @summary
    Stores subscribers and publishes typed notifications.

    @details
    Subscription identifiers are local to each Notification instance. A cached immutable
    snapshot lets Publish invoke handlers without taking a lock or allocating.
*/
template <typename... Args>
class Notification {
public:
    /*
        @summary
        Subscribes a handler to notifications.

        @param handler
        Callback invoked by Publish.

        @returns
        A nonzero subscription identifier, or zero when the handler is empty.
    */
    std::size_t Subscribe(std::function<void(Args...)> handler)
    {
        if (!handler) {
            return 0;
        }

        std::unique_lock lock(m_mutex);
        const auto subscriptionId = m_nextSubscriptionId++;
        m_subscribers.emplace(subscriptionId, std::move(handler));
        RebuildSnapshot();
        return subscriptionId;
    }

    /*
        @summary
        Removes a handler from future notification snapshots.

        @param subscriptionId
        Identifier returned by Subscribe.
    */
    void Unsubscribe(std::size_t subscriptionId)
    {
        if (subscriptionId == 0) {
            return;
        }

        std::unique_lock lock(m_mutex);
        if (m_subscribers.erase(subscriptionId) != 0) {
            RebuildSnapshot();
        }
    }

    /*
        @summary
        Publishes a notification to a snapshot of the current subscribers.

        @param args
        Values supplied to each subscriber.

        @details
        Handlers run synchronously on the publishing thread. Concurrent Publish calls may invoke a handler concurrently. Unsubscribe does not cancel a handler already copied into a publish snapshot.
    */
    void Publish(Args... args) const
    {
#if defined(_LIBCPP_VERSION)
        // libc++ provides atomic shared_ptr access through these free functions
        const auto snapshot =
            std::atomic_load_explicit(&m_snapshot, std::memory_order_acquire);
#else
        const auto snapshot = m_snapshot.load(std::memory_order_acquire);
#endif
        for (std::size_t index = 0; index < snapshot->inlineCount; ++index) {
            snapshot->inlineHandlers[index](args...);
        }
        for (const auto& handler : snapshot->overflowHandlers) {
            handler(args...);
        }
    }

private:
    struct SubscriberSnapshot {
        std::array<std::function<void(Args...)>, 4> inlineHandlers;
        std::size_t inlineCount = 0;
        std::vector<std::function<void(Args...)>> overflowHandlers;
    };

    void RebuildSnapshot()
    {
        auto snapshot = std::make_shared<SubscriberSnapshot>();
        const auto overflowCount = m_subscribers.size() > snapshot->inlineHandlers.size()
            ? m_subscribers.size() - snapshot->inlineHandlers.size()
            : 0;
        snapshot->overflowHandlers.reserve(overflowCount);

        for (const auto& [subscriptionId, handler] : m_subscribers) {
            (void)subscriptionId;
            if (snapshot->inlineCount < snapshot->inlineHandlers.size()) {
                snapshot->inlineHandlers[snapshot->inlineCount++] = handler;
            } else {
                snapshot->overflowHandlers.push_back(handler);
            }
        }

        std::shared_ptr<const SubscriberSnapshot> immutableSnapshot = std::move(snapshot);
#if defined(_LIBCPP_VERSION)
        std::atomic_store_explicit(
            &m_snapshot, std::move(immutableSnapshot), std::memory_order_release);
#else
        m_snapshot.store(std::move(immutableSnapshot), std::memory_order_release);
#endif
    }

    mutable std::mutex m_mutex;
    std::unordered_map<std::size_t, std::function<void(Args...)>> m_subscribers;
#if defined(_LIBCPP_VERSION)
    std::shared_ptr<const SubscriberSnapshot> m_snapshot{
#else
    std::atomic<std::shared_ptr<const SubscriberSnapshot>> m_snapshot{
#endif
        std::make_shared<const SubscriberSnapshot>()};
    std::size_t m_nextSubscriptionId = 1;
};

}
