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
#include <utility>

namespace NeoWPF::Core::Threading {

class CancellationToken {
public:
    CancellationToken() noexcept = default;

    bool IsCancellationRequested() const noexcept;

private:
    struct State;
    explicit CancellationToken(std::shared_ptr<State> state) noexcept;

    std::shared_ptr<State> m_state;
    friend class CancellationSource;
};

class CancellationSource {
public:
    CancellationSource();

    CancellationToken GetToken() const noexcept;
    bool IsCancellationRequested() const noexcept;
    bool RequestCancellation() noexcept;

private:
    std::shared_ptr<CancellationToken::State> m_state;
};

}
