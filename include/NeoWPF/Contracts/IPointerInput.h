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

#include <cstdint>

namespace NeoWPF::Input::Core {
class PointerEventArgs;
}

namespace NeoWPF::Contracts {

/*
    @summary
    Receives normalized pointer packets from platform input producers.

    @internal
*/
class IPointerInput {
public:
    virtual ~IPointerInput() = default;

    /*
        @summary
        Submits a pointer event for the currently selected framework input root.

        @param eventArgs
        The normalized pointer event packet.

        @internal
    */
    virtual void SubmitPointerEvent(
        const NeoWPF::Input::Core::PointerEventArgs& eventArgs) = 0;
};

}