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

#include <limits>

namespace NeoWPF::UI::Layout {

inline constexpr double Unbounded = std::numeric_limits<double>::infinity();

/*
    @summary
    Reports whether a layout size is a finite constraint.
*/
inline bool IsBounded(double size) noexcept
{
    return std::numeric_limits<double>::has_infinity && size < Unbounded;
}

}
