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

#include <NeoWPF/Rendering/Text/TextTypes.h>

#include <memory>
#include <vector>

namespace NeoWPF::Rendering::Text {

class TextRasterizer {
public:
    virtual ~TextRasterizer() = default;

    virtual TextBitmap Rasterize(const std::vector<GlyphInfo>& glyphs,
                                 const FontRequest& font,
                                 int fontSize) const = 0;
};

class FontDatabase;

std::unique_ptr<TextRasterizer> CreateFreeTypeTextRasterizer(const FontDatabase& fonts);

}
