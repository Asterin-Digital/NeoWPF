/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Localization/LocaleString.h>

void NeoWPF::UI::Localization::LocaleString::SetKey(const std::wstring& key)
{
    if (!IsApplyingPropertyValue()) {
        Properties::DependencyObject::SetValue(KeyProperty(), key);
        return;
    }
    m_key = key;
}

void NeoWPF::UI::Localization::LocaleString::SetValue(const std::wstring& value)
{
    if (!IsApplyingPropertyValue()) {
        Properties::DependencyObject::SetValue(ValueProperty(), value);
        return;
    }
    m_value = value;
}