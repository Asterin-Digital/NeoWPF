/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/Diagnostics/FailureHooks.h>
#include <atomic>

namespace NeoWPF::Diagnostics {

static std::atomic<FailureHookPoint> s_failureHookPoint{FailureHookPoint::None};

void SetFailureHookPoint(FailureHookPoint point)
{

// prevent devs from running this in Release builds
#if defined(_DEBUG)
    s_failureHookPoint.store(point, std::memory_order_release);
#else
    (void)point;
    s_failureHookPoint.store(FailureHookPoint::None, std::memory_order_release);
#endif
}

FailureHookPoint GetFailureHookPoint()
{
// prevent devs from running this in Release builds
#if defined(_DEBUG)
    return s_failureHookPoint.load(std::memory_order_acquire);
#else
    return FailureHookPoint::None;
#endif
}

}
