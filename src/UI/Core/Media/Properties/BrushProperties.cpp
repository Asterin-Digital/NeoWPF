/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Core/Media/SolidColorBrush.h>
#include <NeoWPF/UI/Markup/Xaml/Runtime/XamlTypeRegistry.h>
#include <NeoWPF/UI/Properties/Converters/CommonConverters.h>
#include <NeoWPF/UI/Properties/DependencyProperty.h>
#include <NeoWPF/UI/Properties/Registration/DependencyPropertyRegistration.h>

namespace NeoWPF::UI {

const Properties::DependencyProperty& Brush::OpacityProperty()
{
    static const auto& property = []() -> const Properties::DependencyProperty& {
        Properties::PropertyMetadata metadata;
        metadata.DefaultValue = 1.0;
        metadata.Converter = Properties::GetDoubleConverter();
        metadata.Flags = Properties::PropertyFlags::AffectsRender;
        return Properties::DependencyProperty::Register<Brush, double>("Opacity", metadata);
    }();
    return property;
}

const Properties::DependencyProperty& Brush::TransformProperty()
{
    static const auto& property = Properties::DependencyProperty::Register<
        Brush, std::shared_ptr<Core::Transform>>(
            "Transform", Properties::PropertyMetadata{std::shared_ptr<Core::Transform>{}});
    return property;
}

const Properties::DependencyProperty& Brush::RelativeTransformProperty()
{
    static const auto& property = Properties::DependencyProperty::Register<
        Brush, std::shared_ptr<Core::Transform>>(
            "RelativeTransform", Properties::PropertyMetadata{std::shared_ptr<Core::Transform>{}});
    return property;
}

const Properties::DependencyProperty& SolidColorBrush::ArgbProperty()
{
    static const auto& property = []() -> const Properties::DependencyProperty& {
        Properties::PropertyMetadata metadata;
        metadata.DefaultValue = std::uint32_t{};
        metadata.Converter = Properties::GetIntConverter();
        metadata.Flags = Properties::PropertyFlags::AffectsRender;
        return Properties::DependencyProperty::Register<SolidColorBrush, std::uint32_t>("Argb", metadata);
    }();
    return property;
}

}

namespace NeoWPF::UI::Properties {

void RegisterBrushProperties()
{
    (void)UI::Brush::OpacityProperty();
    (void)UI::Brush::TransformProperty();
    (void)UI::Brush::RelativeTransformProperty();
}

void RegisterSolidColorBrushProperties()
{
    RegisterBrushProperties();
    (void)UI::SolidColorBrush::ArgbProperty();
    UI::Markup::Xaml::RegisterXamlType<UI::SolidColorBrush>(
        "SolidColorBrush", "", "NeoWPF::UI::SolidColorBrush",
        "NeoWPF/UI/Core/Media/SolidColorBrush.h");
}

}