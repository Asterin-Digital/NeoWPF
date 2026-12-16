/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/DotNet/Hosting/HostFxr/ManagedBridgeLocation.h>

#include <windows.h>

#include <vector>

namespace NeoWPF::DotNet::Hosting::HostFxr {

std::filesystem::path GetExecutableDirectory()
{
    std::vector<wchar_t> buffer(512);
    while (true)
    {
        const auto length = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
        if (length == 0)
            return {};

        if (length < buffer.size())
            return std::filesystem::path(std::wstring_view(buffer.data(), length)).parent_path();

        buffer.resize(buffer.size() * 2);
    }
}

}