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

#include <NeoWPF/UI/Markup/Xaml/Parsing/XamlNode.h>
#include <NeoWPF/UI/Markup/Xaml/Runtime/XamlNamescope.h>
#include <NeoWPF/UI/Properties/DependencyObject.h>

#include <memory>
#include <string>
#include <vector>

namespace NeoWPF::UI::Markup::Xaml {

#if defined(NEOWPF_ENABLE_RUNTIME_XAML)
std::shared_ptr<NeoWPF::UI::Properties::DependencyObject> BuildXamlTree(
	const std::vector<XamlNode>& roots,
	XamlNamescope* namescope = nullptr);
std::shared_ptr<NeoWPF::UI::Properties::DependencyObject> BuildXamlTree(
	const XamlNode& root,
	XamlNamescope* namescope = nullptr);
#endif

}
