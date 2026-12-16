/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

/*
Do not include this in your project!
This is a NeoWPF internal header file.
Include the master umbrella instead via #include <NeoWPF/NeoWPF.h>
*/

#pragma once

#include <NeoWPF/Contracts/IWindowChrome.h>

#include <memory>
#include <string>

namespace NeoWPF::UI {
class Visual;
}

namespace NeoWPF::Platform::Linux {

std::shared_ptr<NeoWPF::UI::Visual> CreateDefaultClientTitleBar(void* nativeHandle,
                                                                const std::wstring& title = L"NeoWPF");
void EnsureClientTitleBar(void* nativeHandle, NeoWPF::Contracts::ChromeMode mode);

}
