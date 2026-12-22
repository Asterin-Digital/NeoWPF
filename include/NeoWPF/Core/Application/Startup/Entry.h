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

#include <NeoWPF/Core/Application/Startup/LaunchContext.h>

namespace NeoWPF::Core {

/*
    @summary
    Runs the application using the supplied launch information.

    @param launch
    Read-only information supplied by the platform entry point.

    @returns
    The application exit code.
*/
int Entry(const LaunchContext& launch);

}
