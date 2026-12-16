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

#include <filesystem>

namespace NeoWPF::DotNet::Hosting::HostFxr {

/*
    @summary
    Gets the directory containing the current executable.

    @returns
    The executable's parent directory, or an empty path on failure.

    @internal
*/
std::filesystem::path GetExecutableDirectory();

std::filesystem::path ResolveLocation(
    const std::filesystem::path& executableDirectory,
    const std::filesystem::path& configuredDirectory = {});

}
