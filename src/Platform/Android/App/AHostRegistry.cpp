/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/Platform/Android/AHost.h>

#include <NeoWPF/Core/Threading/BackgroundExecutor.h>
#include <NeoWPF/Diagnostics/Logger.h>
#include <NeoWPF/Platform/Android/AEnvironment.h>

#include <deque>
#include <exception>
#include <memory>
#include <mutex>
#include <utility>

namespace NeoWPF::Platform::Android {
namespace {

struct HostRegistry final {
    std::mutex mutex;
    NeoWPF::Core::Threading::BackgroundExecutor reaper{1};
    std::shared_ptr<AHost> active;
    std::deque<std::shared_ptr<AHost>> pendingStarts;
    std::shared_ptr<AHost> quarantined;
    jlong nextHandle = 1;
    bool poisoned = false;
    bool destroyInProgress = false;
};

HostRegistry& Hosts()
{
    static auto* const registry = new HostRegistry();
    return *registry;
}

}

jlong CreateAHost(
    JNIEnv* environment,
    jclass bridgeClass,
    jobject activity,
    std::filesystem::path applicationDataDirectory,
    NeoWPF::Result<std::optional<std::string>> dataUri,
    int densityDpi) noexcept
{
    if (!environment || !bridgeClass || !activity) {
        return 0;
    }

    jobject activityGlobal = environment->NewGlobalRef(activity);
    if (AClearPendingException(environment, "NewGlobalRef(Activity)") ||
        !activityGlobal) {
        return 0;
    }

    auto bridgeClassGlobal = static_cast<jclass>(
        environment->NewGlobalRef(bridgeClass));
    if (AClearPendingException(environment, "NewGlobalRef(NativeBridge)") ||
        !bridgeClassGlobal) {
        environment->DeleteGlobalRef(activityGlobal);
        return 0;
    }

    auto& registry = Hosts();
    std::lock_guard<std::mutex> lock(registry.mutex);
    if (registry.poisoned) {
        environment->DeleteGlobalRef(bridgeClassGlobal);
        environment->DeleteGlobalRef(activityGlobal);
        NeoWPF::Diagnostics::Catastrophic(
            "Android process host slot is poisoned");
        return 0;
    }

    const bool startPending = registry.active
        ? registry.destroyInProgress ||
            registry.active->Lifecycle().GetState() !=
                AHostLifecycle::State::Active
        : !registry.pendingStarts.empty();
    if (registry.active && !startPending) {
        environment->DeleteGlobalRef(bridgeClassGlobal);
        environment->DeleteGlobalRef(activityGlobal);
        NeoWPF::Diagnostics::Catastrophic(
            "Android native host is already active");
        return 0;
    }

    const jlong handle = registry.nextHandle++;
    std::shared_ptr<AHost> host;
    try {
        host = std::make_shared<AHost>(
            handle,
            AGetJavaVm(),
            activityGlobal,
            bridgeClassGlobal,
            AGetFinishActivityMethod(),
            std::move(applicationDataDirectory),
            std::move(dataUri),
            densityDpi);

        if (startPending) {
            if (!host->Lifecycle().BeginPendingStart()) {
                host->ReleaseJavaReferences(environment);
                NeoWPF::Diagnostics::Catastrophic(
                    "Android pending host could not enter its startup state");
                return 0;
            }
            registry.pendingStarts.push_back(std::move(host));
            return handle;
        }

        if (!host->Start()) {
            host->ReleaseJavaReferences(environment);
            return 0;
        }
        registry.active = std::move(host);
        return handle;
    } catch (const std::exception& exception) {
        if (host) {
            host->ReleaseJavaReferences(environment);
        } else {
            environment->DeleteGlobalRef(bridgeClassGlobal);
            environment->DeleteGlobalRef(activityGlobal);
        }
        NeoWPF::Diagnostics::Catastrophic(
            "Failed to allocate Android host: %s", exception.what());
    } catch (...) {
        if (host) {
            host->ReleaseJavaReferences(environment);
        } else {
            environment->DeleteGlobalRef(bridgeClassGlobal);
            environment->DeleteGlobalRef(activityGlobal);
        }
        NeoWPF::Diagnostics::Catastrophic(
            "Failed to allocate Android host");
    }
    return 0;
}

std::shared_ptr<AHost> FindAHost(jlong handle) noexcept
{
    auto& registry = Hosts();
    std::lock_guard<std::mutex> lock(registry.mutex);
    if (registry.active && registry.active->Handle() == handle) {
        return registry.active;
    }
    for (const auto& pendingHost : registry.pendingStarts) {
        if (pendingHost->Handle() == handle) {
            return pendingHost;
        }
    }
    return {};
}

bool DestroyAHost(
    jlong handle,
    JNIEnv* environment) noexcept
{
    auto& registry = Hosts();
    std::shared_ptr<AHost> host;
    {
        std::lock_guard<std::mutex> lock(registry.mutex);
        if (registry.active && registry.active->Handle() == handle) {
            if (registry.destroyInProgress) {
                return false;
            }
            registry.destroyInProgress = true;
            host = registry.active;
        } else {
            auto pending = registry.pendingStarts.begin();
            while (pending != registry.pendingStarts.end() &&
                   (*pending)->Handle() != handle) {
                ++pending;
            }
            if (pending == registry.pendingStarts.end() ||
                (*pending)->Lifecycle().IsDestroying() ||
                !(*pending)->Destroy(environment)) {
                return false;
            }
            host = *pending;
            if (!registry.reaper.Post([host] {
                    host->ReapApplication();
                })) {
                host->Lifecycle().CancelDestroy();
                return false;
            }
            return true;
        }
    }

    const bool destroyed = host->Destroy(environment);
    if (destroyed) {
        if (!registry.reaper.Post([host] {
                host->ReapApplication();
            })) {
            std::lock_guard<std::mutex> lock(registry.mutex);
            registry.destroyInProgress = false;
            host->Lifecycle().CancelDestroy();
            return false;
        }

    } else {
        std::lock_guard<std::mutex> lock(registry.mutex);
        registry.destroyInProgress = false;
    }
    return destroyed;
}

void FinalizeAHost(jlong handle) noexcept
{
    auto& registry = Hosts();
    std::shared_ptr<AHost> pendingHost;
    {
        std::lock_guard<std::mutex> lock(registry.mutex);
        if (registry.active && registry.active->Handle() == handle) {
            registry.active.reset();
            registry.destroyInProgress = false;
        } else {
            auto retiring = registry.pendingStarts.begin();
            while (retiring != registry.pendingStarts.end() &&
                   (*retiring)->Handle() != handle) {
                ++retiring;
            }
            if (retiring == registry.pendingStarts.end()) {
                return;
            }
            registry.pendingStarts.erase(retiring);
        }

        if (!registry.active && !registry.poisoned) {
            auto nextPending = registry.pendingStarts.begin();
            while (nextPending != registry.pendingStarts.end() &&
                   (*nextPending)->Lifecycle().GetState() !=
                       AHostLifecycle::State::PendingStart) {
                ++nextPending;
            }
            if (nextPending != registry.pendingStarts.end()) {
                pendingHost = std::move(*nextPending);
                registry.pendingStarts.erase(nextPending);
                registry.active = pendingHost;
            }
        }
    }

    if (pendingHost && !pendingHost->Start() &&
        !pendingHost->Lifecycle().IsDestroying()) {
        const bool releasesQueued = pendingHost->FailPendingStart();
        if (!releasesQueued) {
            std::lock_guard<std::mutex> lock(registry.mutex);
            registry.poisoned = true;
        }
    }
}

}
