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
#include <vector>

namespace NeoWPF::UI::Styling::Triggers {

class TriggerBase;

/*
    @summary
    Stores a collection of style triggers.
*/
class TriggerCollection {
public:
    /*
        @summary
        Adds a trigger to the collection.

        @param trigger
        Trigger to add.
    */
    void Add(const std::shared_ptr<TriggerBase>& trigger);

    /*
        @summary
        Removes a trigger from the collection.

        @param trigger
        Trigger to remove.
    */
    void Remove(const std::shared_ptr<TriggerBase>& trigger);

    /*
        @summary
        Removes all triggers from the collection.
    */
    void Clear();

    /*
        @summary
        Returns the triggers in the collection.
    */
    std::vector<std::shared_ptr<TriggerBase>> GetTriggers() const;

private:
    mutable std::mutex m_triggersMutex;
    std::vector<std::shared_ptr<TriggerBase>> m_triggers;
};

}
