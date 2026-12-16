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

#include <NeoWPF/UI/Animation/Easing/EasingFunctionBase.h>

namespace NeoWPF::UI::Animation::Easing {

class QuadraticEase final : public EasingFunctionBase {
public:
    using EasingFunctionBase::EasingFunctionBase;

protected:
    double EaseIn(double normalizedTime) const noexcept override;
};

class CubicEase final : public EasingFunctionBase {
public:
    using EasingFunctionBase::EasingFunctionBase;

protected:
    double EaseIn(double normalizedTime) const noexcept override;
};

class SineEase final : public EasingFunctionBase {
public:
    using EasingFunctionBase::EasingFunctionBase;

protected:
    double EaseIn(double normalizedTime) const noexcept override;
};

class CircleEase final : public EasingFunctionBase {
public:
    using EasingFunctionBase::EasingFunctionBase;

protected:
    double EaseIn(double normalizedTime) const noexcept override;
};

}
