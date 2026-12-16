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

#include <string>
#include <memory>
#include <NeoWPF/Input/Core/Events.h>

namespace NeoWPF::UI
{
    class UIElement;
}

namespace NeoWPF::Input::Core
{
    struct RoutedEvent;

    /*
        @summary
        Defines how a routed event travels through the visual tree.
    */
    enum class RoutingStrategy
    {
        Tunnel,
        Bubble,
        Direct
    };

    /*
        @summary
        Carries routing state for an input event.
    */
    class RoutedEventArgs : public virtual InputEventArgs
    {
    public:
        RoutedEventArgs(RoutingStrategy strategy);
        virtual ~RoutedEventArgs() = default;

        /*
            @summary
            Returns the strategy used to route this event.
        */
        RoutingStrategy GetRoutingStrategy() const { return m_routingStrategy; }

        /*
            @summary
            Returns the current source element.
        */
        NeoWPF::UI::UIElement* GetSource() const { return m_source; }
        /*
            @summary
            Sets the current source element.

            @param source
            Element currently receiving the event.
        */
        void SetSource(NeoWPF::UI::UIElement* source) { m_source = source; }

        /*
            @summary
            Returns the element that originally raised the event.
        */
        NeoWPF::UI::UIElement* GetOriginalSource() const { return m_originalSource; }
        /*
            @summary
            Sets the element that originally raised the event.

            @param originalSource
            Element that raised the event.
        */
        void SetOriginalSource(NeoWPF::UI::UIElement* originalSource) { m_originalSource = originalSource; }

        /*
            @summary
            Returns the routed event descriptor.
        */
        const RoutedEvent* GetRoutedEvent() const { return m_routedEvent; }
        /*
            @summary
            Assigns the routed event descriptor.

            @param routedEvent
            Event descriptor to assign.
        */
        void SetRoutedEvent(const RoutedEvent* routedEvent);

    protected:
        RoutingStrategy m_routingStrategy;
        NeoWPF::UI::UIElement* m_source = nullptr;
        NeoWPF::UI::UIElement* m_originalSource = nullptr;
        const RoutedEvent* m_routedEvent = nullptr;
    };

    /*
        @summary
        Describes a routed event type.
    */
    struct RoutedEvent
    {
        std::string Name;
        RoutingStrategy Strategy;
        std::size_t EventTypeId;

        RoutedEvent(const std::string& name, RoutingStrategy strategy, std::size_t typeId)
            : Name(name), Strategy(strategy), EventTypeId(typeId)
        {
        }

        bool operator==(const RoutedEvent& other) const
        {
            return EventTypeId == other.EventTypeId;
        }
    };

    /*
        @summary
        Adds routing state to a pointer packet.

        @internal
    */
    class RoutedPointerEventArgs : public PointerEventArgs, public RoutedEventArgs
    {
    public:
        /*
            @summary
            Creates routed arguments from a pointer packet.

            @internal
        */
        RoutedPointerEventArgs(const RoutedEvent& routedEvent,
                               const PointerEventArgs& pointerEvent)
                        : InputEventArgs(pointerEvent),
                            PointerEventArgs(pointerEvent),
                            RoutedEventArgs(routedEvent.Strategy)
        {
            SetRoutedEvent(&routedEvent);
        }
    };

    /*
        @summary
        Combines keyboard input data with routed-event state.

        @internal
    */
    class RoutedKeyboardEventArgs : public KeyboardEventArgs, public RoutedEventArgs
    {
    public:
        RoutedKeyboardEventArgs(const RoutedEvent& routedEvent, int keyCode, bool isKeyDown, wchar_t charCode = 0, int repeatCount = 1)
            : KeyboardEventArgs(keyCode, isKeyDown, charCode, repeatCount), RoutedEventArgs(routedEvent.Strategy)
        {
            SetRoutedEvent(&routedEvent);
        }
    };

    /*
        @summary
        Returns the routed pointer event definition.

        @internal
    */
    const RoutedEvent& PointerEvent();
    /*
        @summary
        Returns the preview pointer-pressed event definition.
    */
    const RoutedEvent& PreviewPointerPressedEvent();
    /*
        @summary
        Returns the pointer-pressed event definition.
    */
    const RoutedEvent& PointerPressedEvent();
    /*
        @summary
        Returns the pointer-moved event definition.
    */
    const RoutedEvent& PointerMovedEvent();
    /*
        @summary
        Returns the pointer-released event definition.
    */
    const RoutedEvent& PointerReleasedEvent();
    /*
        @summary
        Returns the pointer-entered event definition.
    */
    const RoutedEvent& PointerEnteredEvent();
    /*
        @summary
        Returns the pointer-exited event definition.
    */
    const RoutedEvent& PointerExitedEvent();
    /*
        @summary
        Returns the pointer-canceled event definition.
    */
    const RoutedEvent& PointerCanceledEvent();
    /*
        @summary
        Returns the pointer-wheel event definition.
    */
    const RoutedEvent& PointerWheelEvent();
    const RoutedEvent& PreviewKeyDownEvent();
    const RoutedEvent& PreviewKeyUpEvent();
    const RoutedEvent& KeyDownEvent();
    const RoutedEvent& KeyUpEvent();
}

