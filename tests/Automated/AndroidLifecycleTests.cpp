/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <gtest/gtest.h>

#include <NeoWPF/Platform/Android/AHostLifecycle.h>

namespace {

using NeoWPF::Platform::Android::AHostLifecycle;

TEST(AndroidHostLifecycleTests, PendingStartAdmitsCallbacksBeforeActivation)
{
    AHostLifecycle lifecycle;

    // startup events can arrive before this host owns the process platform
    ASSERT_TRUE(lifecycle.BeginPendingStart());
    EXPECT_EQ(lifecycle.GetState(), AHostLifecycle::State::PendingStart);
    EXPECT_FALSE(lifecycle.CompleteApplication());
    ASSERT_TRUE(lifecycle.BeginCallback());
    ASSERT_TRUE(lifecycle.BeginCommand());
    lifecycle.EndCallback();
    lifecycle.EndCommand();

    EXPECT_TRUE(lifecycle.ActivatePendingStart());
    EXPECT_EQ(lifecycle.GetState(), AHostLifecycle::State::Active);
    EXPECT_TRUE(lifecycle.CompleteApplication());
}

TEST(AndroidHostLifecycleTests, CompletesApplicationOnlyOnce)
{
    AHostLifecycle lifecycle;

    EXPECT_TRUE(lifecycle.CompleteApplication());
    EXPECT_FALSE(lifecycle.CompleteApplication());
    EXPECT_EQ(
        lifecycle.GetState(),
        AHostLifecycle::State::ApplicationCompleted);
}

TEST(AndroidHostLifecycleTests, RetirementClosesAdmissionAndWaitsForLeases)
{
    AHostLifecycle lifecycle;
    ASSERT_TRUE(lifecycle.BeginCallback());
    ASSERT_TRUE(lifecycle.BeginCommand());

    lifecycle.BeginDestroy();
    ASSERT_EQ(lifecycle.GetState(), AHostLifecycle::State::Retiring);
    EXPECT_FALSE(lifecycle.BeginCallback());
    EXPECT_FALSE(lifecycle.BeginCommand());
    EXPECT_FALSE(lifecycle.CompleteApplication());
    EXPECT_FALSE(lifecycle.IsCallbackDrainComplete());
    EXPECT_FALSE(lifecycle.IsActivityDrainComplete());

    lifecycle.EndCallback();
    EXPECT_TRUE(lifecycle.IsCallbackDrainComplete());
    EXPECT_FALSE(lifecycle.IsActivityDrainComplete());
    lifecycle.EndCommand();
    EXPECT_TRUE(lifecycle.IsActivityDrainComplete());
    EXPECT_EQ(lifecycle.GetState(), AHostLifecycle::State::Retiring);
}

TEST(AndroidHostLifecycleTests, ReleaseWaitsForEveryIndependentCompletionGate)
{
    AHostLifecycle lifecycle;
    ASSERT_TRUE(lifecycle.TrackSurfaceLease());
    ASSERT_TRUE(lifecycle.BeginCallback());
    ASSERT_TRUE(lifecycle.BeginCommand());

    // native teardown can finish before callbacks, commands, or Java leases do
    lifecycle.BeginDestroy();
    lifecycle.MarkApplicationNotStarted();
    lifecycle.MarkThreadFinished();
    lifecycle.MarkThreadJoined();
    lifecycle.MarkRendererCompleted();
    lifecycle.MarkRetirementPumpRequested();

    EXPECT_FALSE(lifecycle.MarkReleased());
    EXPECT_FALSE(lifecycle.GetSnapshot().activityReleased);

    lifecycle.EndCallback();
    EXPECT_FALSE(lifecycle.IsReadyForRelease());
    lifecycle.EndCommand();
    lifecycle.MarkActivityReleased();
    EXPECT_FALSE(lifecycle.IsReadyForRelease());

    EXPECT_TRUE(lifecycle.AcknowledgeSurfaceLease());
    EXPECT_FALSE(lifecycle.AcknowledgeSurfaceLease());
    EXPECT_TRUE(lifecycle.IsReadyForRelease());
    EXPECT_TRUE(lifecycle.MarkReleased());
    EXPECT_EQ(lifecycle.GetState(), AHostLifecycle::State::Released);
    EXPECT_FALSE(lifecycle.BeginCallback());
    EXPECT_FALSE(lifecycle.TrackSurfaceLease());
}

TEST(AndroidHostLifecycleTests, ThreadMustFinishBeforeItCanBeMarkedJoined)
{
    AHostLifecycle lifecycle;

    lifecycle.BeginDestroy();
    lifecycle.MarkThreadJoined();
    EXPECT_FALSE(lifecycle.GetSnapshot().threadJoined);

    lifecycle.MarkApplicationNotStarted();
    lifecycle.MarkThreadFinished();
    lifecycle.MarkThreadJoined();
    EXPECT_TRUE(lifecycle.GetSnapshot().threadJoined);
}

}
