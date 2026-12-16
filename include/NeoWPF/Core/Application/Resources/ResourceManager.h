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
#include <mutex>
#include <unordered_map>
#include <vector>

#include <NeoWPF/UI/Core/Media/BitmapSource.h>
#include <NeoWPF/Core/Application/Resources/IResourceProvider.h>

struct IDWriteFontFace;

namespace NeoWPF {

class ResourceManager {
public:
    static ResourceManager& Instance();

    void RegisterProvider(std::unique_ptr<IResourceProvider> provider);
    void RegisterProviderReference(IResourceProvider& provider);
    bool TryGetBlob(const ResourceKey& key, ResourceBlob& outBlob);

    std::shared_ptr<UI::Core::Media::BitmapSource> FindImage(const ResourceKey& key);
    std::shared_ptr<IDWriteFontFace> FindFont(const ResourceKey& key);
    ResourceBlob FindRaw(const ResourceKey& key);

private:
    mutable std::mutex m_mutex;
    std::vector<std::shared_ptr<IResourceProvider>> m_providers;
    std::vector<IResourceProvider*> m_providerReferences;
};

}
