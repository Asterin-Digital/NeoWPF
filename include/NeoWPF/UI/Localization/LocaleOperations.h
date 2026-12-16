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

#include <memory>
#include <string>

namespace NeoWPF::UI::Localization {

class LocaleExpression;

/*
    @summary
    Provides operations for assigning localized values to dependency properties.
*/
class LocaleOperations {
public:
    /*
        @summary
        Assigns a localization key to a dependency property.

        @param target
        Object whose property is updated.

        @param property
        Property to update.

        @param key
        Localization key.

        @returns
        The attached expression, or null for an empty key.
    */
    static std::shared_ptr<LocaleExpression> SetLocale(
        Properties::DependencyObject& target,
        const Properties::DependencyProperty& property,
        const std::wstring& key);

    /*
        @summary
        Assigns a localization key using a dependency property pointer.

        @param target
        Object whose property is updated.

        @param property
        Property to update.

        @param key
        Localization key.
    */
    static std::shared_ptr<LocaleExpression> SetLocale(
        Properties::DependencyObject& target,
        const Properties::DependencyProperty* property,
        const std::wstring& key);

    /*
        @summary
        Removes a localization expression from a dependency property.

        @param target
        Object whose property is cleared.

        @param property
        Property to clear.
    */
    static void ClearLocale(Properties::DependencyObject& target,
                             const Properties::DependencyProperty& property);
    /*
        @summary
        Removes a localization expression using a dependency property pointer.

        @param target
        Object whose property is cleared.

        @param property
        Property to clear.
    */
    static void ClearLocale(Properties::DependencyObject& target,
                            const Properties::DependencyProperty* property);

    /*
        @summary
        Returns the localization expression assigned to a dependency property.

        @param target
        Object to inspect.

        @param property
        Property to inspect.
    */
    static std::shared_ptr<LocaleExpression> GetLocaleExpression(
        const Properties::DependencyObject& target,
        const Properties::DependencyProperty& property);
    /*
        @summary
        Returns the localization expression using a dependency property pointer.

        @param target
        Object to inspect.

        @param property
        Property to inspect.
    */
    static std::shared_ptr<LocaleExpression> GetLocaleExpression(
        const Properties::DependencyObject& target,
        const Properties::DependencyProperty* property);
};

}