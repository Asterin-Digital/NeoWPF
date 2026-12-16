/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#pragma once

#include <NeoWPF/NeoWPF.h>

namespace Gallery {

Ref<NeoWPF::UI::UIElement> CreateButtonPanel();

Ref<NeoWPF::UI::UIElement> CreateTextBoxPanel();

Ref<NeoWPF::UI::UIElement> CreateCheckboxPanel();

Ref<NeoWPF::UI::UIElement> CreateToggleSwitchPanel();

Ref<NeoWPF::UI::UIElement> CreateSelectionPanel();

Ref<NeoWPF::UI::UIElement> CreateRangePanel();

}
