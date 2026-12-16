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

#include <cstddef>
#include <initializer_list>
#include <vector>

namespace NeoWPF::UI::Core {

class DoubleCollection {
public:
    using value_type = double;
    using container_type = std::vector<value_type>;
    using const_iterator = container_type::const_iterator;

    DoubleCollection() = default;
    DoubleCollection(std::initializer_list<value_type> values)
        : m_values(values) {}

    std::size_t GetCount() const noexcept { return m_values.size(); }
    bool IsEmpty() const noexcept { return m_values.empty(); }

    const value_type& operator[](std::size_t index) const noexcept { return m_values[index]; }

    const_iterator begin() const noexcept { return m_values.begin(); }
    const_iterator end() const noexcept { return m_values.end(); }

    void Add(value_type value) { m_values.push_back(value); }
    void Clear() noexcept { m_values.clear(); }

    bool operator==(const DoubleCollection& other) const noexcept {
        return m_values == other.m_values;
    }

    bool operator!=(const DoubleCollection& other) const noexcept {
        return !(*this == other);
    }

private:
    container_type m_values;
};

}
