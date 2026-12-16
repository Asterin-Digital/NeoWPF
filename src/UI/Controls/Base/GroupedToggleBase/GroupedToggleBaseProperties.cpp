/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Controls/Base/GroupedToggleBase/GroupedToggleBase.h>
#include <NeoWPF/UI/Properties/Converters/CommonConverters.h>
#include <NeoWPF/UI/Properties/Registration/DependencyPropertyRegistration.h>

namespace NeoWPF::UI::Properties {

void RegisterGroupedToggleBaseProperties()
{
    PropertyMetadata metadata;
    metadata.DefaultValue = std::any(std::wstring());
    metadata.Converter = GetWideStringConverter();
    RegisterProperty<UI::GroupedToggleBase, std::wstring>(
        "GroupName", &UI::GroupedToggleBase::GetGroupName, &UI::GroupedToggleBase::SetGroupName, metadata);
}

}

const NeoWPF::UI::Properties::DependencyProperty& NeoWPF::UI::GroupedToggleBase::GroupNameProperty()
{
    static const auto& property = NeoWPF::UI::Properties::RegisterStaticPropertyHandle<
        NeoWPF::UI::GroupedToggleBase, std::wstring>(
            "GroupName", &NeoWPF::UI::GroupedToggleBase::GetGroupName,
            &NeoWPF::UI::GroupedToggleBase::SetGroupName);
    return *property;
}