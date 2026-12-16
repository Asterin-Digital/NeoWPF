/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/Diagnostics/FailureHooks.h>
#include <NeoWPF/Diagnostics/Logger.h>
#include <NeoWPF/Diagnostics/PerformanceMetrics.h>
#include <NeoWPF/Rendering/Renderer.h>
#include <NeoWPF/Rendering/ShaderSources.h>
#include <d3d11.h>
#include <dxgi.h>
#include <dxgi1_2.h>
#include <dcomp.h>
#include <wrl.h>
#include <stdexcept>
#include <d3dcompiler.h>
#include <string>
#include <cstdint>
#include <windows.h>
#include <mutex>

using Microsoft::WRL::ComPtr;
using namespace NeoWPF::Rendering;

namespace NeoWPF::Rendering::D3D11 {
    ComPtr<ID3D11Device> g_device;
    ComPtr<ID3D11DeviceContext> g_context;
    ComPtr<ID3D11VertexShader> g_vs;
    ComPtr<ID3D11PixelShader> g_ps;
    ComPtr<ID3D11InputLayout> g_inputLayout;
    ComPtr<ID3D11VertexShader> g_vsText;
    ComPtr<ID3D11PixelShader> g_psText;
    ComPtr<ID3D11InputLayout> g_inputLayoutText;
    ComPtr<ID3D11VertexShader> g_vsGradient;
    ComPtr<ID3D11PixelShader> g_psGradient;
    ComPtr<ID3D11InputLayout> g_inputLayoutGradient;
    ComPtr<ID3D11SamplerState> g_samplerState;
    ComPtr<ID3D11Buffer> g_vertexBuffer;
    ComPtr<ID3D11Buffer> g_constantBuffer;
    ComPtr<ID3D11RasterizerState> g_rasterizerState;
    ComPtr<ID3D11DepthStencilState> g_depthStencilState;

    HMODULE g_d3dcompiler = nullptr;
    using PFN_D3DCOMPILE = HRESULT(WINAPI*)(LPCVOID, SIZE_T, LPCSTR, const D3D_SHADER_MACRO*, ID3DInclude*, LPCSTR, LPCSTR, UINT, UINT, ID3DBlob**, ID3DBlob**);
    PFN_D3DCOMPILE g_D3DCompile = nullptr;
    D3D_FEATURE_LEVEL g_featureLevel = D3D_FEATURE_LEVEL_11_0;
    std::mutex g_deviceMutex;

    HMODULE g_d3d11Dll = nullptr;
    using PFN_D3D11_CREATE_DEVICE = decltype(&D3D11CreateDevice);
    PFN_D3D11_CREATE_DEVICE g_D3D11CreateDevice = nullptr;

    const char* GetRectVertexShaderSource();
    const char* GetRectPixelShaderSource();
    const char* GetTextVertexShaderSource();
    const char* GetTextPixelShaderSource();
    const char* GetGradientVertexShaderSource();
    const char* GetGradientPixelShaderSource();
}

namespace NeoWPF::Rendering::D3D11 {

constexpr bool kUseExplicitSamplerSettings = false;
constexpr bool kUseShaderModel5ForTextAndGradients = false;

static void ThrowIfFailed(HRESULT hr, const char* message)
{
    if (FAILED(hr)) {
        ::NeoWPF::Diagnostics::Catastrophic("%s (0x%08X)", message, static_cast<unsigned int>(hr));
        throw std::runtime_error(message);
    }
}

static void LoadLibraryOrThrow(HMODULE& module, const wchar_t* libraryName, const char* errorMessage)
{
    if (module) return;
    module = LoadLibraryW(libraryName);
    if (!module) {
        ::NeoWPF::Diagnostics::Catastrophic("%s", errorMessage);
        throw std::runtime_error(errorMessage);
    }
}

static void LoadProcOrThrow(HMODULE module, void** proc, const char* procName, const char* errorMessage)
{
    if (*proc) return;
    *proc = reinterpret_cast<void*>(GetProcAddress(module, procName));
    if (!*proc) {
        ::NeoWPF::Diagnostics::Catastrophic("%s", errorMessage);
        throw std::runtime_error(errorMessage);
    }
}

static DXGI_SWAP_CHAIN_DESC CreateSwapChainDesc(HWND hwnd, unsigned int width, unsigned int height, DXGI_FORMAT format, DXGI_SWAP_EFFECT swapEffect)
{
    DXGI_SWAP_CHAIN_DESC sd = {};
    sd.BufferCount = 2;
    sd.BufferDesc.Width = width;
    sd.BufferDesc.Height = height;
    sd.BufferDesc.Format = format;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = hwnd;
    sd.SampleDesc.Count = 1;
    sd.Windowed = TRUE;
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.SwapEffect = swapEffect;
    return sd;
}

static bool IsTransparentWindow(HWND hwnd)
{
    return hwnd && ::GetPropW(hwnd, L"NeoWPF.Transparent") != nullptr;
}

static HRESULT CreateCompositionSwapChain(unsigned int width, unsigned int height, IDXGISwapChain** swapChain)
{
    if (!g_device || !swapChain) return E_INVALIDARG;

    ComPtr<IDXGIDevice> dxgiDevice;
    HRESULT hr = g_device.As(&dxgiDevice);
    if (FAILED(hr)) return hr;

    ComPtr<IDXGIAdapter> adapter;
    hr = dxgiDevice->GetAdapter(&adapter);
    if (FAILED(hr)) return hr;

    ComPtr<IDXGIFactory2> factory;
    hr = adapter->GetParent(IID_PPV_ARGS(&factory));
    if (FAILED(hr)) return hr;

    DXGI_SWAP_CHAIN_DESC1 desc = {};
    desc.Width = width ? width : 1;
    desc.Height = height ? height : 1;
    desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.BufferCount = 2;
    desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
    desc.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;

    ComPtr<IDXGISwapChain1> compositionSwapChain;
    hr = factory->CreateSwapChainForComposition(g_device.Get(), &desc, nullptr, &compositionSwapChain);
    if (FAILED(hr)) return hr;
    ComPtr<IDXGISwapChain> baseSwapChain;
    hr = compositionSwapChain.As(&baseSwapChain);
    if (FAILED(hr)) return hr;
    return baseSwapChain.CopyTo(swapChain);
}

void CreateDevice()
{
    NEO_WPF_STARTUP_ACTION("D3D11.CreateDevice");
    std::lock_guard<std::mutex> deviceLock(g_deviceMutex);
    ::NeoWPF::Diagnostics::Log(NeoWPF::Diagnostics::Category::Application, NeoWPF::Diagnostics::Level::Info,
        "[D3D11] CreateDevice: begin");
    if (!g_d3d11Dll) {
        if (::NeoWPF::Diagnostics::GetFailureHookPoint() == ::NeoWPF::Diagnostics::FailureHookPoint::LoadD3D11Dll) {
            ::NeoWPF::Diagnostics::Catastrophic("Injected failure: Failed to load d3d11.dll");
            throw std::runtime_error("Injected failure: Failed to load d3d11.dll");
        }
        {
            NEO_WPF_STARTUP_ACTION("D3D11.LoadLibrary");
            LoadLibraryOrThrow(g_d3d11Dll, L"d3d11.dll", "Failed to load d3d11.dll");
        }
        {
            NEO_WPF_STARTUP_ACTION("D3D11.ResolveProc");
            LoadProcOrThrow(g_d3d11Dll, reinterpret_cast<void**>(&g_D3D11CreateDevice), "D3D11CreateDevice", "Failed to locate D3D11CreateDevice");
        }
    }

    const UINT baseCreateFlags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
    HRESULT hr = E_FAIL;
    const auto hookPoint = ::NeoWPF::Diagnostics::GetFailureHookPoint();
    const bool injectedCreateDeviceFailure = hookPoint == ::NeoWPF::Diagnostics::FailureHookPoint::CreateD3D11Device;

    const auto createDevice = [&](UINT createFlags, D3D_DRIVER_TYPE driverType) {
        if (injectedCreateDeviceFailure) {
            ::NeoWPF::Diagnostics::LogWarn("Injected failure: CreateD3D11Device");
            return E_FAIL;
        }
        return g_D3D11CreateDevice(nullptr, driverType, nullptr, createFlags, nullptr, 0,
            D3D11_SDK_VERSION, &g_device, &g_featureLevel, &g_context);
    };

#if defined(_DEBUG)
    {
        NEO_WPF_STARTUP_ACTION("D3D11.CreateDevice.Hardware.debug");
        hr = createDevice(baseCreateFlags | D3D11_CREATE_DEVICE_DEBUG, D3D_DRIVER_TYPE_HARDWARE);
    }
    if (FAILED(hr)) {
        ::NeoWPF::Diagnostics::LogWarn("Hardware device creation failed (0x%08X). retrying without debug flags", static_cast<unsigned int>(hr));
        {
            NEO_WPF_STARTUP_ACTION("D3D11.CreateDevice.Hardware.retry");
            hr = createDevice(baseCreateFlags, D3D_DRIVER_TYPE_HARDWARE);
        }
    }
#else
    {
        NEO_WPF_STARTUP_ACTION("D3D11.CreateDevice.Hardware");
        hr = createDevice(baseCreateFlags, D3D_DRIVER_TYPE_HARDWARE);
    }
#endif

    if (FAILED(hr)) {
        ::NeoWPF::Diagnostics::LogWarn("Hardware D3D11 device creation failed (0x%08X); falling back to WARP.", static_cast<unsigned int>(hr));
        {
            NEO_WPF_STARTUP_ACTION("D3D11.CreateDevice.WARP");
            hr = createDevice(baseCreateFlags, D3D_DRIVER_TYPE_WARP);
        }
    }
    ThrowIfFailed(hr, "D3D11 device creation failed");
    ::NeoWPF::Diagnostics::Log(NeoWPF::Diagnostics::Category::Application, NeoWPF::Diagnostics::Level::Info,
        "[D3D11] CreateDevice: success (device ready)");
}

HRESULT CreateSwapChainForWindow(HWND hwnd, unsigned int width, unsigned int height, IDXGISwapChain** swapChain)
{
    if (::NeoWPF::Diagnostics::GetFailureHookPoint() == ::NeoWPF::Diagnostics::FailureHookPoint::CreateD3D11SwapChain) {
        ::NeoWPF::Diagnostics::Catastrophic("Injected failure: CreateD3D11SwapChain");
        return E_FAIL;
    }

    if (!g_device || !swapChain) return E_INVALIDARG;
    width = (width == 0) ? 1 : width;
    height = (height == 0) ? 1 : height;

    ComPtr<IDXGIDevice> dxgiDevice;
    HRESULT hr = g_device.As(&dxgiDevice);
    if (FAILED(hr)) return hr;

    ComPtr<IDXGIAdapter> adapter;
    hr = dxgiDevice->GetAdapter(&adapter);
    if (FAILED(hr)) return hr;

    ComPtr<IDXGIFactory> factory;
    hr = adapter->GetParent(IID_PPV_ARGS(&factory));
    if (FAILED(hr)) return hr;

    if (IsTransparentWindow(hwnd)) {
        return CreateCompositionSwapChain(width, height, swapChain);
    }

    DXGI_SWAP_CHAIN_DESC sd = CreateSwapChainDesc(hwnd, width, height, DXGI_FORMAT_R8G8B8A8_UNORM, DXGI_SWAP_EFFECT_FLIP_DISCARD);
    return factory->CreateSwapChain(g_device.Get(), &sd, swapChain);
}

void EnsureCompilerLoaded()
{
    if (g_d3dcompiler && g_D3DCompile) return;
    LoadLibraryOrThrow(g_d3dcompiler, L"d3dcompiler_47.dll", "d3dcompiler_47.dll not found; shader compilation cannot proceed");
    LoadProcOrThrow(g_d3dcompiler, reinterpret_cast<void**>(&g_D3DCompile), "D3DCompile", "D3DCompile entrypoint not found in d3dcompiler_47.dll");
}

void CompileShaders()
{
    if (g_vs && g_ps && g_inputLayout &&
        g_vsText && g_psText && g_inputLayoutText &&
        g_vsGradient && g_psGradient && g_inputLayoutGradient &&
        g_samplerState) return;
    const bool injectedCompileFailure = ::NeoWPF::Diagnostics::GetFailureHookPoint() == ::NeoWPF::Diagnostics::FailureHookPoint::CompileShaders;
    EnsureCompilerLoaded();

    std::string vsSrc = D3D11::GetRectVertexShaderSource();
    std::string psSrc = D3D11::GetRectPixelShaderSource();
    if (vsSrc.empty() || psSrc.empty()) {
        ::NeoWPF::Diagnostics::Catastrophic("Embedded shader source is missing");
        throw std::runtime_error("Embedded shader source is missing");
    }

    auto compileShader = [&](const std::string& source, const char* entryPoint, const char* profile, ComPtr<ID3DBlob>& outputBlob, const char* failureMessage) {
        ComPtr<ID3DBlob> errBlob;
        HRESULT hr = injectedCompileFailure ? E_FAIL : g_D3DCompile(source.c_str(), source.size(), nullptr, nullptr, nullptr, entryPoint, profile, 0, 0, &outputBlob, &errBlob);
        if (FAILED(hr) || !outputBlob) {
            if (errBlob) {
                ::NeoWPF::Diagnostics::Catastrophic("%s", static_cast<const char*>(errBlob->GetBufferPointer()));
            }
            throw std::runtime_error(failureMessage);
        }
    };

    ComPtr<ID3DBlob> vsBlob;
    ComPtr<ID3DBlob> psBlob;

    compileShader(vsSrc, "VSMain", "vs_4_0", vsBlob, "Vertex shader compilation failed");
    compileShader(psSrc, "PSMain", "ps_4_0", psBlob, "Pixel shader compilation failed");

    ThrowIfFailed(g_device->CreateVertexShader(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), nullptr, &g_vs), "Failed to create vertex shader");

    D3D11_INPUT_ELEMENT_DESC elems[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 8, D3D11_INPUT_PER_VERTEX_DATA, 0},
    };
    ThrowIfFailed(g_device->CreateInputLayout(elems, _countof(elems), vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), &g_inputLayout), "Failed to create input layout");
    ThrowIfFailed(g_device->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, &g_ps), "Failed to create pixel shader");

    {
        std::string textVsSrc = D3D11::GetTextVertexShaderSource();
        std::string textPsSrc = D3D11::GetTextPixelShaderSource();
        ComPtr<ID3DBlob> textVsBlob;
        ComPtr<ID3DBlob> textPsBlob;

        const char* vertexProfile = kUseShaderModel5ForTextAndGradients
            ? "vs_5_0"
            : "vs_4_0";
        const char* pixelProfile = kUseShaderModel5ForTextAndGradients
            ? "ps_5_0"
            : "ps_4_0";
        compileShader(textVsSrc, "VSMain", vertexProfile, textVsBlob, "Text vertex shader compilation failed");
        ThrowIfFailed(g_device->CreateVertexShader(textVsBlob->GetBufferPointer(), textVsBlob->GetBufferSize(), nullptr, &g_vsText), "Failed to create text vertex shader");

        D3D11_INPUT_ELEMENT_DESC textElems[] = {
            {"POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 8, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 16, D3D11_INPUT_PER_VERTEX_DATA, 0},
        };
        ThrowIfFailed(g_device->CreateInputLayout(textElems, _countof(textElems), textVsBlob->GetBufferPointer(), textVsBlob->GetBufferSize(), &g_inputLayoutText), "Failed to create text input layout");

        compileShader(textPsSrc, "PSMain", pixelProfile, textPsBlob, "Text pixel shader compilation failed");
        ThrowIfFailed(g_device->CreatePixelShader(textPsBlob->GetBufferPointer(), textPsBlob->GetBufferSize(), nullptr, &g_psText), "Failed to create text pixel shader");
    }

    {
        std::string gradientVsSrc = D3D11::GetGradientVertexShaderSource();
        std::string gradientPsSrc = D3D11::GetGradientPixelShaderSource();
        ComPtr<ID3DBlob> gradientVsBlob;
        ComPtr<ID3DBlob> gradientPsBlob;

        const char* vertexProfile = kUseShaderModel5ForTextAndGradients
            ? "vs_5_0"
            : "vs_4_0";
        const char* pixelProfile = kUseShaderModel5ForTextAndGradients
            ? "ps_5_0"
            : "ps_4_0";
        compileShader(gradientVsSrc, "VSMain", vertexProfile,
                      gradientVsBlob, "Gradient vertex shader compilation failed");
        ThrowIfFailed(g_device->CreateVertexShader(
            gradientVsBlob->GetBufferPointer(), gradientVsBlob->GetBufferSize(),
            nullptr, &g_vsGradient), "Failed to create gradient vertex shader");

        D3D11_INPUT_ELEMENT_DESC gradientElems[] = {
            {"POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 8, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"TEXCOORD", 1, DXGI_FORMAT_R32_FLOAT, 0, 16, D3D11_INPUT_PER_VERTEX_DATA, 0},
        };
        ThrowIfFailed(g_device->CreateInputLayout(
            gradientElems, _countof(gradientElems),
            gradientVsBlob->GetBufferPointer(), gradientVsBlob->GetBufferSize(),
            &g_inputLayoutGradient), "Failed to create gradient input layout");

        compileShader(gradientPsSrc, "PSMain", pixelProfile,
                      gradientPsBlob, "Gradient pixel shader compilation failed");
        ThrowIfFailed(g_device->CreatePixelShader(
            gradientPsBlob->GetBufferPointer(), gradientPsBlob->GetBufferSize(),
            nullptr, &g_psGradient), "Failed to create gradient pixel shader");
    }

    D3D11_SAMPLER_DESC sampDesc = {};
    sampDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sampDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
    sampDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
    sampDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sampDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
    sampDesc.MinLOD = 0;
    sampDesc.MaxLOD = D3D11_FLOAT32_MAX;
    if constexpr (kUseExplicitSamplerSettings) {
        sampDesc.MaxAnisotropy = 1;
        sampDesc.MipLODBias = 0.0f;
    }
    ThrowIfFailed(g_device->CreateSamplerState(&sampDesc, &g_samplerState), "Failed to create sampler state");
}

void EnsureBuffers()
{
    if (g_vertexBuffer && g_constantBuffer) return;

    D3D11_BUFFER_DESC bd = {};
    bd.Usage = D3D11_USAGE_DYNAMIC;
    bd.ByteWidth = 1 << 20; // 1 MiB for the shared UI vertex buffer
    bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    HRESULT hr = g_device->CreateBuffer(&bd, nullptr, &g_vertexBuffer);
    ThrowIfFailed(hr, "Failed to create vertex buffer");

    D3D11_BUFFER_DESC cbd = {};
    cbd.Usage = D3D11_USAGE_DYNAMIC;
    cbd.ByteWidth = 64;
    cbd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    cbd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    hr = g_device->CreateBuffer(&cbd, nullptr, &g_constantBuffer);
    ThrowIfFailed(hr, "Failed to create constant buffer");
}

void InitializeCommonResources()
{
    CompileShaders();
    EnsureBuffers();
}

}
