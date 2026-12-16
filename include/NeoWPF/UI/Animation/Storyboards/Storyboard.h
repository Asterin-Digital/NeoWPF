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

#include <NeoWPF/UI/Animation/Definitions/AnimationTimeline.h>
#include <memory>
#include <string>
#include <vector>

namespace NeoWPF::UI::Animation {

/*
    @summary
    Describes an animation assigned to a named target.
*/
struct StoryboardChild {
    std::string TargetName;
    std::string TargetPropertyName;
    std::shared_ptr<AnimationTimeline> Timeline;
};

/*
    @summary
    Groups animations for coordinated playback.
*/
class Storyboard {
public:
    /*
        @summary
        Adds an animation to the storyboard.

        @param targetName
        Target element name.

        @param targetPropertyName
        Target property name.

        @param timeline
        Animation timeline.
    */
    void AddChild(const std::string& targetName,
                  const std::string& targetPropertyName,
                  std::shared_ptr<AnimationTimeline> timeline);
    /*
        @summary
        Returns the animations assigned to the storyboard.
    */
    const std::vector<StoryboardChild>& GetChildren() const noexcept { return m_children; }
    /*
        @summary
        Removes all storyboard animations.
    */
    void Clear();

private:
    std::vector<StoryboardChild> m_children;
};

}
