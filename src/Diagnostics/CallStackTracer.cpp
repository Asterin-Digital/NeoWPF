/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/Diagnostics/CallStackTracer.h>
#include <NeoWPF/Platform/PlatformRegistry.h>

namespace NeoWPF::Diagnostics {

int CaptureCallStack(CallStackEntry* entries, int maxEntries, int skipFrames) noexcept
{
    auto* platform = NeoWPF::Platform::CurrentPlatform();
    return platform ? platform->CaptureCallStack(entries, maxEntries, skipFrames) : 0;
}

}
