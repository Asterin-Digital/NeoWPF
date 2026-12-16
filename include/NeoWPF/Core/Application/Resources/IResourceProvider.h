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

#include <cstddef>
#include <memory>

#include <NeoWPF/Core/Application/Resources/ResourceKey.h>

namespace NeoWPF {

enum class ResourceType {
    Image,
    Font,
    Xaml,
    Raw
};

struct ResourceBlob {
    const unsigned char* Data = nullptr;
    size_t Size = 0;
    ResourceType Type = ResourceType::Raw;
    std::shared_ptr<const void> Owner;
};

class IResourceProvider {
public:
    virtual ~IResourceProvider() = default;
    virtual bool TryGet(const ResourceKey& key, ResourceBlob& outBlob) = 0;
};

}
