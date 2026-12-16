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

#include <NeoWPF/UI/Core/Media/Thickness.h>

namespace NeoWPF::UI::Layout {

inline constexpr double TouchMinTargetSize = 48.0;

/*
    @summary
    Describes coarse window layout facts used by responsive rules.
*/
enum class PointerPrecision {
    Fine,
    Coarse
};

/*
    @summary
    Stores window environment facts in device-independent units.
*/
struct LayoutEnvironment {
    double contentWidth = 0.0;
    double contentHeight = 0.0;
    Thickness safeArea;
    Thickness keyboard;
    PointerPrecision pointer = PointerPrecision::Fine;
    bool hover = true;
    double scale = 1.0;
};

}
