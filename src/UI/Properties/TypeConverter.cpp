/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Properties/TypeConverter.h>
#include <NeoWPF/Platform/PlatformUtils.h>

namespace NeoWPF::UI::Properties {

bool TypeConverter::CanConvertFrom(const std::type_info& sourceType) const {
    return sourceType == typeid(std::string);
}

bool TypeConverter::CanConvertFromString(const std::string& value) const {
    return !NeoWPF::Platform::Trim(value).empty();
}

bool TypeConverter::TryConvertToCode(const std::string&, std::string& expression) const {
    expression.clear();
    return false;
}

NeoWPF::Result<std::string> TypeConverter::ConvertToString(const std::any& value) const {
    if (value.type() == typeid(std::string)) {
        return NeoWPF::Success<std::string>{std::any_cast<std::string>(value)};
    }
    if (value.type() == typeid(std::wstring)) {
        return NeoWPF::Platform::WideToUtf8(std::any_cast<std::wstring>(value));
    }
    return NeoWPF::Fail<std::string>{"Value cannot be converted to a string"};
}

}
