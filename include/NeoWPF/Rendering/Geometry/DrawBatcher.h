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

#include <NeoWPF/Rendering/Renderer.h>

#include <cstddef>
#include <cstdint>
#include <vector>

namespace NeoWPF::Rendering {

/*
    @summary
    Identifies the pipeline class used by a contiguous draw batch.

    @internal
*/
enum class DrawBatchKind : std::uint8_t {
    Solid,
    LinearGradient,
    RadialGradient,
    Textured,
};

/*
    @summary
    Describes a contiguous range of compatible render commands.

    @internal
*/
struct DrawBatch {
    DrawBatchKind kind;
    std::size_t firstCommand;
    std::size_t commandCount;
    std::uint32_t textureId;
    std::uint32_t gradientIndex;
};

/*
    @summary
    Groups adjacent commands without changing their order.

    @param commands
    The command list to batch.

    @returns
    Contiguous batches in painter's order.

    @internal
*/
std::vector<DrawBatch> BuildDrawBatches(const CommandList& commands);

}