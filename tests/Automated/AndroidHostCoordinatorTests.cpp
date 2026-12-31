/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <gtest/gtest.h>

#include <NeoWPF/Platform/Android/AHostRescan.h>
#include <NeoWPF/Platform/Android/AThreadReaper.h>

#include <latch>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace {

using NeoWPF::Platform::Android::AHostRescan;
using NeoWPF::Platform::Android::AThreadReaper;

TEST(AndroidHostCoordinatorTests, RescanVisitsEveryRegisteredHost)
{
    const std::unordered_map<std::int64_t, int> hosts{
        {17, 0},
        {4, 0},
        {11, 0},
    };
    AHostRescan rescan;
    rescan.Request(17);

    std::vector<std::int64_t> visited;
    while (rescan.IsPending()) {
        const auto hostId = rescan.TakeNext(hosts);
        if (hostId != 0) {
            visited.push_back(hostId);
        }
    }

    EXPECT_EQ(visited, (std::vector<std::int64_t>{4, 11, 17}));
}

TEST(AndroidHostCoordinatorTests, NewNotificationFailureRestartsAndExtendsRescan)
{
    const std::unordered_map<std::int64_t, int> hosts{
        {4, 0},
        {11, 0},
        {17, 0},
    };
    AHostRescan rescan;
    rescan.Request(11);

    ASSERT_EQ(rescan.TakeNext(hosts), 4);
    rescan.Request(17);

    std::vector<std::int64_t> visited;
    while (rescan.IsPending()) {
        const auto hostId = rescan.TakeNext(hosts);
        if (hostId != 0) {
            visited.push_back(hostId);
        }
    }

    EXPECT_EQ(visited, (std::vector<std::int64_t>{4, 11, 17}));
}

TEST(AndroidHostCoordinatorTests, RescanSkipsHostsRemovedBeforeTheirTurn)
{
    std::unordered_map<std::int64_t, int> hosts{
        {4, 0},
        {11, 0},
        {17, 0},
    };
    AHostRescan rescan;
    rescan.Request(17);

    ASSERT_EQ(rescan.TakeNext(hosts), 4);
    hosts.erase(11);
    EXPECT_EQ(rescan.TakeNext(hosts), 17);
    EXPECT_EQ(rescan.TakeNext(hosts), 0);
    EXPECT_FALSE(rescan.IsPending());
}

TEST(AndroidHostCoordinatorTests, ReaperRejectsEmptyOperation)
{
    AThreadReaper reaper;

    EXPECT_FALSE(reaper.Enqueue({}));
}

TEST(AndroidHostCoordinatorTests, ReaperRunsQueuedOperationsInOrder)
{
    AThreadReaper reaper;
    std::latch completed(3);
    std::mutex mutex;
    std::vector<int> completedOperations;

    for (int operation = 0; operation < 3; ++operation) {
        ASSERT_TRUE(reaper.Enqueue([&, operation] {
            {
                std::lock_guard<std::mutex> lock(mutex);
                completedOperations.push_back(operation);
            }
            completed.count_down();
        }));
    }

    completed.wait();
    EXPECT_EQ(completedOperations, (std::vector<int>{0, 1, 2}));
}

}
