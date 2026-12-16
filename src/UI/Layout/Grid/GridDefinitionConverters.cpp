/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Layout/Grid/Grid.h>
#include <NeoWPF/UI/Layout/Grid/GridDefinitionConverters.h>
#include <NeoWPF/UI/Properties/TypeConverter.h>
#include <NeoWPF/Platform/PlatformUtils.h>

#include <string>

namespace {

bool ParseGridLengthValue(const std::string& rawValue, NeoWPF::UI::Grid::GridLength& length)
{
    std::string value = NeoWPF::Platform::Trim(rawValue);
    if (value.empty()) {
        return false;
    }

    const std::string lowered = NeoWPF::Platform::ToLower(value);
    if (lowered == "auto") {
        length = NeoWPF::UI::Grid::GridLength::Auto();
        return true;
    }
    if (lowered == "*") {
        length = NeoWPF::UI::Grid::GridLength::Star();
        return true;
    }
    if (lowered.size() > 1 && lowered.back() == '*') {
        const std::string weight = lowered.substr(0, lowered.size() - 1);
        try {
            const int starWeight = std::stoi(weight);
            length = NeoWPF::UI::Grid::GridLength::Star(starWeight);
            return true;
        } catch (...) {
            return false;
        }
    }

    try {
        const int pixels = std::stoi(lowered);
        length = NeoWPF::UI::Grid::GridLength::Fixed(pixels);
        return true;
    } catch (...) {
        return false;
    }
}

class GridLengthValueConverter final : public NeoWPF::UI::Properties::TypeConverter {
public:
    bool ConvertFromString(const std::string& rawValue, std::any& convertedValue) const override
    {
        NeoWPF::UI::Grid::GridLength length{};
        if (!ParseGridLengthValue(rawValue, length)) {
            return false;
        }

        convertedValue = length;
        return true;
    }

    bool TryConvertToCode(const std::string& rawValue, std::string& expression) const override
    {
        NeoWPF::UI::Grid::GridLength length{};
        if (!ParseGridLengthValue(rawValue, length)) {
            return false;
        }

        switch (length.Mode) {
        case NeoWPF::UI::SizeMode::Auto:
            expression = "NeoWPF::UI::Grid::GridLength::Auto()";
            return true;
        case NeoWPF::UI::SizeMode::Star:
            expression = "NeoWPF::UI::Grid::GridLength::Star(" +
                         std::to_string(length.Value) + ")";
            return true;
        case NeoWPF::UI::SizeMode::Fixed:
            expression = "NeoWPF::UI::Grid::GridLength::Fixed(" +
                         std::to_string(length.Value) + ")";
            return true;
        }
        return false;
    }
};

}

namespace NeoWPF::UI::Properties {

std::shared_ptr<TypeConverter> GetGridLengthConverter()
{
    static const auto converter = std::make_shared<GridLengthValueConverter>();
    return converter;
}

class GridDefinitionModeConverter final : public TypeConverter {
public:
    bool ConvertFromString(const std::string& rawValue, std::any& convertedValue) const override
    {
        NeoWPF::UI::Grid::GridLength length{};
        if (!ParseGridLengthValue(rawValue, length)) {
            return false;
        }

        convertedValue = static_cast<int>(length.Mode);
        return true;
    }
};

std::shared_ptr<TypeConverter> GetGridDefinitionModeConverter()
{
    static const auto converter = std::make_shared<GridDefinitionModeConverter>();
    return converter;
}

}
