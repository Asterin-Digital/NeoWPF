/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <Gallery/MainWindow.h>
#include <Gallery/Components.h>
#include <NeoWPF/NeoWPF.h>

namespace Gallery {

Ref<NeoWPF::UI::Window> CreateMainWindow()
{
    auto window = New<NeoWPF::UI::Window>();
    window->SetTitle(L"NeoWPF Control Gallery");
    window->SetBackgroundBrush(NeoWPF::Core::ApplicationThemes::GetPaletteBrush(
        NeoWPF::Core::ApplicationThemes::PaletteBrush::Background));
    window->SetContent(CreateControlGalleryTabs());
    return window;
}

}
