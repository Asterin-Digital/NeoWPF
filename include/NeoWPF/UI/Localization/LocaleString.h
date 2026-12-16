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

#include <NeoWPF/UI/Properties/DependencyObject.h>
#include <NeoWPF/UI/Properties/DependencyProperty.h>

#include <string>
#include <utility>

namespace NeoWPF::UI::Localization {

/*
    @summary
    Stores one localized key and value pair.
*/
class LocaleString : public Properties::DependencyObject {
public:
    using Properties::DependencyObject::SetValue;

    LocaleString() = default;

    /*
        @summary
        Creates a locale string.

        @param key
        Localization key.

        @param value
        Localized text.
    */
    LocaleString(std::wstring key, std::wstring value)
        : m_key(std::move(key))
        , m_value(std::move(value))
    {
    }

    LocaleString(const LocaleString& other)
        : m_key(other.m_key)
        , m_value(other.m_value)
    {
    }

    LocaleString& operator=(const LocaleString& other)
    {
        m_key = other.m_key;
        m_value = other.m_value;
        return *this;
    }

    static const Properties::DependencyProperty& KeyProperty();
    static const Properties::DependencyProperty& ValueProperty();

    /*
        @summary
        Sets the localization key.

        @param key
        Localization key.
    */
    void SetKey(const std::wstring& key);

    /*
        @summary
        Sets the localized text.

        @param value
        Localized text.
    */
    void SetValue(const std::wstring& value);

    /*
        @summary
        Returns the localization key.
    */
    const std::wstring& GetKey() const noexcept { return m_key; }

    /*
        @summary
        Returns the localized text value.
    */
    const std::wstring& GetValue() const noexcept { return m_value; }

private:
    std::wstring m_key;
    std::wstring m_value;
};

}
