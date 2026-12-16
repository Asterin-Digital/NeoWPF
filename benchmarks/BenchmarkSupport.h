/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#pragma once

#include <cstddef>
#include <memory>
#include <string>

namespace NeoWPF::UI {
class StackPanel;
}

namespace NeoWPF::Benchmarks {

inline constexpr std::size_t kStackChildCount = 256;
inline constexpr double kLayoutWidth = 1024.0;
inline constexpr double kLayoutHeight = 4096.0;
inline constexpr double kTextWidth = 560.0;
inline constexpr double kTextHeight = 240.0;
inline constexpr auto kBenchmarkFontFamily = L"NeoWPF Benchmark Font";

/*
    @summary
    Registers the embedded font used by text benchmarks.

    @internal
*/
bool RegisterBenchmarkFont();

/*
    @summary
    Creates the shared panel fixture used by layout, rendering, and input benchmarks.

    @internal
*/
std::shared_ptr<NeoWPF::UI::StackPanel> CreateStackWorkload();

/*
    @summary
    Creates repeated representative text for text benchmarks.

    @internal
*/
std::wstring CreateTextWorkload(std::size_t repetitionCount);

}