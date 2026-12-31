/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/Platform/Android/AHost.h>

#include <NeoWPF/Diagnostics/Logger.h>
#include <NeoWPF/Platform/Android/AEnvironment.h>
#include <NeoWPF/Platform/Android/AHostCoordinator.h>

#include <atomic>
#include <exception>
#include <limits>
#include <memory>
#include <utility>

namespace NeoWPF::Platform::Android {
namespace {

std::atomic<jlong> s_nextHandle{1};

jlong NextHostHandle() noexcept
{
    jlong handle = s_nextHandle.load(std::memory_order_relaxed);
    while (handle > 0 &&
           handle < std::numeric_limits<jlong>::max()) {
        if (s_nextHandle.compare_exchange_weak(
                handle, handle + 1,
                std::memory_order_relaxed,
                std::memory_order_relaxed)) {
            return handle;
        }
    }
    return 0;
}

}

jlong CreateAHost(
    JNIEnv* environment,
    jobject activity,
    std::filesystem::path applicationDataDirectory,
    NeoWPF::Result<std::optional<std::string>> dataUri,
    int densityDpi) noexcept
{
    if (!environment || !activity) {
        return 0;
    }

    jobject activityReference = environment->NewGlobalRef(activity);
    if (AClearPendingException(environment, "NewGlobalRef(Activity)") ||
        !activityReference) {
        return 0;
    }

    const jlong handle = NextHostHandle();
    if (handle == 0) {
        environment->DeleteGlobalRef(activityReference);
        NeoWPF::Diagnostics::Catastrophic(
            "Android host identifier space is exhausted");
        return 0;
    }

    try {
        auto host = std::make_shared<AHost>(
            handle,
            std::move(applicationDataDirectory),
            std::move(dataUri),
            densityDpi);
        if (!host->Lifecycle().BeginPendingStart()) {
            environment->DeleteGlobalRef(activityReference);
            NeoWPF::Diagnostics::Catastrophic(
                "Android host could not enter its pending-start state");
            return 0;
        }

        // the coordinator takes this Activity ref and starts the host when the process slot is free
        if (!AGetHostCoordinator().RegisterHost(host, activityReference)) {
            environment->DeleteGlobalRef(activityReference);
            NeoWPF::Diagnostics::Catastrophic(
                "Android host could not join the process retirement coordinator");
            return 0;
        }
        return handle;
    } catch (const std::exception& exception) {
        environment->DeleteGlobalRef(activityReference);
        NeoWPF::Diagnostics::Catastrophic(
            "Failed to allocate Android host: %s", exception.what());
    } catch (...) {
        environment->DeleteGlobalRef(activityReference);
        NeoWPF::Diagnostics::Catastrophic(
            "Failed to allocate Android host");
    }
    return 0;
}

std::shared_ptr<AHost> FindAHost(jlong handle) noexcept
{
    return AGetHostCoordinator().FindHost(handle);
}

bool DestroyAHost(jlong handle) noexcept
{
    return AGetHostCoordinator().RetireHost(handle);
}

}
