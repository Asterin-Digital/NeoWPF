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

#include <NeoWPF/Contracts/IWindowing.h>
#include <wayland-client.h>
#include <xdg-shell-client-protocol.h>
#include <fractional-scale-v1-client-protocol.h>

#include <cstdint>
#include <memory>
#include <vector>

namespace NeoWPF::Platform::Linux {
class WlWindow;
class WlClipboard;
}

namespace NeoWPF::Platform::Linux {

class WlWindowing final : public NeoWPF::Contracts::IWindowing {
public:
    WlWindowing() = default;
    ~WlWindowing();

    WlWindowing(const WlWindowing&) = delete;
    WlWindowing& operator=(const WlWindowing&) = delete;

    /*
        @internal
    */
    void* CreateWindow(
        const wchar_t* title,
        int width,
        int height,
        std::shared_ptr<NeoWPF::UI::Window> windowHost = nullptr) override;
    /*
        @internal
    */
    bool GetNativeWindowInfo(void* nativeWindowHandle,
                             std::uint64_t generationId,
                             NeoWPF::Contracts::NativeWindowInfo& outInfo) const noexcept override;
    /*
        @internal
    */
    bool IsWindowAlive(void* nativeWindowHandle) const noexcept override;
    /*
        @internal
    */
    void GetWindowSize(void* nativeWindowHandle, unsigned int& outWidth, unsigned int& outHeight) const noexcept override;
    /*
        @summary
        Returns the scale from Wayland surface coordinates to device-independent units.

        @param nativeWindowHandle
        Native window handle.

        @param outScaleFactor
        Receives the physical-pixel scale.

        @returns
        True when the window is configured.

        @internal
    */
    bool GetWindowScaleFactor(void* nativeWindowHandle,
                              double& outScaleFactor) const noexcept override;
    /*
        @internal
    */
    bool GetWindowInsets(void* nativeWindowHandle,
                         NeoWPF::Contracts::WindowInsets& outSafeArea,
                         NeoWPF::Contracts::WindowInsets& outKeyboard) const noexcept override;
    /*
        @internal
    */
    bool GetInputProfile(void* nativeWindowHandle,
                         NeoWPF::Contracts::InputProfile& outProfile) const noexcept override;
    /*
        @internal
    */
    void ResizeWindow(void* nativeWindowHandle, int width, int height) noexcept override;
    /*
        @internal
    */
    void ShowWindow(void* nativeWindowHandle) noexcept override;
    /*
        @internal
    */
    void HideWindow(void* nativeWindowHandle) noexcept override;
    /*
        @internal
    */
    void CloseWindow(void* nativeWindowHandle) noexcept override;
    /*
        @internal
    */
    void InvalidateWindow(void* nativeWindowHandle) noexcept override;
    /*
        @internal
    */
    bool PumpMessages(std::chrono::milliseconds timeout) override;
    /*
        @internal
    */
    int ExitCode() const noexcept override;
    /*
        @internal
    */
    void RequestQuit(int exitCode) noexcept override;
    /*
        @internal
    */
    void ShowFatalError(const std::wstring& title, const std::wstring& message) noexcept override;
    /*
        @internal
    */
    void SetConsoleVisible(bool visible) noexcept override;
    /*
        @internal
    */
    bool IsConsoleVisible() const noexcept override;

    /*
        @internal
    */
    bool Connect();
    /*
        @internal
    */
    void Disconnect() noexcept;
    /*
        @internal
    */
    bool IsConnected() const noexcept;

    /*
        @internal
    */
    wl_display* Display() const noexcept;
    /*
        @internal
    */
    wl_compositor* Compositor() const noexcept;
    /*
        @internal
    */
    wl_shm* Shm() const noexcept;
    /*
        @internal
    */
    wl_seat* Seat() const noexcept;
    /*
        @internal
    */
    wl_data_device_manager* DataDeviceManager() const noexcept;
    /*
        @summary
        Returns the integer scale reported for an output.

        @param output
        Wayland output.

        @returns
        The output scale, or zero when the output is unknown.

        @internal
    */
    int GetOutputScale(wl_output* output) const noexcept;
    /*
        @internal
    */
    void AttachClipboard(WlClipboard* clipboard) noexcept;
    /*
        @internal
    */
    void DetachClipboard(WlClipboard* clipboard) noexcept;
    /*
        @internal
    */
    void RegisterInputSerial(std::uint32_t serial) noexcept;
    /*
        @internal
    */
    std::uint32_t LastInputSerial() const noexcept;
    /*
        @internal
    */
    xdg_wm_base* XdgWmBase() const noexcept;
    /*
        @internal
    */
    bool HasXdgShell() const noexcept;
    /*
        @internal
    */
    wp_fractional_scale_manager_v1* FractionalScaleManager() const noexcept;

    /*
        @internal
    */
    static void HandleGlobal(void* data, wl_registry* registry, std::uint32_t name,
                             const char* interface, std::uint32_t version);
    /*
        @internal
    */
    static void HandleGlobalRemove(void* data, wl_registry* registry, std::uint32_t name);
    /*
        @summary
        Updates the integer scale reported by a Wayland output.

        @internal
    */
    static void HandleOutputScale(void* data, wl_output* output, int32_t scale);

private:
    struct OutputState {
        std::uint32_t name = 0;
        wl_output* output = nullptr;
        int scale = 1;
    };

    WlWindow* FindWindow(void* nativeWindowHandle) noexcept;
    const WlWindow* FindWindow(void* nativeWindowHandle) const noexcept;

    wl_display* m_display = nullptr;
    wl_registry* m_registry = nullptr;
    wl_compositor* m_compositor = nullptr;
    wl_shm* m_shm = nullptr;
    wl_seat* m_seat = nullptr;
    wl_data_device_manager* m_dataDeviceManager = nullptr;
    xdg_wm_base* m_xdgWmBase = nullptr;
    wp_fractional_scale_manager_v1* m_fractionalScaleManager = nullptr;
    std::vector<OutputState> m_outputs;
    bool m_hasXdgShell = false;
    WlClipboard* m_clipboard = nullptr;
    std::uint32_t m_lastInputSerial = 0;
    std::vector<std::unique_ptr<WlWindow>> m_windows;
    int m_exitCode = 0;
    bool m_consoleVisible = false;
};

}