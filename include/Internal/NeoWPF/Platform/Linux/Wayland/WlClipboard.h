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
#include <wayland-client.h>

#include <string>
#include <vector>

namespace NeoWPF::Platform::Linux {

class WlWindowing;

class WlClipboard final : public NeoWPF::Contracts::IClipboard {
public:
    explicit WlClipboard(WlWindowing& windowing) noexcept;
    ~WlClipboard() override;

    WlClipboard(const WlClipboard&) = delete;
    WlClipboard& operator=(const WlClipboard&) = delete;

    NeoWPF::Result<void> SetText(const std::wstring& text) override;
    void TryGetText(TextCallback callback) override;
    NeoWPF::Result<void> Clear() override;

    void ProcessPendingReads() noexcept;
    const std::wstring& OwnedText() const noexcept { return m_ownedText; }
    void SourceCancelled(wl_data_source* source) noexcept;
    void OfferCreated(wl_data_offer* offer) noexcept;
    void OfferMimeType(wl_data_offer* offer, const char* mimeType) noexcept;
    void SelectionChanged(wl_data_offer* offer) noexcept;

private:
    bool EnsureDevice() noexcept;
    void CompleteRead(NeoWPF::Contracts::ClipboardTextResult result) noexcept;
    void ResetOffer() noexcept;

    WlWindowing& m_windowing;
    wl_data_device* m_dataDevice = nullptr;
    wl_data_source* m_source = nullptr;
    wl_data_offer* m_selectionOffer = nullptr;
    wl_data_offer* m_pendingOffer = nullptr;
    std::wstring m_ownedText;
    std::vector<std::string> m_offerMimeTypes;
    int m_pendingReadFd = -1;
    std::string m_pendingReadText;
    TextCallback m_pendingCallback;
};

}