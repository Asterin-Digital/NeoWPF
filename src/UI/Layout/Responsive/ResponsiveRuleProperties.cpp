/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Layout/Responsive/ResponsiveRule.h>
#include <NeoWPF/UI/Styling/Triggers/Setter.h>
#include <NeoWPF/UI/Properties/Converters/CommonConverters.h>
#include <NeoWPF/UI/Properties/Registration/DependencyPropertyRegistration.h>

#include <limits>

namespace NeoWPF::UI {
namespace {

Properties::PropertyMetadata MakeDoubleMetadata(double defaultValue)
{
    Properties::PropertyMetadata metadata;
    metadata.DefaultValue = std::any(defaultValue);
    metadata.Converter = Properties::GetDoubleConverter();
    return metadata;
}

Properties::PropertyMetadata MakeScopeMetadata()
{
    Properties::PropertyMetadata metadata;
    metadata.DefaultValue = std::any(ResponsiveScope::Container);
    metadata.Converter = Properties::GetResponsiveScopeConverter();
    return metadata;
}

Properties::PropertyMetadata MakePointerMetadata()
{
    Properties::PropertyMetadata metadata;
    metadata.DefaultValue = std::any(ResponsivePointer::Any);
    metadata.Converter = Properties::GetResponsivePointerConverter();
    return metadata;
}

Properties::PropertyMetadata MakeHoverMetadata()
{
    Properties::PropertyMetadata metadata;
    metadata.DefaultValue = std::any(ResponsiveHover::Any);
    metadata.Converter = Properties::GetResponsiveHoverConverter();
    return metadata;
}

Properties::PropertyMetadata MakeKeyboardMetadata()
{
    Properties::PropertyMetadata metadata;
    metadata.DefaultValue = std::any(ResponsiveKeyboard::Any);
    metadata.Converter = Properties::GetResponsiveKeyboardConverter();
    return metadata;
}

Properties::PropertyMetadata MakeSettersMetadata()
{
    Properties::PropertyMetadata metadata;
    metadata.DefaultValue =
        std::vector<std::shared_ptr<Styling::Triggers::Setter>>{};
    return metadata;
}

}

const Properties::DependencyProperty& ResponsiveRule::MinWidthProperty()
{
    static const auto& property = Properties::DependencyProperty::Register<ResponsiveRule, double>(
        "MinWidth", MakeDoubleMetadata(-std::numeric_limits<double>::infinity()));
    return property;
}

const Properties::DependencyProperty& ResponsiveRule::MaxWidthProperty()
{
    static const auto& property = Properties::DependencyProperty::Register<ResponsiveRule, double>(
        "MaxWidth", MakeDoubleMetadata(std::numeric_limits<double>::infinity()));
    return property;
}

const Properties::DependencyProperty& ResponsiveRule::MinHeightProperty()
{
    static const auto& property = Properties::DependencyProperty::Register<ResponsiveRule, double>(
        "MinHeight", MakeDoubleMetadata(-std::numeric_limits<double>::infinity()));
    return property;
}

const Properties::DependencyProperty& ResponsiveRule::MaxHeightProperty()
{
    static const auto& property = Properties::DependencyProperty::Register<ResponsiveRule, double>(
        "MaxHeight", MakeDoubleMetadata(std::numeric_limits<double>::infinity()));
    return property;
}

const Properties::DependencyProperty& ResponsiveRule::MinAspectRatioProperty()
{
    static const auto& property = Properties::DependencyProperty::Register<ResponsiveRule, double>(
        "MinAspectRatio", MakeDoubleMetadata(0.0));
    return property;
}

const Properties::DependencyProperty& ResponsiveRule::MaxAspectRatioProperty()
{
    static const auto& property = Properties::DependencyProperty::Register<ResponsiveRule, double>(
        "MaxAspectRatio", MakeDoubleMetadata(std::numeric_limits<double>::infinity()));
    return property;
}

const Properties::DependencyProperty& ResponsiveRule::ScopeProperty()
{
    static const auto& property = Properties::DependencyProperty::Register<ResponsiveRule, ResponsiveScope>(
        "Scope", MakeScopeMetadata());
    return property;
}

const Properties::DependencyProperty& ResponsiveRule::PointerProperty()
{
    static const auto& property =
        Properties::DependencyProperty::Register<ResponsiveRule, ResponsivePointer>(
            "Pointer", MakePointerMetadata());
    return property;
}

const Properties::DependencyProperty& ResponsiveRule::HoverProperty()
{
    static const auto& property =
        Properties::DependencyProperty::Register<ResponsiveRule, ResponsiveHover>(
            "Hover", MakeHoverMetadata());
    return property;
}

const Properties::DependencyProperty& ResponsiveRule::KeyboardProperty()
{
    static const auto& property =
        Properties::DependencyProperty::Register<ResponsiveRule, ResponsiveKeyboard>(
            "Keyboard", MakeKeyboardMetadata());
    return property;
}

const Properties::DependencyProperty& ResponsiveRule::SettersProperty()
{
    static const auto& property = Properties::DependencyProperty::Register<
        ResponsiveRule,
        std::vector<std::shared_ptr<Styling::Triggers::Setter>>>(
            "Setters", MakeSettersMetadata());
    return property;
}

}
