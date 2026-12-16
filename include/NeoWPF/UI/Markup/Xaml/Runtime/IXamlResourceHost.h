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

#include <any>
#include <memory>
#include <string>
#include <typeindex>

namespace NeoWPF::UI::Styling {
class Style;
}

namespace NeoWPF::UI::Markup::Xaml {

class IXamlResourceHost {
public:
    virtual ~IXamlResourceHost() = default;

    /*
        @summary
        Stores a keyed resource produced by the XAML loader.

        @param key
        The resource key.

        @param value
        The resource value.

        @returns
        True when the resource was stored.

        @internal
    */
    virtual bool SetXamlResource(const std::string& key, const std::any& value) = 0;

    /*
        @summary
        Looks up a keyed resource produced by the XAML loader.

        @param key
        The resource key.

        @param outValue
        Receives the resource value when found.

        @returns
        True when the resource exists.

        @internal
    */
    virtual bool TryFindXamlResource(const std::string& key, std::any& outValue) const = 0;

    /*
        @summary
        Stores an implicit style keyed by its target type.

        @param targetType
        The type the style targets.

        @param value
        The style value.

        @returns
        True when the style was stored.

        @internal
    */
    virtual bool SetImplicitXamlStyle(
        const std::type_index& targetType,
        const std::shared_ptr<NeoWPF::UI::Styling::Style>& style) = 0;

    /*
        @summary
        Looks up an implicit style keyed by its target type.

        @param targetType
        The type the style targets.

        @param outValue
        Receives the style value when found.

        @returns
        True when a matching style exists.

        @internal
    */
    virtual bool TryFindImplicitStyle(
        const std::type_index& targetType,
        std::shared_ptr<NeoWPF::UI::Styling::Style>& outStyle) const = 0;
};

}