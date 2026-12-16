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

namespace NeoWPF::UI::Properties {
    class DependencyProperty;
    class DependencyObject;
}

namespace NeoWPF::UI::Data {

/*
    @summary
    Defines the update direction for a binding.
*/
enum class BindingMode {
    OneWay,
    TwoWay,
    OneTime,
};

/*
    @summary
    Stores common binding configuration.
*/
class BindingBase {
public:
    virtual ~BindingBase() = default;

    /*
        @summary
        Returns the binding update mode.
    */
    BindingMode GetMode() const noexcept {
        return m_mode;
    }

protected:
    explicit BindingBase(BindingMode mode = BindingMode::OneWay) : m_mode(mode) {}

    BindingMode m_mode;
};

}
