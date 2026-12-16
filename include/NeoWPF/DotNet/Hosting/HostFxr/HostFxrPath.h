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

#include <filesystem>

namespace NeoWPF::DotNet::Hosting::HostFxr {

std::filesystem::path ResolvePath(const HostOptions& options);
HostStatus ResolveStatus(const HostOptions& options);

}
