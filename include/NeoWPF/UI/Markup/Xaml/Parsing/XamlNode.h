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

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

namespace NeoWPF::UI::Markup::Xaml {

struct XamlNode {
    std::string Name;
    std::string XamlName;
    std::string XamlKey;
    std::unordered_map<std::string, std::string> Attributes;
    std::string XamlClass;
    std::vector<XamlNode> Children;
    std::string TextContent;
    std::size_t Line = 0;
    std::size_t Column = 0;

    bool IsTextNode() const noexcept
    {
        return Name.empty() && !TextContent.empty();
    }
};

}
