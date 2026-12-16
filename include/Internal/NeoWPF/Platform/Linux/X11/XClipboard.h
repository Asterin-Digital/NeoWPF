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

#include <NeoWPF/Contracts/IGeneral.h>
#include <NeoWPF/Platform/Linux/X11/XWindowing.h>

#include <X11/Xlib.h>

#undef Success
#undef None

#include <string>

namespace NeoWPF::Platform::Linux {

class XClipboard final : public NeoWPF::Contracts::IClipboard {
public:
    explicit XClipboard(XWindowing& windowing) noexcept;
    ~XClipboard() override;

    NeoWPF::Result<void> SetText(const std::wstring& text) override;
    void TryGetText(TextCallback callback) override;
    NeoWPF::Result<void> Clear() override;
    void ProcessSelectionRequest(const XEvent& event) noexcept;
    void ProcessSelectionNotify(const XEvent& event) noexcept;

private:
    XWindowing& m_windowing;
    ::Window m_owner = 0;
    Atom m_clipboard = 0;
    Atom m_utf8 = 0;
    Atom m_targets = 0;
    std::wstring m_ownedText;
    TextCallback m_pendingCallback;
};

}
