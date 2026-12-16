/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include "BenchmarkSupport.h"

#include <NeoWPF/Rendering/Renderer.h>
#include <NeoWPF/UI/Layout/Panel/StackPanel.h>

#include <benchmark/benchmark.h>

namespace {

void BM_RenderCommandsBuild(benchmark::State& state)
{
    auto stack = NeoWPF::Benchmarks::CreateStackWorkload();
    NeoWPF::Rendering::CommandList commandList;
    for (auto _ : state) {
        static_cast<void>(_);
        commandList.Clear();
        stack->BuildRenderCommands(commandList);
        benchmark::DoNotOptimize(commandList.commands.data());
        benchmark::ClobberMemory();
    }
    const auto commandCount = commandList.commands.size();
    state.counters["CommandCount"] = static_cast<double>(commandCount);
    state.counters["CommandSizeBytes"] = sizeof(NeoWPF::Rendering::CommandList::Command);
    state.counters["CommandStorageBytes"] = static_cast<double>(
        commandCount * sizeof(NeoWPF::Rendering::CommandList::Command));
    state.SetItemsProcessed(state.iterations() * NeoWPF::Benchmarks::kStackChildCount);
}
BENCHMARK(BM_RenderCommandsBuild);

}