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

#include <NeoWPF/Rendering/Paint/GradientDesc.h>

#include <cstddef>
#include <cstdint>
#include <span>

namespace NeoWPF::Rendering {

constexpr std::uint32_t kGradientRampWidth = 256;
constexpr std::uint32_t kGradientRampHeight = 256;

/*
    @summary
    Bakes gradient stops into a compact color ramp.

    @param stops
    The gradient stops to sample.

    @param output
    Output RGBA pixels.

    @param width
    Number of pixels to write.

    @internal
*/
void BakeRamp(std::span<const GradientStopDesc> stops, std::span<std::uint32_t> output, std::size_t width);

/*
    @summary
    Computes a cache key for gradient and stop data in a ramp atlas.

    @internal
*/
std::uint64_t ComputeGradientAtlasHash(
    std::span<const GradientDesc> gradients,
    std::span<const GradientStopDesc> stops) noexcept;


}
