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

#include <NeoWPF/UI/Styling/Triggers/Actions/TriggerAction.h>

namespace NeoWPF::UI::Animation { class Storyboard; }

namespace NeoWPF::UI::Styling::Triggers {

class BeginStoryboardAction : public TriggerAction {
public:
    explicit BeginStoryboardAction(std::shared_ptr<UI::Animation::Storyboard> storyboard);
    void Invoke(UIElement* element) const override;

private:
    std::shared_ptr<UI::Animation::Storyboard> m_storyboard;
};

}
