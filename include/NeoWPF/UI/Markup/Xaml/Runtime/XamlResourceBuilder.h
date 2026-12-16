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

#include <NeoWPF/UI/Markup/Xaml/Parsing/XamlMarkupExtension.h>
#include <NeoWPF/UI/Markup/Xaml/Parsing/XamlNode.h>
#include <NeoWPF/UI/Markup/Xaml/Runtime/XamlNamescope.h>
#include <NeoWPF/UI/Core/Element/UIElement.h>
#include <NeoWPF/UI/Properties/DependencyObject.h>

#include <functional>
#include <memory>
#include <string_view>
#include <vector>

namespace NeoWPF::UI::Markup::Xaml {

struct XamlBuildContext {
    std::vector<NeoWPF::UI::UIElement*> scopes;
};

using XamlObjectBuilder = std::function<std::shared_ptr<NeoWPF::UI::Properties::DependencyObject>(
    const XamlNode&,
    XamlNamescope*,
    XamlBuildContext&)>;

bool IsXamlResourcesProperty(std::string_view propertyName);

XamlResourceResolver CreateXamlResourceResolver(
    NeoWPF::UI::Properties::DependencyObject& target,
    const XamlBuildContext& context);

bool BuildXamlResourceDictionary(
    const XamlNode& propertyNode,
    NeoWPF::UI::Properties::DependencyObject& owner,
    XamlNamescope* namescope,
    XamlBuildContext& context,
    const XamlObjectBuilder& buildObject);

}
