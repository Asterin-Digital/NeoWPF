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

#include <memory>
#include <string>
#include <unordered_map>

namespace NeoWPF::UI::Markup::Xaml {

class XamlNamescope {
public:
    bool Register(const std::string& name,
                  const std::shared_ptr<NeoWPF::UI::Properties::DependencyObject>& object)
    {
        if (name.empty() || !object || m_objects.contains(name)) {
            return false;
        }

        m_objects.emplace(name, object);
        return true;
    }

    std::shared_ptr<NeoWPF::UI::Properties::DependencyObject> Find(const std::string& name) const
    {
        const auto iterator = m_objects.find(name);
        return iterator == m_objects.end() ? nullptr : iterator->second;
    }

    template<typename T>
    std::shared_ptr<T> Find(const std::string& name) const
    {
        return std::dynamic_pointer_cast<T>(Find(name));
    }

private:
    std::unordered_map<std::string, std::shared_ptr<NeoWPF::UI::Properties::DependencyObject>> m_objects;
};

}
