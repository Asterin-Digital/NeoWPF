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

#include <cstdint>

namespace NeoWPF::Rendering {

struct Paint {
    enum class Kind : std::uint8_t {
        Solid,
        LinearGradient,
        RadialGradient,
    };

    Kind kind = Kind::Solid;
    std::uint32_t color = 0;
    std::uint32_t gradientIndex = 0;

    static Paint Solid(std::uint32_t argb) noexcept
    {
        return {Kind::Solid, argb, 0};
    }

    static Paint LinearGradient(std::uint32_t index) noexcept
    {
        return {Kind::LinearGradient, 0, index};
    }

    static Paint RadialGradient(std::uint32_t index) noexcept
    {
        return {Kind::RadialGradient, 0, index};
    }

    bool IsEmpty() const noexcept
    {
        return kind == Kind::Solid && ((color >> 24) & 0xFFu) == 0;
    }
};

}
