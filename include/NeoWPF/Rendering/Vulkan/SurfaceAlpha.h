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

#include <vulkan/vulkan.h>

#include <array>
#include <cstdint>
#include <optional>

namespace NeoWPF::Rendering::Vulkan {

inline std::optional<VkCompositeAlphaFlagBitsKHR> SelectSurfaceCompositeAlpha(
    bool transparent, VkCompositeAlphaFlagsKHR supported) noexcept
{
    if (transparent) {
        if ((supported & VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR) != 0) {
            return VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR;
        }
        return std::nullopt;
    }
    if ((supported & VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR) != 0) {
        return VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    }
    if ((supported & VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR) != 0) {
        return VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR;
    }
    return std::nullopt;
}

inline std::array<float, 4> ToSurfaceClearColor(std::uint32_t argb,
                                               bool premultiplied) noexcept
{
    const float alpha = static_cast<float>((argb >> 24) & 0xFF) / 255.0f;
    const float red = static_cast<float>((argb >> 16) & 0xFF) / 255.0f;
    const float green = static_cast<float>((argb >> 8) & 0xFF) / 255.0f;
    const float blue = static_cast<float>(argb & 0xFF) / 255.0f;
    const float multiplier = premultiplied ? alpha : 1.0f;
    return {red * multiplier, green * multiplier, blue * multiplier, alpha};
}

}