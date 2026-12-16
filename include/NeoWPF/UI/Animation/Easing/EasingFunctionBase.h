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

namespace NeoWPF::UI::Animation::Easing {

/*
    @summary
    Defines how an animation progresses over time.
*/
enum class EasingMode {
    In,
    Out,
    InOut,
};

/*
    @summary
    Base class for easing functions.
*/
class EasingFunctionBase {
public:
    explicit EasingFunctionBase(EasingMode mode = EasingMode::In) noexcept
        : m_mode(mode) {}

    virtual ~EasingFunctionBase() = default;

    /*
        @summary
        Applies the configured easing mode to normalized time.

        @param normalizedTime
        Input time between zero and one.
    */
    double Ease(double normalizedTime) const noexcept;
    /*
        @summary
        Returns the configured easing mode.
    */
    EasingMode GetEasingMode() const noexcept { return m_mode; }
    /*
        @summary
        Sets the easing mode.

        @param mode
        Easing mode to apply.
    */
    void SetEasingMode(EasingMode mode) noexcept { m_mode = mode; }

protected:
    virtual double EaseIn(double normalizedTime) const noexcept = 0;

private:
    EasingMode m_mode;
};

}
