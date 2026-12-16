/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Styling/Triggers/Setter.h>
#include <NeoWPF/UI/Properties/Converters/CommonConverters.h>
#include <NeoWPF/UI/Properties/DependencyProperty.h>

#include <functional>

namespace {

using SetterValueCallback = std::function<void(
    NeoWPF::UI::Styling::Triggers::Setter&,
    const std::any&)>;

NeoWPF::UI::Properties::PropertyMetadata MakeSetterMetadata(SetterValueCallback callback)
{
    NeoWPF::UI::Properties::PropertyMetadata metadata;
    metadata.DefaultValue = std::string();
    metadata.Converter = NeoWPF::UI::Properties::GetStringConverter();
    metadata.PropertyChangedCallback = [callback = std::move(callback)](
        NeoWPF::UI::Properties::DependencyObject* sender,
        const NeoWPF::UI::Properties::DependencyPropertyChangedEventArgs& args) {
        if (auto* setter = dynamic_cast<NeoWPF::UI::Styling::Triggers::Setter*>(sender)) {
            callback(*setter, args.NewValue);
        }
    };
    return metadata;
}

std::string ReadSetterString(const std::any& value)
{
    if (value.type() == typeid(std::string)) {
        return std::any_cast<std::string>(value);
    }
    if (value.type() == typeid(const char*)) {
        return std::any_cast<const char*>(value);
    }
    return {};
}

}

namespace NeoWPF::UI::Styling::Triggers {

const Properties::DependencyProperty& Setter::PropertyProperty()
{
    static const auto& property = Properties::DependencyProperty::Register<Setter, std::string>(
        "Property", MakeSetterMetadata([](Setter& setter, const std::any& value) {
            setter.SetProperty(ReadSetterString(value));
        }));
    return property;
}

const Properties::DependencyProperty& Setter::ValueProperty()
{
    Properties::PropertyMetadata metadata;
    metadata.DefaultValue = std::any{};
    static const auto& property =
        Properties::DependencyProperty::Register<Setter, std::any>(
            "Value", metadata);
    return property;
}

const Properties::DependencyProperty& Setter::TargetNameProperty()
{
    Properties::PropertyMetadata metadata;
    metadata.DefaultValue = std::string{};
    metadata.Converter = Properties::GetStringConverter();
    static const auto& property =
        Properties::DependencyProperty::Register<Setter, std::string>(
            "TargetName", metadata);
    return property;
}

}