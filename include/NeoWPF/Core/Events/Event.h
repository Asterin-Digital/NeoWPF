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

#include <algorithm>
#include <functional>
#include <vector>

namespace NeoWPF::Core {

template<typename... Args>
class Event {
public:
    using Delegate = std::function<void(Args...)>;

    Event& operator+=(const Delegate& handler) {
        m_handlers.push_back({handler, &handler});
        return *this;
    }

    Event& operator-=(const Delegate& handler) {
        const auto it = std::find_if(m_handlers.rbegin(), m_handlers.rend(),
            [&handler](const HandlerEntry& entry) {
                return entry.source == &handler;
            });
        if (it != m_handlers.rend()) {
            m_handlers.erase(std::next(it).base());
        }
        return *this;
    }

    void Invoke(Args... args) const {
        for (const auto& entry : m_handlers) {
            if (entry.handler) {
                entry.handler(args...);
            }
        }
    }

private:
    struct HandlerEntry {
        Delegate handler;
        const Delegate* source;
    };

    std::vector<HandlerEntry> m_handlers;
};

}
