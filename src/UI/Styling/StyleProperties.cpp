/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Styling/Style.h>
#include <NeoWPF/UI/Styling/Triggers/Setter.h>
#include <NeoWPF/UI/Markup/Xaml/Runtime/XamlTypeRegistry.h>
#include <NeoWPF/UI/Properties/Converters/CommonConverters.h>
#include <NeoWPF/UI/Properties/DependencyProperty.h>
#include <NeoWPF/UI/Layout/Responsive/ResponsiveRule.h>

namespace NeoWPF::UI::Styling {
namespace {

Properties::PropertyMetadata MakeTargetTypeMetadata()
{
    Properties::PropertyMetadata metadata;
    metadata.DefaultValue = std::type_index(typeid(void));
    metadata.Converter = Properties::GetTypeIndexConverter();
    return metadata;
}

Properties::PropertyMetadata MakeSettersMetadata()
{
    Properties::PropertyMetadata metadata;
    metadata.DefaultValue = std::vector<std::shared_ptr<Triggers::Setter>>{};
    return metadata;
}

Properties::PropertyMetadata MakeResponsiveRulesMetadata()
{
    Properties::PropertyMetadata metadata;
    metadata.DefaultValue =
        std::vector<std::shared_ptr<ResponsiveRule>>{};
    return metadata;
}

}

const Properties::DependencyProperty& Style::TargetTypeProperty()
{
    static const auto& property = Properties::DependencyProperty::Register<Style, std::type_index>(
        "TargetType", MakeTargetTypeMetadata());
    return property;
}

const Properties::DependencyProperty& Style::SettersProperty()
{
    static const auto& property = Properties::DependencyProperty::Register<Style, std::vector<std::shared_ptr<Setter>>>(
        "Setters", MakeSettersMetadata());
    return property;
}

const Properties::DependencyProperty& Style::ResponsiveRulesProperty()
{
    static const auto& property =
        Properties::DependencyProperty::Register<
            Style,
            std::vector<std::shared_ptr<ResponsiveRule>>>(
                "ResponsiveRules", MakeResponsiveRulesMetadata());
    return property;
}

}