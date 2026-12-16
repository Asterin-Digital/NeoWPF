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

#include <NeoWPF/DotNet/Hosting/HostOptions.h>
#include <NeoWPF/DotNet/Hosting/HostFxr/HostFxrLibrary.h>
#include <NeoWPF/DotNet/Hosting/HostSession.h>
#include <NeoWPF/DotNet/Abi/NwBridgeApi.h>

#include <filesystem>
#include <functional>
#include <string>

namespace NeoWPF::DotNet::Hosting {

class Host {
public:
    HostStatus Start(const HostOptions& options = {});
    bool Stop();

    const HostSession& GetSession() const noexcept;

    static std::filesystem::path ResolveHostFxrPath(const HostOptions& options);
    static HostStatus ResolveHostFxrPathStatus(const HostOptions& options);
    static std::filesystem::path ResolveManagedBridgeDirectory(
        const std::filesystem::path& executableDirectory,
        const std::filesystem::path& bridgeDirectory = {});

private:
    HostSession m_session;
    HostFxr::HostFxrLibrary m_hostFxrLibrary;
    void* m_runtimeDelegate = nullptr;
    std::function<void(std::uint32_t, const std::string&, const std::string&)> m_log;
};

}
