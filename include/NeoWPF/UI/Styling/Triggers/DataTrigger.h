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
#include <mutex>
#include <string>

#include <NeoWPF/UI/Styling/Triggers/TriggerBase.h>

namespace NeoWPF::UI::Styling::Triggers {

/*
    @summary
    Applies setters when a bound data value matches.
*/
class DataTrigger : public TriggerBase {
public:
    DataTrigger() = default;

    /*
        @summary
        Creates a data trigger.

        @param bindingPath
        Bound data path.

        @param value
        Value that activates the trigger.
    */
    DataTrigger(const std::string& bindingPath, const std::any& value);

    /*
        @summary
        Sets the bound data path.

        @param bindingPath
        Data path.
    */
    void SetBindingPath(const std::string& bindingPath) noexcept;

    /*
        @summary
        Returns the bound data path used by the trigger.
    */
    std::string GetBindingPath() const;

    /*
        @summary
        Sets the value that activates the trigger.

        @param value
        Activation value.
    */
    void SetValue(const std::any& value);

    /*
        @summary
        Returns the activation value for the trigger.
    */
    std::any GetValue() const;

    /*
        @summary
        Tests whether the element's bound value activates the trigger.

        @param element
        Element whose value is evaluated.

        @internal
    */
    bool Evaluate(UIElement* element) const override;

private:
    mutable std::mutex m_dataMutex;
    std::string m_bindingPath;
    std::any m_value;
};

}
