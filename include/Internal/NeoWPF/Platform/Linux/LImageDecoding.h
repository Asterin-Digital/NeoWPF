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
#include <string>
#include <vector>

namespace NeoWPF::Platform::Linux {

class LImageDecoding final {
public:
    bool DecodeImageFromMemory(const std::vector<std::uint8_t>& data,
                               std::vector<std::uint8_t>& outPixels,
                               int& outWidth, int& outHeight,
                               int decodeWidth, int decodeHeight) const;
    bool DecodeImageFile(const std::wstring& filePath,
                         std::vector<std::uint8_t>& outPixels,
                         int& outWidth, int& outHeight,
                         int decodeWidth, int decodeHeight) const;
};

}