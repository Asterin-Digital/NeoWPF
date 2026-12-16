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

#include <NeoWPF/DotNet/Hosting/HostStatus.h>

#include <filesystem>
#include <functional>
#include <string>

namespace NeoWPF::DotNet::Hosting {

struct HostOptions {
    std::filesystem::path hostfxrPath;
    std::filesystem::path dotnetRoot;
    std::filesystem::path bridgeDirectory;
    std::function<void(std::uint32_t, const std::string&, const std::string&)> log;
};

class Host;

}
