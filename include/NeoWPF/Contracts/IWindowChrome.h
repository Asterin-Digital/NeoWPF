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

namespace NeoWPF::Contracts {

enum class ChromeMode {
    Native,
    Custom,
    None,
};

enum class ResizeEdge {
    Left,
    Right,
    Top,
    Bottom,
    TopLeft,
    TopRight,
    BottomLeft,
    BottomRight,
};

enum class ChromeHitTestResult {
    Client,
    Drag,
    ResizeLeft,
    ResizeRight,
    ResizeTop,
    ResizeBottom,
    ResizeTopLeft,
    ResizeTopRight,
    ResizeBottomLeft,
    ResizeBottomRight,
    MinimizeButton,
    MaximizeButton,
    CloseButton,
};

using ChromeHitTestCallback = ChromeHitTestResult (*)(void* userData, int clientX, int clientY);

class IWindowChrome {
public:
    virtual ~IWindowChrome() = default;

    virtual ChromeMode DefaultChromeMode() const noexcept = 0;
    virtual bool SupportsMode(ChromeMode mode) const noexcept = 0;

    virtual bool SetChromeMode(void* nativeWindowHandle, ChromeMode mode) noexcept = 0;
    virtual ChromeMode GetChromeMode(void* nativeWindowHandle) const noexcept = 0;

    virtual void SetTitleBarHitTest(void* nativeWindowHandle,
                                   ChromeHitTestCallback callback,
                                   void* userData) noexcept = 0;

    virtual void BeginInteractiveMove(void* nativeWindowHandle) noexcept = 0;
    virtual void BeginInteractiveResize(void* nativeWindowHandle, ResizeEdge edge) noexcept = 0;
    virtual void SetMaximized(void* nativeWindowHandle, bool maximized) noexcept = 0;
    virtual bool IsZoomed(void* nativeWindowHandle) const noexcept = 0;
    virtual bool IsMaximized(void* nativeWindowHandle) const noexcept = 0;
    virtual void SetMinimized(void* nativeWindowHandle) noexcept = 0;

    virtual bool SetNativeCaptionColor(void* nativeWindowHandle,
                                      std::uint32_t argbColor) noexcept = 0;
};

}
