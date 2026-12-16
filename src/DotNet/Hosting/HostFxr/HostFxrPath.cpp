/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/DotNet/Hosting/HostFxr/HostFxrPath.h>

#include <filesystem>

namespace NeoWPF::DotNet::Hosting::HostFxr {

HostStatus ResolveStatus(const HostOptions& options)
{
    const auto path = ResolvePath(options);
    if (!path.empty() && std::filesystem::exists(path))
        return HostStatus(HostStatusCode::Ok);

    return HostStatus(HostStatusCode::RuntimeNotFound)
        .SetMessage("No hostfxr runtime path was found.")
        .SetHint("Provide hostfxrPath or dotnetRoot.");
}

}
