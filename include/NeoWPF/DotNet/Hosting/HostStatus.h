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

#include <NeoWPF/Feedback/Hints.h>

#include <cstdint>
#include <string>

namespace NeoWPF::DotNet::Hosting {

enum class HostStatusCode : std::uint32_t {
    Ok,
    UnsupportedPlatform,
    RuntimeNotFound,
    HostFxrLoadFailed,
    HostFxrSymbolMissing,
    FrameworkMissing,
    RuntimeInitFailed,
    BridgeMissing,
    BridgeLoadFailed,
    AbiMismatch,
    AlreadyStarted,
    Stopped,
};

class HostStatus : public NeoWPF::Hints<HostStatus> {
public:
    HostStatus() = default;
    explicit HostStatus(HostStatusCode code) noexcept : m_code(code) {}

    HostStatusCode Code() const noexcept { return m_code; }
    bool Succeeded() const noexcept { return m_code == HostStatusCode::Ok; }

    /*
        @summary
        Gets the raw hostfxr result associated with this status.
    */
    std::int32_t GetRawHostFxrResult() const noexcept { return m_rawHostFxrResult; }

    const std::string& Message() const noexcept { return m_message; }
    const std::string& Hint() const noexcept { return GetHint(); }

    /*
        @summary
        Sets the raw hostfxr result associated with this status.

        @param result
        Result returned by a hostfxr operation, or zero when unavailable.
    */
    HostStatus& SetRawHostFxrResult(std::int32_t result) noexcept {
        m_rawHostFxrResult = result;
        return *this;
    }

    HostStatus& SetMessage(std::string message) {
        m_message = std::move(message);
        return *this;
    }

private:
    HostStatusCode m_code = HostStatusCode::Ok;
    std::int32_t m_rawHostFxrResult = 0;
    std::string m_message;
};

}
