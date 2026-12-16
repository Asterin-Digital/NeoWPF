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
#include <memory>
#include <NeoWPF/UI/Core/Media/Brush.h>
#include <shared_mutex>
#include <string>
#include <unordered_map>
#include <typeindex>

namespace NeoWPF::UI::Styling {
class Style;
}

namespace NeoWPF::Core::ApplicationResources {

class ResourceDictionary {
public:
    bool Contains(const std::string& key) const;
    bool TryGet(const std::string& key, std::any& outValue) const;
    void Set(const std::string& key, std::any value);
    void SetMany(const std::unordered_map<std::string, std::any>& values);
    void SetImplicitStyle(const std::type_index& targetType,
                          std::shared_ptr<NeoWPF::UI::Styling::Style> style);
    bool TryGetImplicitStyle(
        const std::type_index& targetType,
        std::shared_ptr<NeoWPF::UI::Styling::Style>& outStyle) const;
    std::any Get(const std::string& key) const;
    void Merge(const ResourceDictionary& dictionary);
    void Clear();

private:
    mutable std::shared_mutex m_mutex;
    std::unordered_map<std::string, std::any> m_resources;
    std::unordered_map<std::type_index, std::shared_ptr<NeoWPF::UI::Styling::Style>> m_implicitStyles;
};

class Resources {
public:
    static void Initialize();
    static void Shutdown();

    static ResourceDictionary& ApplicationResources();
    static bool TryFindResource(const std::string& key, std::any& outValue);
    static bool TryGetBrush(const std::string& key,
                            std::shared_ptr<NeoWPF::UI::Brush>& outBrush);
    static std::any FindResource(const std::string& key);
    static void SetResource(const std::string& key, std::any value);
    static void SetResources(const std::unordered_map<std::string, std::any>& values);
    static void SetImplicitStyle(
        const std::type_index& targetType,
        std::shared_ptr<NeoWPF::UI::Styling::Style> style);
    static bool TryFindImplicitStyle(
        const std::type_index& targetType,
        std::shared_ptr<NeoWPF::UI::Styling::Style>& outStyle);
    static bool TryGetResource(const std::string& key, std::any& outValue);
    static bool TryGetDouble(const std::string& key, double& outValue);

private:
    static ResourceDictionary s_applicationResources;
};

}
