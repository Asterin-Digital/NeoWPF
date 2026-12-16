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

namespace NeoWPF::Diagnostics {

/*
    @summary
    Describes diagnostics failure hook points that can be used to force init failures.

    @internal
*/
enum class FailureHookPoint {
    None = 0,
    LoadD3D11Dll,
    CreateD3D11Device,
    CreateD3D11SwapChain,
    CompileShaders,
    //DWriteCreateFactory, // dont need it for now
};

/*
    @summary
    Configures the currently enabled diagnostics failure hook point.

    @param point
    The failure hook point to enable.

    @internal
*/
void SetFailureHookPoint(FailureHookPoint point);

/*
    @summary
    Returns the currently configured diagnostics failure hook point.

    @internal
*/
FailureHookPoint GetFailureHookPoint();

}
