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

#include <chrono>
#include <cstddef>
#include <functional>
#include <memory>

namespace NeoWPF::Core::Threading {

enum class ShutdownMode {
    CancelPending,
    DrainPending,
};

class MainThreadExecutor {
private:
    struct State;

public:
    class Handle {
    public:
        bool Post(std::function<void()> task) const;

    private:
        explicit Handle(const std::shared_ptr<State>& state) noexcept;
        std::weak_ptr<State> m_state;
        friend class MainThreadExecutor;
    };

    MainThreadExecutor();
    ~MainThreadExecutor();

    MainThreadExecutor(const MainThreadExecutor&) = delete;
    MainThreadExecutor& operator=(const MainThreadExecutor&) = delete;

    bool Post(std::function<void()> task);
    Handle GetHandle() const noexcept;
    std::size_t Drain(std::chrono::milliseconds budget);
    bool IsCurrentThread() const noexcept;
    bool IsStopped() const noexcept;
    void Stop(ShutdownMode mode = ShutdownMode::CancelPending) noexcept;

private:
    std::shared_ptr<State> m_state;
};

}
