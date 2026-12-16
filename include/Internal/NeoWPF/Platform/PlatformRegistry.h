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

#include <NeoWPF/Contracts/IPlatform.h>

namespace NeoWPF::Platform {

void RegisterPlatform(std::unique_ptr<NeoWPF::Contracts::IPlatform> platform);
std::unique_ptr<NeoWPF::Contracts::IPlatform> CreateDefaultPlatform();
NeoWPF::Contracts::IPlatform* CurrentPlatform() noexcept;
bool HasPlatform() noexcept;
[[noreturn]] void ExitForMissingPlatform();
[[noreturn]] void ExitForUninitializedApplication();

}