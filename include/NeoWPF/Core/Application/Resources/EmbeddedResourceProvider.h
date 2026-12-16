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

#include <mutex>
#include <unordered_map>
#include <utility>

#include <NeoWPF/Core/Application/Resources/IResourceProvider.h>

namespace NeoWPF {

class EmbeddedResourceProvider final : public IResourceProvider {
public:
    static EmbeddedResourceProvider& Instance();

    void Register(const ResourceKey& key, ResourceType type, const unsigned char* data, size_t size);
    void Unregister(const ResourceKey& key);
    void Clear();

    bool TryGet(const ResourceKey& key, ResourceBlob& outBlob) override;

private:
    mutable std::mutex m_mutex;
    std::unordered_map<uint64_t, ResourceBlob> m_blobs;
};

}
