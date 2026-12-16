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
#include <mutex>
#include <string>
#include <vector>

#include <NeoWPF/UI/Styling/Triggers/TriggerBase.h>

namespace NeoWPF::UI::Styling::Triggers {

class TriggerAction;

/*
    @summary
    Invokes actions when a routed event occurs.
*/
class EventTrigger : public TriggerBase {
public:
    EventTrigger() = default;

    /*
        @summary
        Creates an event trigger.

        @param routedEventName
        Routed event name.
    */
    explicit EventTrigger(const std::string& routedEventName);

    /*
        @summary
        Sets the routed event observed by the trigger.

        @param routedEventName
        Routed event name.
    */
    void SetRoutedEventName(const std::string& routedEventName) noexcept;

    /*
        @summary
        Returns the routed event name observed by the trigger.
    */
    std::string GetRoutedEventName() const;

    /*
        @summary
        Adds an action invoked by the trigger.

        @param action
        Action to add.
    */
    void AddAction(const std::shared_ptr<TriggerAction>& action);
    /*
        @summary
        Returns the actions registered with the trigger.
    */
    std::vector<std::shared_ptr<TriggerAction>> GetActions() const;

    /*
        @summary
        Reports whether an element and routed event name are configured.

        @param element
        Element whose event state is evaluated.

        @internal
    */
    bool Evaluate(UIElement* element) const override;
    /*
        @summary
        Invokes the trigger actions for an element.

        @param element
        Element that raised the event.
    */
    void Invoke(UIElement* element) const;

private:
    mutable std::mutex m_eventMutex;
    std::string m_routedEventName;
    std::vector<std::shared_ptr<TriggerAction>> m_actions;
};

}
