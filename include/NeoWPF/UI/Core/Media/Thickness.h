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

struct Thickness {
    double Left = 0.0;
    double Top = 0.0;
    double Right = 0.0;
    double Bottom = 0.0;

    constexpr Thickness() noexcept = default;

    constexpr Thickness(double uniform) noexcept
        : Left(uniform), Top(uniform), Right(uniform), Bottom(uniform) {}

    constexpr Thickness(double left, double top, double right, double bottom) noexcept
        : Left(left), Top(top), Right(right), Bottom(bottom) {}

    constexpr double Horizontal() const noexcept { return Left + Right; }
    constexpr double Vertical() const noexcept { return Top + Bottom; }

    constexpr bool operator==(const Thickness& other) const noexcept {
        return Left == other.Left && Top == other.Top && Right == other.Right && Bottom == other.Bottom;
    }

    constexpr bool operator!=(const Thickness& other) const noexcept {
        return !(*this == other);
    }
};

}
