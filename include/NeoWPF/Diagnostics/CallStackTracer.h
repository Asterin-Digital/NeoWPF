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

#include <cstddef>

namespace NeoWPF::Diagnostics {

struct CallStackEntry {
    void* address = nullptr;
    char symbol[256] = {0};
};

int CaptureCallStack(CallStackEntry* entries, int maxEntries, int skipFrames = 0) noexcept;

}