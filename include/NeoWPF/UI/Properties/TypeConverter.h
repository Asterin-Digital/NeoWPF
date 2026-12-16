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

#include <any>
#include <string>
#include <typeinfo>

#include <NeoWPF/Feedback/Result.h>

namespace NeoWPF::UI::Properties {

class TypeConverter {
public:
    virtual ~TypeConverter() = default;

    virtual bool CanConvertFrom(const std::type_info& sourceType) const;
    virtual bool CanConvertFromString(const std::string& value) const;
    virtual bool ConvertFromString(const std::string& rawValue, std::any& convertedValue) const = 0;
    virtual bool TryConvertToCode(const std::string& rawValue, std::string& expression) const;

    virtual NeoWPF::Result<std::string> ConvertToString(const std::any& value) const;
};

}
