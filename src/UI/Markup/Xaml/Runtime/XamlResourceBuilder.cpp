/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Markup/Xaml/Runtime/XamlResourceBuilder.h>

#include <NeoWPF/Diagnostics/DeveloperWarnings.h>
#include <NeoWPF/Diagnostics/Logger.h>
#include <NeoWPF/Platform/PlatformUtils.h>
#include <NeoWPF/UI/Styling/Style.h>

#include <array>
#include <string>
#include <unordered_set>
#include <typeindex>
#include <utility>

namespace NeoWPF::UI::Markup::Xaml {
namespace {
}

bool IsXamlResourcesProperty(std::string_view propertyName)
{
    return propertyName == "Resources";
}

XamlResourceResolver CreateXamlResourceResolver(
    NeoWPF::UI::Properties::DependencyObject& target,
    const XamlBuildContext& context)
{
    const auto* current = dynamic_cast<const IXamlResourceHost*>(&target);
    if (!current) {
        return {};
    }

    return [current, &context](std::string_view key, std::any& value) {
        if (current->TryFindXamlResource(std::string(key), value)) {
            return true;
        }

        for (auto it = context.scopes.rbegin(); it != context.scopes.rend(); ++it) {
            if (*it && (*it)->TryFindResource(std::string(key), value)) {
                return true;
            }
        }
        return false;
    };
}

bool BuildXamlResourceDictionary(
    const XamlNode& propertyNode,
    NeoWPF::UI::Properties::DependencyObject& owner,
    XamlNamescope* namescope,
    XamlBuildContext& context,
    const XamlObjectBuilder& buildObject)
{
    auto* ownerResourceHost = dynamic_cast<IXamlResourceHost*>(&owner);
    if (!ownerResourceHost || !buildObject) {
        return false;
    }

    const XamlNode* dictionary = &propertyNode;
    if (propertyNode.Children.size() == 1 && propertyNode.Children.front().Name == "ResourceDictionary") {
        dictionary = &propertyNode.Children.front();
    }

    std::unordered_set<std::string> localKeys;
    std::unordered_set<std::type_index> localImplicitTypes;
    for (const auto& entry : dictionary->Children) {
        if (entry.Name.empty()) {
            continue;
        }
        if (entry.XamlKey.empty()) {
            auto value = buildObject(entry, namescope, context);
            const auto style = std::dynamic_pointer_cast<NeoWPF::UI::Styling::Style>(value);
            if (style && style->GetTargetType() != std::type_index(typeid(void))) {
                if (!localImplicitTypes.insert(style->GetTargetType()).second) {
                    NeoWPF::Diagnostics::QueueDeveloperWarning(
                        NeoWPF::Diagnostics::DeveloperWarnings::kXamlResourceKeyCode,
                        L"Duplicate implicit style target type",
                        NeoWPF::Diagnostics::DeveloperWarningSeverity::Error);
                    continue;
                }
                ownerResourceHost->SetImplicitXamlStyle(style->GetTargetType(), style);
                continue;
            }
            NeoWPF::Diagnostics::QueueDeveloperWarning(
                NeoWPF::Diagnostics::DeveloperWarnings::kXamlResourceKeyCode,
                L"Resource dictionary entry is missing x:Key",
                NeoWPF::Diagnostics::DeveloperWarningSeverity::Error);
            continue;
        }

        if (!localKeys.insert(entry.XamlKey).second) {
            auto wideKey = NeoWPF::Platform::Utf8ToWide(entry.XamlKey);
            if (wideKey.Fail()) {
                NeoWPF::Diagnostics::LogWarn(
                    "Duplicate XAML resource key conversion failed: %s",
                    wideKey.Error().c_str());
            } else {
                NeoWPF::Diagnostics::QueueDeveloperWarning(
                    NeoWPF::Diagnostics::DeveloperWarnings::kXamlResourceKeyCode,
                    L"Duplicate resource key: " + std::move(wideKey).Value(),
                    NeoWPF::Diagnostics::DeveloperWarningSeverity::Error);
            }
            continue;
        }

        auto value = buildObject(entry, namescope, context);
        if (value) {
            ownerResourceHost->SetXamlResource(entry.XamlKey, value);
        }
    }
    return true;
}

}
