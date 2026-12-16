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

#include <atomic>
#include <memory>
#include <mutex>
#include <string>

namespace NeoWPF::UI::Localization {

/*
    @summary
    Binds a dependency property to a localized string.

    @details
    The property is refreshed when the active locale changes.
*/
class LocaleExpression {
public:
    /*
        @summary
        Creates a locale expression for a dependency property.

        @param target
        Object whose property is updated.

        @param property
        Property to update.

        @param key
        Localization key.
    */
    LocaleExpression(Properties::DependencyObject& target,
                     const Properties::DependencyProperty& property,
                     std::wstring key);
    ~LocaleExpression();

    /*
        @summary
        Starts updating the target property.
    */
    void Attach();

    /*
        @summary
        Stops updating the target property.
    */
    void Detach();

    /*
        @summary
        Applies the current localized value to the target property.
    */
    void Refresh();

    /*
        @summary
        Returns the localization key resolved by this expression.
    */
    const std::wstring& GetKey() const noexcept { return m_key; }
    /*
        @summary
        Returns the dependency property updated by this expression.
    */
    const Properties::DependencyProperty& GetTargetProperty() const noexcept { return m_targetProperty; }
    /*
        @summary
        Returns the object updated by this expression.
    */
    Properties::DependencyObject& GetTarget() const noexcept { return m_target; }

private:
    struct LifetimeState {
        std::recursive_mutex mutex;
        bool active = true;
    };

    Properties::DependencyObject& m_target;
    const Properties::DependencyProperty& m_targetProperty;
    std::wstring m_key;
    std::shared_ptr<LifetimeState> m_lifetimeState = std::make_shared<LifetimeState>();
    std::size_t m_subscriptionId = 0;
    std::atomic<bool> m_isAttached{false};
};

}