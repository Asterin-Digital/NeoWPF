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

#include <NeoWPF/UI/Animation/Easing/EasingFunctionBase.h>

#include <any>
#include <memory>

namespace NeoWPF::UI::Animation {

/*
    @summary
    Defines common timing for an animation.
*/
enum class RepeatBehavior { Once, Loop, Count };
/*
    @summary
    Defines how an animation uses its final value after playback.
*/
enum class FillBehavior { Stop, HoldEnd };

/*
    @summary
    Base class for value animations.
*/
class AnimationTimeline {
public:
    virtual ~AnimationTimeline() = default;
    /*
        @summary
        Calculates the animated value at the specified progress.

        @param progress
        Normalized progress from the beginning to the end of the animation.
    */
    virtual std::any GetCurrentValue(double progress) const = 0;

    /*
        @summary
        Sets the animation duration.

        @param seconds
        Duration in seconds.
    */
    void SetDuration(float seconds) noexcept { m_duration = seconds < 0.0f ? 0.0f : seconds; }

    /*
        @summary
        Sets the animation start delay.

        @param seconds
        Delay in seconds.
    */
    void SetBeginTime(float seconds) noexcept { m_beginTime = seconds < 0.0f ? 0.0f : seconds; }

    /*
        @summary
        Sets whether the animation reverses after each pass.

        @param value
        True to reverse automatically.
    */
    void SetAutoReverse(bool value) noexcept { m_autoReverse = value; }

    /*
        @summary
        Sets the animation repeat behavior.

        @param behavior
        Repeat behavior.

        @param count
        Repeat count when Count is selected.
    */
    void SetRepeatBehavior(RepeatBehavior behavior, int count = 1) noexcept;

    /*
        @summary
        Returns the current animation duration in seconds.
    */
    float GetDuration() const noexcept { return m_duration; }

    /*
        @summary
        Returns the current animation start delay in seconds.
    */
    float GetBeginTime() const noexcept { return m_beginTime; }

    /*
        @summary
        Returns whether the animation reverses automatically after each pass.
    */
    bool GetAutoReverse() const noexcept { return m_autoReverse; }

    /*
        @summary
        Returns the current repeat behavior.
    */
    RepeatBehavior GetRepeatBehavior() const noexcept { return m_repeatBehavior; }

    /*
        @summary
        Returns the current repeat count.
    */
    int GetRepeatCount() const noexcept { return m_repeatCount; }

    /*
        @summary
        Sets the behavior after the animation completes.

        @param behavior
        Fill behavior.
    */
    void SetFillBehavior(FillBehavior behavior) noexcept { m_fillBehavior = behavior; }

    /*
        @summary
        Sets the easing function.

        @param easing
        Easing function to use.
    */
    void SetEasingFunction(std::shared_ptr<Easing::EasingFunctionBase> easing) noexcept { m_easingFunction = std::move(easing); }

    /*
        @summary
        Returns the fill behavior after the animation completes.
    */
    FillBehavior GetFillBehavior() const noexcept { return m_fillBehavior; }

protected:
    double ApplyEasing(double linearProgress) const noexcept;

private:
    float m_duration = 0.0f;
    float m_beginTime = 0.0f;
    bool m_autoReverse = false;
    RepeatBehavior m_repeatBehavior = RepeatBehavior::Once;
    int m_repeatCount = 1;
    FillBehavior m_fillBehavior = FillBehavior::Stop;
    std::shared_ptr<Easing::EasingFunctionBase> m_easingFunction;
};

}