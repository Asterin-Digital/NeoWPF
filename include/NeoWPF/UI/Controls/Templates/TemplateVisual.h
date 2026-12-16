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

#include <string>

#include <NeoWPF/Rendering/Renderer.h>
#include <NeoWPF/UI/Core/Element/Visual.h>
#include <NeoWPF/UI/Core/Media/Brush.h>
#include <NeoWPF/UI/Core/Media/CornerRadius.h>
#include <NeoWPF/UI/Core/Transform/Transform.h>

namespace NeoWPF::UI::Templates {

class TemplateVisual : public NeoWPF::UI::Visual {
public:
    /*
        @summary
        Creates a new template visual.

        @param name
        The visual name.
    */
    explicit TemplateVisual(const std::string& name = {});

    /*
        @summary
        Sets the visual rectangle.

        @param x
        The x position.

        @param y
        The y position.

        @param width
        The visual width.

        @param height
        The visual height.
    */
    void SetRect(double x, double y, double width, double height) noexcept;

    /*
        @summary
        Returns the visual x position.

        @returns
        The x position in pixels.
    */
    double GetX() const noexcept { return m_x; }

    /*
        @summary
        Returns the visual y position.

        @returns
        The y position in pixels.
    */
    double GetY() const noexcept { return m_y; }

    /*
        @summary
        Returns the visual width.

        @returns
        The width in pixels.
    */
    double GetWidth() const noexcept { return m_width; }

    /*
        @summary
        Returns the visual height.

        @returns
        The height in pixels.
    */
    double GetHeight() const noexcept { return m_height; }

    /*
        @summary
        Sets the fill brush.

        @param brush
        The brush used to paint the fill.
    */
    void SetFillBrush(std::shared_ptr<NeoWPF::UI::Brush> brush) noexcept;

    /*
        @summary
        Sets the border brush.

        @param brush
        The brush used to paint the border.
    */
    void SetBorderBrush(std::shared_ptr<NeoWPF::UI::Brush> brush) noexcept;

    /*
        @summary
        Sets the border thickness.

        @param thickness
        The border thickness in pixels.
    */
    void SetBorderThickness(int thickness) noexcept;

    /*
        @summary
        Sets the corner radius.

        @param cornerRadius
        The corner radius values.
    */
    void SetCornerRadius(NeoWPF::UI::CornerRadius cornerRadius) noexcept;

    /*
        @summary
        Returns the corner radius.

        @returns
        The current corner radius.
    */
    NeoWPF::UI::CornerRadius GetCornerRadius() const noexcept;

    /*
        @summary
        Sets the opacity.

        @param opacity
        The opacity value.
    */
    void SetOpacity(float opacity) noexcept;

    /*
        @summary
        Returns the opacity.

        @returns
        The current opacity.
    */
    float GetOpacity() const noexcept;

    /*
        @summary
        Sets the clip rectangle.

        @param clip
        The clip rectangle to apply.
    */
    void SetClipRect(const NeoWPF::Rendering::ClipRect& clip) noexcept;

    /*
        @summary
        Sets the rotation.

        @param rotationRadians
        The rotation in radians.

        @param pivotX
        The world-space X coordinate of the rotation pivot.

        @param pivotY
        The world-space Y coordinate of the rotation pivot.
    */
    void SetRotation(float rotationRadians, float pivotX = 0.0f, float pivotY = 0.0f) noexcept;

    /*
        @summary
        Returns the rotation.

        @returns
        The current rotation in radians.
    */
    float GetRotation() const noexcept;

    /*
        @summary
        Builds the render commands for the visual.

        @param commands
        The command list to fill.

        @internal
    */
    void BuildRenderCommands(NeoWPF::Rendering::CommandList& commands) override;

private:
    std::string m_name;
    double m_x = 0.0;
    double m_y = 0.0;
    double m_width = 0.0;
    double m_height = 0.0;
    std::shared_ptr<NeoWPF::UI::Brush> m_fillBrush;
    std::shared_ptr<NeoWPF::UI::Brush> m_borderBrush;
    int m_borderThickness = 0;
    NeoWPF::UI::CornerRadius m_cornerRadius;
    float m_opacity = 1.0f;
    NeoWPF::Rendering::ClipRect m_clip{};
    float m_rotation = 0.0f;
    float m_rotationPivotX = 0.0f;
    float m_rotationPivotY = 0.0f;
};

} 
