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

struct CornerRadius {
    float TopLeft = 0.0f;
    float TopRight = 0.0f;
    float BottomRight = 0.0f;
    float BottomLeft = 0.0f;

    constexpr CornerRadius() noexcept = default;

    constexpr CornerRadius(float uniformRadius) noexcept
        : TopLeft(uniformRadius), TopRight(uniformRadius), BottomRight(uniformRadius), BottomLeft(uniformRadius) {}

    constexpr CornerRadius(float topLeft, float topRight, float bottomRight, float bottomLeft) noexcept
        : TopLeft(topLeft), TopRight(topRight), BottomRight(bottomRight), BottomLeft(bottomLeft) {}

    bool operator==(const CornerRadius& other) const noexcept {
        return TopLeft == other.TopLeft && TopRight == other.TopRight &&
               BottomRight == other.BottomRight && BottomLeft == other.BottomLeft;
    }

    bool operator!=(const CornerRadius& other) const noexcept {
        return !(*this == other);
    }
};

}