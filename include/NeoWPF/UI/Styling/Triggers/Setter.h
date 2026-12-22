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
#include <NeoWPF/Core/Events/Notification.h>

#include <any>
#include <string>
#include <cstddef>
#include <functional>
#include <memory>

namespace NeoWPF::UI {
class UIElement;
}

namespace NeoWPF::UI::Styling::Triggers {

/*
    @summary
    Assigns a dependency property value to an element.
*/
class Setter : public Properties::DependencyObject {
public:
    using Properties::DependencyObject::SetValue;

    Setter() = default;
    Setter(const Setter& other);
    Setter& operator=(const Setter& other);
    Setter(Setter&& other) noexcept;
    Setter& operator=(Setter&& other) noexcept;
    /*
        @summary
        Creates a setter for a property value.

        @param propertyName
        Property name.

        @param value
        Value to assign.
    */
    Setter(const std::string& propertyName, const std::any& value);

    static const Properties::DependencyProperty& PropertyProperty();
    static const Properties::DependencyProperty& ValueProperty();
    static const Properties::DependencyProperty& TargetNameProperty();

    /*
        @summary
        Sets the property name targeted by the setter.

        @param propertyName
        Property name.
    */
    void SetProperty(const std::string& propertyName) noexcept;

    /*
        @summary
        Returns the dependency property name targeted by the setter.
    */
    std::string GetProperty() const;

    /*
        @summary
        Sets the value assigned by the setter.

        @param value
        Value to assign.
    */
    void SetValue(const std::any& value);

    /*
        @summary
        Returns the value applied by the setter.
    */
    std::any GetValue() const;

    /*
        @summary
        Sets the name of the descendant target.
    */
    void SetTargetName(const std::string& targetName);

    /*
        @summary
        Returns the name of the descendant target.
    */
    std::string GetTargetName() const;

    /*
        @summary
        Applies the setter to an element.

        @param element
        Element to update.
    */
    void Apply(UIElement* element) const;

    /*
        @internal
    */
    std::size_t AddChangedHandler(std::function<void()> handler);
    /*
        @internal
    */
    void RemoveChangedHandler(std::size_t handlerId);

protected:
    void OnDependencyPropertyChanged(
        const Properties::DependencyProperty& property,
        const Properties::PropertyMetadata& metadata,
        const std::any& oldValue,
        const std::any& newValue,
        Properties::PropertyValueSource source) override;

private:
    std::shared_ptr<::NeoWPF::Core::Notification<>> m_changed =
        std::make_shared<::NeoWPF::Core::Notification<>>();
};

}
