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

#include <NeoWPF/UI/Layout/Panel/Panel.h>
#include <NeoWPF/UI/Properties/DependencyProperty.h>

namespace NeoWPF::UI {

/*
    @summary
    Positions child elements at explicit coordinates within the panel.

    @details
    Left takes precedence over Right and Top takes precedence over Bottom.
    An unset coordinate is represented by NaN and places the child at the origin
    when no opposing coordinate is set.
*/
class Canvas : public Panel {
public:
    using Panel::AddChild;

    Canvas() noexcept;

    static const Properties::DependencyProperty& LeftProperty();
    static const Properties::DependencyProperty& TopProperty();
    static const Properties::DependencyProperty& RightProperty();
    static const Properties::DependencyProperty& BottomProperty();

    /*
        @summary
        Returns the left coordinate assigned to an element.
    */
    static double GetLeft(const Visual* element) noexcept;
    /*
        @summary
        Sets the left coordinate assigned to an element.
    */
    static void SetLeft(Visual* element, double value) noexcept;
    /*
        @summary
        Returns the top coordinate assigned to an element.
    */
    static double GetTop(const Visual* element) noexcept;
    /*
        @summary
        Sets the top coordinate assigned to an element.
    */
    static void SetTop(Visual* element, double value) noexcept;
    /*
        @summary
        Returns the right coordinate assigned to an element.
    */
    static double GetRight(const Visual* element) noexcept;
    /*
        @summary
        Sets the right coordinate assigned to an element.
    */
    static void SetRight(Visual* element, double value) noexcept;
    /*
        @summary
        Returns the bottom coordinate assigned to an element.
    */
    static double GetBottom(const Visual* element) noexcept;
    /*
        @summary
        Sets the bottom coordinate assigned to an element.
    */
    static void SetBottom(Visual* element, double value) noexcept;

    /*
        @summary
        Measures children without constraining them to the Canvas viewport.

        @param availableWidth
        Width available to the Canvas.

        @param availableHeight
        Height available to the Canvas.

        @internal
    */
    void MeasureOverride(double availableWidth, double availableHeight) override;

    /*
        @summary
        Arranges each child at its Canvas coordinates.

        @param finalWidth
        Width assigned to the Canvas.

        @param finalHeight
        Height assigned to the Canvas.

        @internal
    */
    void Arrange(double finalWidth, double finalHeight) override;
};

}