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
#include <functional>
#include <optional>
#include <string>
#include <vector>

#include <NeoWPF/Feedback/Result.h>

namespace NeoWPF::Contracts {

struct FileDialogFilter {
    std::wstring Name;
    std::vector<std::wstring> Extensions;
};

/*
    @summary
    Contains files selected by a completed file dialog.
*/
struct FileDialogSelection {
    std::wstring FileName;
    std::vector<std::wstring> FileNames;
};

/*
    @summary
    Represents a file dialog selection, cancellation, or failure.
*/
using FileDialogResult = NeoWPF::Result<std::optional<FileDialogSelection>>;

/*
    @summary
    Represents clipboard text, no available text, or a read failure.
*/
using ClipboardTextResult = NeoWPF::Result<std::optional<std::wstring>>;

/*
    @summary
    Contains decoded RGBA image pixels and their dimensions.
*/
struct DecodedImage {
    std::vector<std::uint8_t> Pixels;
    int Width = 0;
    int Height = 0;
};

class IClipboard {
public:
    using TextCallback = std::function<void(ClipboardTextResult)>;

    virtual ~IClipboard() = default;

    virtual NeoWPF::Result<void> SetText(const std::wstring& text) = 0;
    virtual void TryGetText(TextCallback callback) = 0;
    virtual NeoWPF::Result<void> Clear() = 0;
};

}