/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include "BenchmarkSupport.h"

#include <NeoWPF/UI/Layout/Panel/StackPanel.h>

#include <benchmark/benchmark.h>

namespace {

void BM_StackPanelMeasureArrange(benchmark::State& state)
{
    auto stack = NeoWPF::Benchmarks::CreateStackWorkload();
    for (auto _ : state) {
        static_cast<void>(_);
        stack->Measure(NeoWPF::Benchmarks::kLayoutWidth,
                       NeoWPF::Benchmarks::kLayoutHeight);
        stack->Arrange(NeoWPF::Benchmarks::kLayoutWidth,
                       NeoWPF::Benchmarks::kLayoutHeight);
        benchmark::DoNotOptimize(stack->GetDesiredHeight());
    }
    state.SetItemsProcessed(state.iterations() * NeoWPF::Benchmarks::kStackChildCount);
}
BENCHMARK(BM_StackPanelMeasureArrange);

}