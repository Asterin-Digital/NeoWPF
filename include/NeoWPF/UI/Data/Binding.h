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

#include <memory>
#include <optional>
#include <string>

#include <NeoWPF/UI/Data/BindingBase.h>
#include <NeoWPF/UI/Properties/DependencyObject.h>

namespace NeoWPF::UI::Data {
class INotifyPropertyChanged;
}

namespace NeoWPF::UI::Data {

/*
    @summary
    Describes a property path and its binding source.
*/
class Binding : public BindingBase {
public:
    /*
        @summary
        Creates a binding for a property path.

        @param path
        Source property path.

        @param mode
        Binding update mode.
    */
    Binding(std::string path,
            BindingMode mode = BindingMode::OneWay)
        : BindingBase(mode)
        , m_path(std::move(path))
    {
    }

    /*
        @summary
        Returns the source property path.
    */
    const std::string& GetPath() const noexcept {
        return m_path;
    }

    /*
        @summary
        Sets the binding update mode.

        @param mode
        Binding update mode.
    */
    Binding& WithMode(BindingMode mode) noexcept {
        m_mode = mode;
        return *this;
    }

    /*
        @summary
        Returns the dependency object binding source, if set.
    */
    const std::optional<std::weak_ptr<Properties::DependencyObject>>& GetSourceObject() const noexcept {
        return m_sourceObject;
    }

    /*
        @summary
        Sets a dependency object as the binding source.

        @param source
        Binding source.
    */
    Binding& WithSource(const std::shared_ptr<Properties::DependencyObject>& source) noexcept {
        m_sourceObject = source;
        return *this;
    }

    /*
        @summary
        Returns the property-notifying binding source, if set.
    */
    const std::optional<std::weak_ptr<INotifyPropertyChanged>>& GetSourcePoco() const noexcept {
        return m_sourcePoco;
    }

    /*
        @summary
        Sets a property-notifying object as the binding source.

        @param source
        Binding source.
    */
    Binding& WithSource(const std::shared_ptr<INotifyPropertyChanged>& source) noexcept {
        m_sourcePoco = source;
        return *this;
    }

private:
    std::string m_path;
    std::optional<std::weak_ptr<Properties::DependencyObject>> m_sourceObject;
    std::optional<std::weak_ptr<INotifyPropertyChanged>> m_sourcePoco;
};

}
