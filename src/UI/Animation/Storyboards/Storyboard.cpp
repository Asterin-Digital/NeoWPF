/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Animation/Storyboards/Storyboard.h>

namespace NeoWPF::UI::Animation {

void Storyboard::AddChild(const std::string& targetName,
                          const std::string& targetPropertyName,
                          std::shared_ptr<AnimationTimeline> timeline) {
    if (timeline) {
        m_children.push_back({targetName, targetPropertyName, std::move(timeline)});
    }
}

void Storyboard::Clear() {
    m_children.clear();
}

}
