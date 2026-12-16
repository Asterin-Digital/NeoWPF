/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/Diagnostics/Logger.h>
#include <NeoWPF/Rendering/Renderer.h>
#include <NeoWPF/Rendering/ShaderSources.h>
#include <d3d11.h>
#include <wrl.h>
#include <vector>
#include <cstdint>
#include <unordered_map>
#include <mutex>

using Microsoft::WRL::ComPtr;
using namespace NeoWPF::Rendering;

namespace NeoWPF::Rendering {
namespace D3D11 {
    extern ComPtr<ID3D11Device> g_device;
    extern ComPtr<ID3D11DeviceContext> g_context;
    extern ComPtr<ID3D11Buffer> g_constantBuffer;
    constexpr bool kUseUpdateSubresourceForTextureUpload = false;

    static std::unordered_map<uint32_t, ComPtr<ID3D11Texture2D>> g_textures;
    static std::unordered_map<uint32_t, ComPtr<ID3D11ShaderResourceView>> g_textureViews;
    static std::mutex g_textureMutex;
    static uint32_t g_nextTextureId = 1;

    extern std::mutex g_deviceMutex;
    void ResetGradientAtlas() noexcept;

    uint32_t CreateTexture(unsigned int w, unsigned int h, const void* rgbaData)
    {
        std::lock_guard<std::mutex> devLock(g_deviceMutex);
        std::lock_guard<std::mutex> texLock(g_textureMutex);
        if (!g_device || w == 0 || h == 0 || !rgbaData) {
            return 0;
        }

        const uint32_t attemptedTextureId = g_nextTextureId == 0 ? 1 : g_nextTextureId;
        D3D11_TEXTURE2D_DESC desc = {};
        desc.Width = w;
        desc.Height = h;
        desc.MipLevels = 1;
        desc.ArraySize = 1;
        desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.Usage = D3D11_USAGE_DEFAULT;
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        desc.CPUAccessFlags = 0;

        ComPtr<ID3D11Texture2D> texture;
        D3D11_SUBRESOURCE_DATA initData = {};
        initData.pSysMem = rgbaData;
        initData.SysMemPitch = w * 4;

        HRESULT hr = E_FAIL;
        if constexpr (kUseUpdateSubresourceForTextureUpload) {
            hr = g_device->CreateTexture2D(&desc, nullptr, &texture);
        } else {
            hr = g_device->CreateTexture2D(&desc, &initData, &texture);
        }
        if (FAILED(hr) || !texture) {
            ::NeoWPF::Diagnostics::Log(
                NeoWPF::Diagnostics::Category::TextRendering,
                NeoWPF::Diagnostics::Level::Debug,
                "[D3D11] CreateTexture2D textureId=%u size=%ux%u HRESULT=0x%08X result=failed",
                attemptedTextureId, w, h, static_cast<unsigned int>(hr));
            return 0;
        }
        ::NeoWPF::Diagnostics::Log(
            NeoWPF::Diagnostics::Category::TextRendering,
            NeoWPF::Diagnostics::Level::Debug,
            "[D3D11] CreateTexture2D textureId=%u size=%ux%u HRESULT=0x%08X result=success",
            attemptedTextureId, w, h, static_cast<unsigned int>(hr));

        if constexpr (kUseUpdateSubresourceForTextureUpload) {
            g_context->UpdateSubresource(
                texture.Get(), 0, nullptr, rgbaData, w * 4, 0);
        }

        D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
        srvDesc.Format = desc.Format;
        srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
        srvDesc.Texture2D.MipLevels = 1;

        ComPtr<ID3D11ShaderResourceView> srv;
        hr = g_device->CreateShaderResourceView(texture.Get(), &srvDesc, &srv);
        if (FAILED(hr) || !srv) {
            ::NeoWPF::Diagnostics::Log(
                NeoWPF::Diagnostics::Category::TextRendering,
                NeoWPF::Diagnostics::Level::Debug,
                "[D3D11] CreateShaderResourceView textureId=%u HRESULT=0x%08X result=failed",
                attemptedTextureId, static_cast<unsigned int>(hr));
            return 0;
        }
        ::NeoWPF::Diagnostics::Log(
            NeoWPF::Diagnostics::Category::TextRendering,
            NeoWPF::Diagnostics::Level::Debug,
            "[D3D11] CreateShaderResourceView textureId=%u HRESULT=0x%08X result=success",
            attemptedTextureId, static_cast<unsigned int>(hr));

        uint32_t id = g_nextTextureId++;
        if (id == 0) {
            id = g_nextTextureId++;
        }

        g_textures[id] = std::move(texture);
        g_textureViews[id] = std::move(srv);
        return id;
    }

    void DestroyTexture(uint32_t id)
    {
        std::lock_guard<std::mutex> lock(g_textureMutex);
        g_textureViews.erase(id);
        g_textures.erase(id);
    }

    void ClearTextures()
    {
        std::lock_guard<std::mutex> lock(g_textureMutex);
        g_textureViews.clear();
        g_textures.clear();
        g_nextTextureId = 1;
        ResetGradientAtlas();
    }

    ComPtr<ID3D11ShaderResourceView> GetTextureShaderResourceView(uint32_t id)
    {
        std::lock_guard<std::mutex> lock(g_textureMutex);
        auto it = g_textureViews.find(id);
        return it == g_textureViews.end() ? nullptr : it->second;
    }

}
}
