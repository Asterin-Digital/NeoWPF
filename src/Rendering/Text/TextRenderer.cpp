/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/Rendering/TextRenderer.h>

#include <NeoWPF/Rendering/Text/FontDatabase.h>
#include <NeoWPF/Rendering/Text/TextRasterizer.h>
#include <NeoWPF/Rendering/Text/TextShaper.h>
#include <NeoWPF/Platform/PlatformUtils.h>
#include <NeoWPF/Core/Application/Application.h>
#include <NeoWPF/Platform/PlatformRegistry.h>
#include <NeoWPF/Diagnostics/Logger.h>

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <mutex>
#include <unordered_map>
#include <unordered_set>
#include <utility>

namespace NeoWPF::Rendering::Text {
namespace {

struct MetricsCacheKey {
    std::wstring text;
    std::wstring family;
    int fontSize = 0;
    int weight = 0;
    NeoWPF::UI::FontStyle style = NeoWPF::UI::FontStyle::Normal;
    std::uint64_t fontGeneration = 0;

    bool operator==(const MetricsCacheKey& other) const noexcept
    {
        return fontSize == other.fontSize && weight == other.weight && style == other.style &&
            fontGeneration == other.fontGeneration &&
            text == other.text && family == other.family;
    }
};

struct MetricsCacheKeyHash {
    std::size_t operator()(const MetricsCacheKey& key) const noexcept
    {
        const auto combine = [](std::size_t seed, std::size_t value) {
            return seed ^ (value + static_cast<std::size_t>(0x9e3779b9) + (seed << 6) + (seed >> 2));
        };

        auto hash = std::hash<std::wstring>{}(key.text);
        hash = combine(hash, std::hash<std::wstring>{}(key.family));
        hash = combine(hash, std::hash<int>{}(key.fontSize));
        hash = combine(hash, std::hash<int>{}(key.weight));
        hash = combine(hash, std::hash<int>{}(static_cast<int>(key.style)));
        return combine(hash, std::hash<std::uint64_t>{}(key.fontGeneration));
    }
};

std::unordered_map<MetricsCacheKey, TextMetrics, MetricsCacheKeyHash>& MetricsCache()
{
    static std::unordered_map<MetricsCacheKey, TextMetrics, MetricsCacheKeyHash> cache;
    return cache;
}

std::mutex& MetricsCacheMutex()
{
    static std::mutex mutex;
    return mutex;
}

using NeoWPF::Platform::Utf8ToWide;
using NeoWPF::Platform::WideToUtf8;

NeoWPF::Result<FontRequest> MakeRequest(
    const std::wstring& family,
    int weight,
    NeoWPF::UI::FontStyle style)
{
    std::wstring effectiveFamily = family;
    if (effectiveFamily.empty()) {
        std::any applicationFamily;
        if (NeoWPF::Core::Application::TryFindResource("FontFamily", applicationFamily)) {
            try {
                effectiveFamily = std::any_cast<std::wstring>(applicationFamily);
            } catch (const std::bad_any_cast&) {
                effectiveFamily.clear();
            }
        }
    }
    if (effectiveFamily.empty()) {
        effectiveFamily = L"Sans";
    }

    static std::mutex platformResolutionMutex;
    static std::unordered_set<std::wstring> platformResolutionAttempts;
    if (!effectiveFamily.empty()) {
        std::lock_guard<std::mutex> lock(platformResolutionMutex);
        if (platformResolutionAttempts.insert(effectiveFamily).second) {
            if (auto* platform = NeoWPF::Platform::CurrentPlatform()) {
                platform->ResolveFontFamily(effectiveFamily);
            }
        }
    }

    auto familyUtf8 = WideToUtf8(effectiveFamily);
    if (familyUtf8.Fail()) {
        return NeoWPF::Fail<std::string>{familyUtf8.Error()};
    }

    FontRequest request{
        std::move(familyUtf8).Value(), weight > 0 ? weight : 400, style};
    auto record = GetFontDatabase().Resolve(request);
    if (record) {
        request.familyUtf8 = record->familyUtf8;
    }

    static std::once_flag resolutionLogOnce;
    std::call_once(resolutionLogOnce, [&] {
        NeoWPF::Diagnostics::Log(
            NeoWPF::Diagnostics::Category::TextRendering,
            NeoWPF::Diagnostics::Level::Info,
            "[TextRenderer] FontFamily requested='%ls' effective='%ls' resolved='%s' records=%zu",
            family.c_str(), effectiveFamily.c_str(),
            record ? record->familyUtf8.c_str() : "<none>",
            GetFontDatabase().Records().size());
    });
    return NeoWPF::Success<FontRequest>{std::move(request)};
}

TextBitmap Rasterize(const std::wstring& text, int fontSize, const std::wstring& family,
                    int weight, NeoWPF::UI::FontStyle style)
{
    auto& fonts = GetFontDatabase();
    auto request = MakeRequest(family, weight, style);
    if (request.Fail()) {
        NeoWPF::Diagnostics::LogWarn(
            "Font family conversion failed: %s", request.Error().c_str());
        return {};
    }
    auto textUtf8 = WideToUtf8(text);
    if (textUtf8.Fail()) {
        NeoWPF::Diagnostics::LogWarn(
            "Text conversion failed before rasterization: %s", textUtf8.Error().c_str());
        return {};
    }
    const auto glyphs = CreateHarfBuzzTextShaper(fonts)->Shape(
        std::move(textUtf8).Value(), request.Value(), fontSize);
    auto bitmap = CreateFreeTypeTextRasterizer(fonts)->Rasterize(
        glyphs, request.Value(), fontSize);
    return bitmap;
}

TextMetrics Measure(const std::wstring& text, int fontSize, const std::wstring& family,
                    int maxWidth, int maxHeight, int weight, NeoWPF::UI::FontStyle style)
{
    const int effectiveFontSize = fontSize > 0 ? fontSize : 16;
    const int effectiveWeight = weight > 0 ? weight : 400;
    const MetricsCacheKey key{
        text, family, effectiveFontSize, effectiveWeight, style, GetFontDatabase().Generation()};

    TextMetrics metrics;
    {
        std::lock_guard<std::mutex> lock(MetricsCacheMutex());
        const auto cached = MetricsCache().find(key);
        if (cached != MetricsCache().end()) {
            metrics = cached->second;
        }
    }

    if (metrics.width == 0 && metrics.height == 0 && !text.empty()) {
        const auto bitmap = Rasterize(text, effectiveFontSize, family, effectiveWeight, style);
        metrics.width = bitmap.width;
        metrics.height = bitmap.height;
        metrics.lineHeight = bitmap.height;
        metrics.baseline = bitmap.inkTop < 0 ? -bitmap.inkTop : bitmap.inkTop;

        std::lock_guard<std::mutex> lock(MetricsCacheMutex());
        MetricsCache().emplace(key, metrics);
    }

    if (maxWidth > 0) {
        metrics.width = (std::min)(metrics.width, maxWidth);
    }
    if (maxHeight > 0) {
        metrics.height = (std::min)(metrics.height, maxHeight);
    }
    return metrics;
}

std::vector<std::wstring>& RegisteredFiles()
{
    static std::vector<std::wstring> files;
    return files;
}

std::mutex& RegisteredFilesMutex()
{
    static std::mutex mutex;
    return mutex;
}

}

std::wstring ResolveFontFamily(const std::wstring& requestedFontFamily)
{
    auto familyUtf8 = WideToUtf8(requestedFontFamily);
    if (familyUtf8.Fail()) {
        NeoWPF::Diagnostics::LogWarn(
            "Requested font family conversion failed: %s", familyUtf8.Error().c_str());
        return {};
    }
    const auto resolved = GetFontDatabase().Resolve({
        std::move(familyUtf8).Value(), 400, NeoWPF::UI::FontStyle::Normal});
    if (!resolved) {
        return {};
    }
    auto resolvedFamily = Utf8ToWide(resolved->familyUtf8);
    if (resolvedFamily.Fail()) {
        NeoWPF::Diagnostics::LogWarn(
            "Resolved font family conversion failed: %s", resolvedFamily.Error().c_str());
        return {};
    }
    return std::move(resolvedFamily).Value();
}

bool RegisterFontFile(const std::wstring& filePath)
{
    const bool registered = GetFontDatabase().RegisterFile(std::filesystem::path(filePath));
    NeoWPF::Diagnostics::Log(NeoWPF::Diagnostics::Category::TextRendering,
        NeoWPF::Diagnostics::Level::Info,
        "[TextRenderer] RegisterFontFile path='%ls' result=%d records=%zu",
        filePath.c_str(), registered ? 1 : 0, GetFontDatabase().Records().size());
    if (!registered) {
        return false;
    }
    std::lock_guard<std::mutex> lock(RegisteredFilesMutex());
    RegisteredFiles().push_back(filePath);
    return true;
}

bool RegisterFontMemory(const unsigned char* data, size_t size, const std::wstring& familyName)
{
    if (!data || size == 0) {
        return false;
    }
    auto bytes = std::make_shared<std::vector<std::byte>>(size);
    std::transform(data, data + size, bytes->begin(), [](unsigned char value) {
        return static_cast<std::byte>(value);
    });
    auto familyUtf8 = WideToUtf8(familyName);
    if (familyUtf8.Fail()) {
        NeoWPF::Diagnostics::LogWarn(
            "Font family conversion failed before memory registration: %s",
            familyUtf8.Error().c_str());
        return false;
    }
    const bool registered = GetFontDatabase().RegisterMemory(
        std::move(bytes), std::move(familyUtf8).Value());
    NeoWPF::Diagnostics::Log(NeoWPF::Diagnostics::Category::TextRendering,
        NeoWPF::Diagnostics::Level::Info,
        "[TextRenderer] RegisterFontMemory family='%ls' bytes=%zu result=%d records=%zu",
        familyName.c_str(), size, registered ? 1 : 0, GetFontDatabase().Records().size());
    return registered;
}

std::vector<std::wstring> GetRegisteredFontFiles()
{
    std::lock_guard<std::mutex> lock(RegisteredFilesMutex());
    return RegisteredFiles();
}

TextMetrics MeasureText(const std::wstring& text, int fontSize, int maxWidth, int maxHeight)
{
    return MeasureText(text, fontSize, {}, maxWidth, maxHeight, 400, NeoWPF::UI::FontStyle::Normal);
}

TextMetrics MeasureText(const std::wstring& text, int fontSize, const std::wstring& fontFamily,
                        int maxWidth, int maxHeight)
{
    return MeasureText(text, fontSize, fontFamily, maxWidth, maxHeight, 400, NeoWPF::UI::FontStyle::Normal);
}

TextMetrics MeasureText(const std::wstring& text, int fontSize, const std::wstring& fontFamily,
                        int maxWidth, int maxHeight, int fontWeight, NeoWPF::UI::FontStyle fontStyle)
{
    return Measure(text, fontSize, fontFamily, maxWidth, maxHeight, fontWeight, fontStyle);
}

std::vector<uint8_t> RenderTextBitmap(const std::wstring& text, int fontSize,
                                      int& outWidth, int& outHeight)
{
    return RenderTextBitmap(text, fontSize, 0, 0, {}, 400, NeoWPF::UI::FontStyle::Normal,
                            outWidth, outHeight);
}

std::vector<uint8_t> RenderTextBitmap(const std::wstring& text, int fontSize, int maxWidth,
                                      int maxHeight, int& outWidth, int& outHeight)
{
    return RenderTextBitmap(text, fontSize, maxWidth, maxHeight, {}, 400,
                            NeoWPF::UI::FontStyle::Normal, outWidth, outHeight);
}

std::vector<uint8_t> RenderTextBitmap(const std::wstring& text, int fontSize,
                                      const std::wstring& fontFamily, int& outWidth, int& outHeight)
{
    return RenderTextBitmap(text, fontSize, 0, 0, fontFamily, 400,
                            NeoWPF::UI::FontStyle::Normal, outWidth, outHeight);
}

std::vector<uint8_t> RenderTextBitmap(const std::wstring& text, int fontSize, int maxWidth,
                                      int maxHeight, const std::wstring& fontFamily,
                                      int& outWidth, int& outHeight)
{
    return RenderTextBitmap(text, fontSize, maxWidth, maxHeight, fontFamily, 400,
                            NeoWPF::UI::FontStyle::Normal, outWidth, outHeight);
}

std::vector<uint8_t> RenderTextBitmap(const std::wstring& text, int fontSize, int maxWidth,
                                      int maxHeight, const std::wstring& fontFamily,
                                      int& outWidth, int& outHeight, int& outInkTop,
                                      int& outInkHeight)
{
    return RenderTextBitmap(text, fontSize, maxWidth, maxHeight, fontFamily, 400,
                            NeoWPF::UI::FontStyle::Normal, outWidth, outHeight,
                            outInkTop, outInkHeight);
}

std::vector<uint8_t> RenderTextBitmap(const std::wstring& text, int fontSize, int maxWidth,
                                      int maxHeight, const std::wstring& fontFamily, int fontWeight,
                                      NeoWPF::UI::FontStyle fontStyle, int& outWidth,
                                      int& outHeight)
{
    int inkTop = 0;
    int inkHeight = 0;
    return RenderTextBitmap(text, fontSize, maxWidth, maxHeight, fontFamily, fontWeight,
                            fontStyle, outWidth, outHeight, inkTop, inkHeight);
}

std::vector<uint8_t> RenderTextBitmap(const std::wstring& text, int fontSize, int maxWidth,
                                      int maxHeight, const std::wstring& fontFamily, int fontWeight,
                                      NeoWPF::UI::FontStyle fontStyle, int& outWidth,
                                      int& outHeight, int& outInkTop, int& outInkHeight)
{
    const auto bitmap = Rasterize(text, fontSize, fontFamily, fontWeight, fontStyle);
    outWidth = maxWidth > 0 ? (std::min)(bitmap.width, maxWidth) : bitmap.width;
    outHeight = maxHeight > 0 ? (std::min)(bitmap.height, maxHeight) : bitmap.height;
    outInkTop = bitmap.inkTop;
    outInkHeight = bitmap.inkHeight;
    if (outWidth == bitmap.width && outHeight == bitmap.height) {
        return bitmap.rgba;
    }
    std::vector<std::uint8_t> clipped(static_cast<std::size_t>(outWidth) * outHeight * 4);
    for (int row = 0; row < outHeight; ++row) {
        std::copy_n(bitmap.rgba.data() + static_cast<std::size_t>(row) * bitmap.stride,
                    static_cast<std::size_t>(outWidth) * 4,
                    clipped.data() + static_cast<std::size_t>(row) * outWidth * 4);
    }
    return clipped;
}

}
