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

#include <algorithm>

namespace NeoWPF::UI {

enum class TextHorizontalAlignment {
    Left,
    Center,
    Right
};

enum class TextVerticalAlignment {
    Top,
    Center,
    Bottom
};

class TextAlignment {
public:
    static void ApplyTextAlignment(
        double contentWidth,
        double contentHeight,
        double availableWidth,
        double availableHeight,
        TextHorizontalAlignment horizontalAlignment,
        TextVerticalAlignment verticalAlignment,
        double& outX,
        double& outY) noexcept;

    static double GetBlockVerticalOffset(double contentWidth, double contentHeight, double viewportHeight,
                                         TextVerticalAlignment alignment) noexcept;

    static double GetLineHorizontalOffset(double lineWidth, double viewportWidth,
                                         TextHorizontalAlignment alignment) noexcept;

    static void ApplyTextAlignmentF(
        double contentWidth,
        double contentHeight,
        double availableWidth,
        double availableHeight,
        TextHorizontalAlignment horizontalAlignment,
        TextVerticalAlignment verticalAlignment,
        float& outX,
        float& outY) noexcept;

    static float GetBlockVerticalOffsetF(double contentWidth, double contentHeight, double viewportHeight,
                                         TextVerticalAlignment alignment) noexcept;

    static float GetLineHorizontalOffsetF(double lineWidth, double viewportWidth,
                                          TextHorizontalAlignment alignment) noexcept;
};

}
