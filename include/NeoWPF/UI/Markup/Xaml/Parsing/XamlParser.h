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

#include <string>
#include <vector>

namespace NeoWPF::UI::Markup::Xaml {

/*
    @summary
    Internal runtime XAML parser used for debugging and internal tooling.

    @details
    Runtime XAML is intended for development diagnostics and is not a public API contract.
*/

#if defined(NEOWPF_ENABLE_RUNTIME_XAML)
#if !defined(NEOWPF_INTERNAL_BUILD)
#if defined(_MSC_VER)
#pragma message("Warning: Runtime XAML usage is meant for debugging purposes and is not intended to be used by users. Please switch to the actual API when using NeoWPF XAML.")
#elif defined(__GNUC__) || defined(__clang__)
#warning "Runtime XAML usage is meant for debugging purposes and is not intended to be used by users. Please switch to the actual API when using NeoWPF XAML."
#endif
#endif
std::vector<XamlNode> ParseXaml(const std::string& source);
#endif

}
