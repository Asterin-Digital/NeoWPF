/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Animation/Core/Clock.h>

namespace NeoWPF::UI::Animation {

Clock::Clock() {
    Reset();
}

void Clock::Reset() noexcept {
    m_lastTick = std::chrono::steady_clock::now();
}

float Clock::Tick() noexcept {
    const auto now = std::chrono::steady_clock::now();
    const float elapsed = std::chrono::duration<float>(now - m_lastTick).count();
    m_lastTick = now;
    return elapsed;
}

}
