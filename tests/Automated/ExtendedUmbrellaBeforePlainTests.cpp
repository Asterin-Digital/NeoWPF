/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/NeoWPF.h>
#include <NeoWPF/NeoWPFx.h>

#include <type_traits>

static_assert(std::is_same_v<Window, NeoWPF::UI::Window>);
