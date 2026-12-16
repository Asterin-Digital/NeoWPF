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

namespace NeoWPF::UI {

struct Spacing {
    double Horizontal = 0.0;
    double Vertical = 0.0;

    constexpr Spacing() noexcept = default;

    constexpr Spacing(double uniform) noexcept
        : Horizontal(uniform), Vertical(uniform) {}

    constexpr Spacing(double horizontal, double vertical) noexcept
        : Horizontal(horizontal), Vertical(vertical) {}

    constexpr bool operator==(const Spacing& other) const noexcept {
        return Horizontal == other.Horizontal && Vertical == other.Vertical;
    }

    constexpr bool operator!=(const Spacing& other) const noexcept {
        return !(*this == other);
    }
};

}
