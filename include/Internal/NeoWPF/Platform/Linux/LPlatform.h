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

#include <NeoWPF/Contracts/IPlatform.h>
#include <NeoWPF/Contracts/IGeneral.h>
#include <NeoWPF/Contracts/IWindowChrome.h>
#include <NeoWPF/Contracts/IWindowing.h>
#include <NeoWPF/Platform/CurlHttp.h>
#include <NeoWPF/Platform/Linux/LCompositor.h>
#include <NeoWPF/Platform/Linux/LFileDialog.h>
#include <NeoWPF/Platform/Linux/LImageDecoding.h>
#include <NeoWPF/Rendering/Vulkan/VulkanRendering.h>

#include <memory>

namespace NeoWPF::Platform::Linux {

class LPlatform final : public NeoWPF::Contracts::IPlatform {
public:
    LPlatform();
    ~LPlatform() override;

    NeoWPF::Contracts::IClipboard& Clipboard() noexcept override;
    NeoWPF::Contracts::IWindowing& Windowing() noexcept override;
    NeoWPF::Contracts::IRendering& Rendering() noexcept override;
    NeoWPF::Contracts::IWindowChrome* Chrome() noexcept override;
    /*
        @summary
        Returns the Linux platform identifier.

        @internal
    */
    NeoWPF::Platform::Capabilities::PlatformId GetPlatformId() const noexcept override;
    NeoWPF::Core::DeviceCategory GetDeviceCategory() const noexcept override;
    int RunApplication(std::chrono::seconds startupTimeout) override;
    NeoWPF::Result<std::vector<std::uint8_t>> LoadResourceData(const std::wstring& resourcePath) override;
    /*
        @summary
        Returns the directory containing the Linux executable.

        @returns
        The executable directory, or the failure reason when it cannot be resolved.

        @internal
    */
    NeoWPF::Result<std::filesystem::path> GetExecutableDirectory() const override;
    /*
        @summary
        Returns the Linux per-user data directory.

        @internal
    */
    NeoWPF::Result<std::filesystem::path> GetAppDataDirectory() const override;
    NeoWPF::Result<std::vector<std::uint8_t>> FetchHttpResource(const std::wstring& url) override;
    NeoWPF::Contracts::FileDialogResult ShowOpenFileDialog(
        const std::wstring& title,
        const std::wstring& initialDirectory,
        const std::vector<NeoWPF::Contracts::FileDialogFilter>& filters,
        bool allowMultiSelect = false) override;
    NeoWPF::Contracts::FileDialogResult ShowSaveFileDialog(
        const std::wstring& title,
        const std::wstring& initialDirectory,
        const std::wstring& defaultFileName,
        const std::vector<NeoWPF::Contracts::FileDialogFilter>& filters) override;
    NeoWPF::Result<NeoWPF::Contracts::DecodedImage> DecodeImageFromMemory(
        const std::vector<std::uint8_t>& data, int decodeWidth, int decodeHeight) override;
    NeoWPF::Result<NeoWPF::Contracts::DecodedImage> DecodeImageFile(
        const std::wstring& filePath, int decodeWidth, int decodeHeight) override;
    NeoWPF::Result<void> RegisterFontFile(const std::wstring& filePath) override;
    NeoWPF::Result<void> RegisterFontMemory(
        const unsigned char* data, std::size_t size, const std::wstring& familyName) override;
    std::wstring ResolveFontFamily(const std::wstring& requestedFontFamily) override;
    int CaptureCallStack(NeoWPF::Diagnostics::CallStackEntry* entries,
                         int maxEntries, int skipFrames) noexcept override;
    void InstallCrashHandler() noexcept override;
    void UninstallCrashHandler() noexcept override;
    std::wstring CurrentModulePath() const override;
    std::uint32_t CurrentThreadId() const noexcept override;

private:
    std::filesystem::path m_applicationDataDirectory;
    NeoWPF::Platform::CurlHttp m_http;
    LImageDecoding m_imageDecoding;
    LCompositor m_compositor;
    NeoWPF::Rendering::Vulkan::VulkanRendering m_rendering;
};

}
