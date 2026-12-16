/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Animation/Definitions/DoubleAnimation.h>

namespace NeoWPF::UI::Animation {

std::any DoubleAnimation::GetCurrentValue(double progress) const {
    const double easedProgress = ApplyEasing(progress);
    return static_cast<double>(m_from + (m_to - m_from) * easedProgress);
}

}
