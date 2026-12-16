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

#include <NeoWPF/UI/Core/Element/FrameworkElement.h>
#include <NeoWPF/UI/Core/Media/Brush.h>

#include <memory>

namespace NeoWPF::UI {

class Control : public FrameworkElement {
public:
    static const Properties::DependencyProperty& PaddingProperty();
    static const Properties::DependencyProperty& BackgroundProperty();
    static const Properties::DependencyProperty& BorderBrushProperty();
    static const Properties::DependencyProperty& BorderThicknessProperty();

    Control() = default;
    ~Control() override;

    Thickness GetPadding() const noexcept;
    void SetPadding(Thickness padding) noexcept;
    void SetPadding(int left, int top, int right, int bottom) noexcept;

    double GetPaddingLeft() const noexcept;
    double GetPaddingTop() const noexcept;
    double GetPaddingRight() const noexcept;
    double GetPaddingBottom() const noexcept;
    double GetPaddingHorizontal() const noexcept;
    double GetPaddingVertical() const noexcept;

    std::shared_ptr<Brush> GetBackgroundBrush() const;
    void SetBackgroundBrush(std::shared_ptr<Brush> brush);

    std::shared_ptr<Brush> GetBorderBrush() const;
    void SetBorderBrush(std::shared_ptr<Brush> brush);

    double GetBorderThickness() const noexcept;
    void SetBorderThickness(double thickness) noexcept;

protected:
    virtual void OnPaddingChanged(Thickness padding);
    virtual void OnBackgroundBrushChanged(const std::shared_ptr<Brush>& brush);
    virtual void OnBorderBrushChanged(const std::shared_ptr<Brush>& brush);

    virtual void OnBorderThicknessChanged(double thickness);

protected:
    Thickness m_padding{};
    BrushSubscription m_backgroundBrushSubscription;
    BrushSubscription m_borderBrushSubscription;
    double m_borderThickness = 0.0;
};

}
