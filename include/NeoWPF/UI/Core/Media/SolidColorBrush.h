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

#include <NeoWPF/UI/Core/Media/Brush.h>

#include <cstdint>

namespace NeoWPF::UI {

/*
    @summary
    Paints an area with a single color.
*/
class SolidColorBrush final : public Brush {
public:
    SolidColorBrush();
    explicit SolidColorBrush(std::uint32_t argb);

    static const Properties::DependencyProperty& ArgbProperty();

    /*
        @summary
        Resolves this brush into a solid paint value.

        @param commandList
        The command list receiving any brush-specific render data.

        @param boundsX
        The left edge of the paint bounds.

        @param boundsY
        The top edge of the paint bounds.

        @param boundsWidth
        The width of the paint bounds.

        @param boundsHeight
        The height of the paint bounds.

        @returns
        The resolved solid paint.

        @internal
    */
    NeoWPF::Rendering::Paint ResolvePaint(
        NeoWPF::Rendering::CommandList& commandList,
        double boundsX,
        double boundsY,
        double boundsWidth,
        double boundsHeight) const override;

    /*
        @summary
        Gets the ARGB value used by this brush.

        @returns
        The packed ARGB value.
    */
        std::uint32_t GetArgb() const;

    /*
        @summary
        Sets the ARGB value used by this brush.

            @param argb
            The packed ARGB value.
    */
        void SetArgb(std::uint32_t argb);
};

}