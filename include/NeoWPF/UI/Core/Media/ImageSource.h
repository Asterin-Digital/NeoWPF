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

#include <memory>
#include <string>

namespace NeoWPF::UI::Core::Media {

class ImageSource {
public:
    virtual ~ImageSource() = default;

    virtual int GetPixelWidth() const noexcept = 0;
    virtual int GetPixelHeight() const noexcept = 0;
    virtual bool TryGetPixels(const void*& outPixels, unsigned int& outStride) const noexcept = 0;

    virtual std::wstring ToString() const { return L"ImageSource"; }
};

}
