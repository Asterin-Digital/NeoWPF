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

#include <NeoWPF/Rendering/Geometry/PrimitiveTessellation.h>

#include <vector>

namespace NeoWPF::Rendering {

/*
    @summary
    Tessellates an annular arc into clipped triangle-list vertices.

    @param vertices
    The output triangle-list vertices. Existing contents are replaced.

    @param centerX
    The horizontal coordinate of the arc center.

    @param centerY
    The vertical coordinate of the arc center.

    @param radius
    The distance from the center to the middle of the arc thickness.

    @param thickness
    The radial thickness of the arc.

    @param startAngleRadians
    The clockwise angle from the top of the circle where the arc begins.

    @param sweepAngleRadians
    The signed sweep angle, clamped to one revolution in either direction.

    @param clip
    The clipping rectangle.

    @internal
*/
void TessellateAnnularArc(
    std::vector<GeometryVertex>& vertices,
    double centerX,
    double centerY,
    double radius,
    double thickness,
    double startAngleRadians,
    double sweepAngleRadians,
    const ClipRect& clip);

}