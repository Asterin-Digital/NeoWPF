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

#include <memory>

#include <NeoWPF/Feedback/Result.h>
#include <NeoWPF/Core/Application/Resources/ResourceKey.h>
#include <NeoWPF/UI/Properties/DependencyObject.h>
#include <NeoWPF/UI/Markup/Xaml/Runtime/XamlNamescope.h>

namespace NeoWPF::UI::Markup::Xaml {

/*
    @summary
    Loads a compiled XAML resource into a dependency object tree.

    @param key
    Key identifying the compiled XAML resource.

    @param namescope
    Optional namescope populated while loading.

    @returns
    The loaded root object, or the failure reason.
*/
NeoWPF::Result<std::shared_ptr<NeoWPF::UI::Properties::DependencyObject>> LoadCompiledXaml(
    const NeoWPF::ResourceKey& key,
    XamlNamescope* namescope = nullptr);

}
