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
#include <string>

#include <NeoWPF/UI/Properties/DependencyProperty.h>
#include <NeoWPF/UI/Properties/DependencyObject.h>
#include <NeoWPF/UI/Data/Binding.h>

namespace NeoWPF::UI::Data {
    class BindingExpression;
}

namespace NeoWPF::UI::Data {

/*
    @summary
    Provides operations for assigning bindings to dependency properties.
*/
class BindingOperations {
public:
    /*
        @summary
        Assigns a binding to a dependency property.

        @param target
        Object whose property is updated.

        @param property
        Property to update.

        @param binding
        Binding configuration.

        @returns
        The attached binding expression.
    */
    static std::shared_ptr<BindingExpression> SetBinding(Properties::DependencyObject& target,
                                                         const Properties::DependencyProperty& property,
                                                         const Binding& binding);
    /*
        @summary
        Assigns a binding using a dependency property pointer.

        @param target
        Object whose property is updated.

        @param property
        Property to update.

        @param binding
        Binding configuration.

        @returns
        The attached binding expression.
    */
    static std::shared_ptr<BindingExpression> SetBinding(Properties::DependencyObject& target,
                                                         const Properties::DependencyProperty* property,
                                                         const Binding& binding);
    /*
        @summary
        Assigns a binding using a registered property name.

        @param target
        Object whose property is updated.

        @param propertyName
        Registered property name.

        @param binding
        Binding configuration.

        @returns
        The attached binding expression.
    */
    static std::shared_ptr<BindingExpression> SetBinding(Properties::DependencyObject& target,
                                                         const std::string& propertyName,
                                                         const Binding& binding);

    /*
        @summary
        Removes a binding from a dependency property.

        @param target
        Object whose property is cleared.

        @param property
        Property to clear.
    */
    static void ClearBinding(Properties::DependencyObject& target,
                             const Properties::DependencyProperty& property);
    /*
        @summary
        Removes a binding using a dependency property pointer.

        @param target
        Object whose property is cleared.

        @param property
        Property to clear.
    */
    static void ClearBinding(Properties::DependencyObject& target,
                             const Properties::DependencyProperty* property);
    /*
        @summary
        Removes a binding using a registered property name.

        @param target
        Object whose property is cleared.

        @param propertyName
        Registered property name.
    */
    static void ClearBinding(Properties::DependencyObject& target,
                             const std::string& propertyName);

    /*
        @summary
        Returns the binding expression assigned to a dependency property.

        @param target
        Object to inspect.

        @param property
        Property to inspect.
    */
    static std::shared_ptr<BindingExpression> GetBindingExpression(const Properties::DependencyObject& target,
                                                                  const Properties::DependencyProperty& property);
    /*
        @summary
        Returns the binding expression for a dependency property pointer.

        @param target
        Object to inspect.

        @param property
        Property to inspect.
    */
    static std::shared_ptr<BindingExpression> GetBindingExpression(const Properties::DependencyObject& target,
                                                                  const Properties::DependencyProperty* property);
};

}
