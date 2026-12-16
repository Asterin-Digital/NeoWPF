/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Layout/Grid/Grid.h>
#include <NeoWPF/UI/Layout/Grid/RowDefinition.h>
#include <NeoWPF/UI/Layout/Grid/ColumnDefinition.h>
#include <NeoWPF/UI/Properties/Registration/DependencyPropertyRegistration.h>
#include <NeoWPF/UI/Markup/Xaml/Runtime/XamlTypeRegistry.h>
#include <NeoWPF/UI/Markup/Xaml/Runtime/XamlPropertyBinding.h>
#include <NeoWPF/UI/Properties/Converters/CommonConverters.h>
#include <NeoWPF/UI/Properties/TypeConverter.h>

namespace {
    NeoWPF::UI::Properties::PropertyMetadata MakeGridRowMetadata() {
        NeoWPF::UI::Properties::PropertyMetadata metadata;
        metadata.DefaultValue = std::any(0);
        metadata.Converter = NeoWPF::UI::Properties::GetIntConverter();
        metadata.Flags = NeoWPF::UI::Properties::PropertyFlags::AffectsMeasure | NeoWPF::UI::Properties::PropertyFlags::AffectsArrange;
        return metadata;
    }

    NeoWPF::UI::Properties::PropertyMetadata MakeGridColumnMetadata() {
        NeoWPF::UI::Properties::PropertyMetadata metadata;
        metadata.DefaultValue = std::any(0);
        metadata.Converter = NeoWPF::UI::Properties::GetIntConverter();
        metadata.Flags = NeoWPF::UI::Properties::PropertyFlags::AffectsMeasure | NeoWPF::UI::Properties::PropertyFlags::AffectsArrange;
        return metadata;
    }

    NeoWPF::UI::Properties::PropertyMetadata MakeGridRowSpanMetadata() {
        NeoWPF::UI::Properties::PropertyMetadata metadata;
        metadata.DefaultValue = std::any(1);
        metadata.Converter = NeoWPF::UI::Properties::GetIntConverter();
        metadata.Flags = NeoWPF::UI::Properties::PropertyFlags::AffectsMeasure | NeoWPF::UI::Properties::PropertyFlags::AffectsArrange;
        return metadata;
    }

    NeoWPF::UI::Properties::PropertyMetadata MakeGridColumnSpanMetadata() {
        NeoWPF::UI::Properties::PropertyMetadata metadata;
        metadata.DefaultValue = std::any(1);
        metadata.Converter = NeoWPF::UI::Properties::GetIntConverter();
        metadata.Flags = NeoWPF::UI::Properties::PropertyFlags::AffectsMeasure | NeoWPF::UI::Properties::PropertyFlags::AffectsArrange;
        return metadata;
    }

    NeoWPF::UI::Properties::PropertyMetadata MakeRowDefinitionsMetadata() {
        NeoWPF::UI::Properties::PropertyMetadata metadata;
        metadata.DefaultValue = std::any();
        return metadata;
    }

    NeoWPF::UI::Properties::PropertyMetadata MakeColumnDefinitionsMetadata() {
        NeoWPF::UI::Properties::PropertyMetadata metadata;
        metadata.DefaultValue = std::any();
        return metadata;
    }
}

namespace NeoWPF::UI::Properties {
    void RegisterGridProperties() {
        RegisterAttachedProperty<::NeoWPF::UI::Grid, ::NeoWPF::UI::Visual, int>("Row", MakeGridRowMetadata());
        RegisterAttachedProperty<::NeoWPF::UI::Grid, ::NeoWPF::UI::Visual, int>("Column", MakeGridColumnMetadata());
        RegisterAttachedProperty<::NeoWPF::UI::Grid, ::NeoWPF::UI::Visual, int>("RowSpan", MakeGridRowSpanMetadata());
        RegisterAttachedProperty<::NeoWPF::UI::Grid, ::NeoWPF::UI::Visual, int>("ColumnSpan", MakeGridColumnSpanMetadata());

        ::NeoWPF::UI::Markup::Xaml::RegisterXamlCollectionProperty(
            ::NeoWPF::UI::Grid::RowDefinitionsProperty(),
            &::NeoWPF::UI::Grid::AddRowDefinition);
        ::NeoWPF::UI::Markup::Xaml::RegisterXamlCollectionProperty(
            ::NeoWPF::UI::Grid::ColumnDefinitionsProperty(),
            &::NeoWPF::UI::Grid::AddColumnDefinition);

        ::NeoWPF::UI::Markup::Xaml::RegisterXamlType<::NeoWPF::UI::Grid>(
            "Grid", "Children", "NeoWPF::UI::Grid", "NeoWPF/UI/Layout/Grid/Grid.h");
        ::NeoWPF::UI::Markup::Xaml::RegisterXamlType<::NeoWPF::UI::RowDefinition>(
            "RowDefinition", "", "NeoWPF::UI::RowDefinition", "NeoWPF/UI/Layout/Grid/RowDefinition.h");
        ::NeoWPF::UI::Markup::Xaml::RegisterXamlType<::NeoWPF::UI::ColumnDefinition>(
            "ColumnDefinition", "", "NeoWPF::UI::ColumnDefinition", "NeoWPF/UI/Layout/Grid/ColumnDefinition.h");
    }
}

const NeoWPF::UI::Properties::DependencyProperty& NeoWPF::UI::Grid::RowProperty() {
    static const auto& property = NeoWPF::UI::Properties::DependencyProperty::RegisterAttached<::NeoWPF::UI::Grid, ::NeoWPF::UI::Visual, int>("Row", MakeGridRowMetadata());
    return property;
}

const NeoWPF::UI::Properties::DependencyProperty& NeoWPF::UI::Grid::ColumnProperty() {
    static const auto& property = NeoWPF::UI::Properties::DependencyProperty::RegisterAttached<::NeoWPF::UI::Grid, ::NeoWPF::UI::Visual, int>("Column", MakeGridColumnMetadata());
    return property;
}

const NeoWPF::UI::Properties::DependencyProperty& NeoWPF::UI::Grid::RowSpanProperty() {
    static const auto& property = NeoWPF::UI::Properties::DependencyProperty::RegisterAttached<::NeoWPF::UI::Grid, ::NeoWPF::UI::Visual, int>("RowSpan", MakeGridRowSpanMetadata());
    return property;
}

const NeoWPF::UI::Properties::DependencyProperty& NeoWPF::UI::Grid::ColumnSpanProperty() {
    static const auto& property = NeoWPF::UI::Properties::DependencyProperty::RegisterAttached<::NeoWPF::UI::Grid, ::NeoWPF::UI::Visual, int>("ColumnSpan", MakeGridColumnSpanMetadata());
    return property;
}

const NeoWPF::UI::Properties::DependencyProperty& NeoWPF::UI::Grid::RowDefinitionsProperty() {
    static const auto& property = NeoWPF::UI::Properties::DependencyProperty::Register<::NeoWPF::UI::Grid, int>("RowDefinitions", MakeRowDefinitionsMetadata());
    return property;
}

const NeoWPF::UI::Properties::DependencyProperty& NeoWPF::UI::Grid::ColumnDefinitionsProperty() {
    static const auto& property = NeoWPF::UI::Properties::DependencyProperty::Register<::NeoWPF::UI::Grid, int>("ColumnDefinitions", MakeColumnDefinitionsMetadata());
    return property;
}
