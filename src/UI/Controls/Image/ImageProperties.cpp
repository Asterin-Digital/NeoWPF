/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Controls/Image/Image.h>
#include <NeoWPF/UI/Properties/Registration/DependencyPropertyRegistration.h>

#include <stdexcept>

namespace NeoWPF::UI::Properties {
    namespace UI = ::NeoWPF::UI;

void RegisterImageProperties() {
    PropertyMetadata sourceMetadata;
    sourceMetadata.DefaultValue = std::any(std::shared_ptr<::NeoWPF::UI::Core::Media::ImageSource>());
    sourceMetadata.Flags = PropertyFlags::AffectsMeasure | PropertyFlags::AffectsArrange | PropertyFlags::AffectsRender;
    RegisterProperty<UI::Image, std::shared_ptr<::NeoWPF::UI::Core::Media::ImageSource>>(
        "Source",
        &UI::Image::GetSource,
        &UI::Image::SetSource,
        sourceMetadata);

    PropertyMetadata stretchMetadata;
    stretchMetadata.DefaultValue = std::any(UI::Core::Media::Stretch::Uniform);
    stretchMetadata.Flags = PropertyFlags::AffectsArrange | PropertyFlags::AffectsRender;
    RegisterProperty<UI::Image, UI::Core::Media::Stretch>(
        "Stretch",
        &UI::Image::GetStretch,
        &UI::Image::SetStretch,
        stretchMetadata);

    PropertyMetadata stretchDirectionMetadata;
    stretchDirectionMetadata.DefaultValue = std::any(UI::Core::Media::StretchDirection::Both);
    stretchDirectionMetadata.Flags = PropertyFlags::AffectsArrange | PropertyFlags::AffectsRender;
    RegisterProperty<UI::Image, UI::Core::Media::StretchDirection>(
        "StretchDirection",
        &UI::Image::GetStretchDirection,
        &UI::Image::SetStretchDirection,
        stretchDirectionMetadata);
}

}

namespace NeoWPF::UI {
namespace {

const Properties::DependencyProperty& EnsureImageProperty(const char* name)
{
    Properties::RegisterImageProperties();
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty(
        name, typeid(Image));
    if (!property) {
        throw std::logic_error("Image dependency property was not registered");
    }
    return *property;
}

}

const Properties::DependencyProperty& Image::SourceProperty = EnsureImageProperty("Source");
const Properties::DependencyProperty& Image::StretchProperty = EnsureImageProperty("Stretch");
const Properties::DependencyProperty& Image::StretchDirectionProperty = EnsureImageProperty("StretchDirection");

}
