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

#include <functional>
#include <memory>

namespace NeoWPF::UI
{
    class UIElement;
}

namespace NeoWPF::Input::Core
{
    class RoutedEventArgs;

    template<typename TArgs>
    using EventHandler = std::function<void(::NeoWPF::UI::UIElement*, TArgs*)>;

    using PointerEventHandler = EventHandler<class PointerEventArgs>;
    using KeyboardEventHandler = EventHandler<class KeyboardEventArgs>;
    using RoutedEventHandler = EventHandler<class RoutedEventArgs>;
}
