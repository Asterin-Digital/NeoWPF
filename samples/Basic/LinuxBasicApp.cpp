/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/NeoWPF.h>

int main()
{
    NeoWPF::Core::Application::Initialize();
    auto window = NeoWPF::Core::Application::Current().CreateWindow(L"NeoWPF Linux Vulkan", 800, 480);
    if (!window.Handle()) {
        return -1;
    }

    const int result = NeoWPF::Core::Application::Run();
    NeoWPF::Core::Application::Shutdown();
    return result;
}
