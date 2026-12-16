/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/Platform/Android/AHost.h>

#include <NeoWPF/Diagnostics/Logger.h>
#include <NeoWPF/Platform/Android/AEnvironment.h>
#include <NeoWPF/Platform/Android/APlatform.h>
#include <NeoWPF/Platform/PlatformRegistry.h>

#include <android/native_window_jni.h>

#include <exception>
#include <mutex>
#include <utility>

namespace NeoWPF::Platform::Android {
namespace {

AWindowing* CurrentAndroidWindowing() noexcept
{
    auto* const platform =
        dynamic_cast<APlatform*>(NeoWPF::Platform::CurrentPlatform());
    return platform
        ? &static_cast<AWindowing&>(platform->Windowing())
        : nullptr;
}

}

bool AHost::SurfaceChanged(
    JNIEnv* environment, jlong surfaceLeaseId, jobject surface,
    int width, int height) noexcept
{
    if (!environment || !surface || surfaceLeaseId <= 0) {
        return false;
    }

    ANativeWindow* const nativeWindow =
        ANativeWindow_fromSurface(environment, surface);
    if (!nativeWindow) {
        AClearPendingException(environment, "ANativeWindow_fromSurface");
        NeoWPF::Diagnostics::Catastrophic(
            "Android could not acquire the surface native window");
        return false;
    }

    if (width <= 0) {
        width = ANativeWindow_getWidth(nativeWindow);
    }
    if (height <= 0) {
        height = ANativeWindow_getHeight(nativeWindow);
    }

    std::unique_lock<std::mutex> startLock(m_startMutex);
    if (m_startFailed) {
        ANativeWindow_release(nativeWindow);
        return false;
    }

    bool insertedLease = false;
    bool retiringLease = false;
    bool releaseAlreadyQueued = false;
    try {
        std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
        retiringLease =
            m_surfaceRetirementsQueued.contains(surfaceLeaseId);
        releaseAlreadyQueued =
            m_surfaceReleaseRequestsQueued.contains(surfaceLeaseId);
        if (!retiringLease) {
            insertedLease =
                m_surfaceLeases.insert(surfaceLeaseId).second;
        }
        if (!retiringLease && insertedLease) {
            if (!m_lifecycle.TrackSurfaceLease()) {
                m_surfaceLeases.erase(surfaceLeaseId);
                ANativeWindow_release(nativeWindow);
                NeoWPF::Diagnostics::Catastrophic(
                    "Android surface lease retirement tracking overflowed");
                return false;
            }
            m_surfaceAvailableLeases.insert(surfaceLeaseId);
        }
    } catch (const std::exception& exception) {
        ANativeWindow_release(nativeWindow);
        if (insertedLease) {
            std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
            m_surfaceLeases.erase(surfaceLeaseId);
            m_surfaceAvailableLeases.erase(surfaceLeaseId);
            if (!m_lifecycle.AcknowledgeSurfaceLease()) {
                NeoWPF::Diagnostics::Catastrophic(
                    "Android surface lease retirement tracking was inconsistent");
            }
        }
        NeoWPF::Diagnostics::Catastrophic(
            "Android surface lease tracking failed: %s", exception.what());
        return false;
    } catch (...) {
        ANativeWindow_release(nativeWindow);
        if (insertedLease) {
            std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
            m_surfaceLeases.erase(surfaceLeaseId);
            m_surfaceAvailableLeases.erase(surfaceLeaseId);
            if (!m_lifecycle.AcknowledgeSurfaceLease()) {
                NeoWPF::Diagnostics::Catastrophic(
                    "Android surface lease retirement tracking was inconsistent");
            }
        }
        NeoWPF::Diagnostics::Catastrophic(
            "Android surface lease tracking failed");
        return false;
    }

    if (retiringLease) {
        ANativeWindow_release(nativeWindow);
        return releaseAlreadyQueued ||
            QueueSurfaceRetirementLocked(surfaceLeaseId);
    }

    PendingEvent event;
    event.surfaceLeaseId = surfaceLeaseId;
    event.width = width > 0 ? static_cast<unsigned int>(width) : 0u;
    event.height = height > 0 ? static_cast<unsigned int>(height) : 0u;
    if (insertedLease) {
        event.type = PendingEventType::SurfaceAvailable;
        event.nativeWindow = nativeWindow;
    } else {
        ANativeWindow_release(nativeWindow);
        event.type = PendingEventType::SurfaceResized;
    }

    if (QueueEventLocked(std::move(event))) {
        return true;
    }
    if (!insertedLease) {
        return false;
    }

    try {
        {
            std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
            m_surfaceRetirementsQueued.insert(surfaceLeaseId);
            m_surfaceAvailableLeases.erase(surfaceLeaseId);
        }
    } catch (const std::exception& exception) {
        NeoWPF::Diagnostics::Catastrophic(
            "Android surface retirement tracking failed: %s",
            exception.what());
        std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
        m_surfaceLeases.erase(surfaceLeaseId);
        m_surfaceAvailableLeases.erase(surfaceLeaseId);
        if (!m_lifecycle.AcknowledgeSurfaceLease()) {
            NeoWPF::Diagnostics::Catastrophic(
                "Android surface lease retirement tracking was inconsistent");
        }
        return false;
    } catch (...) {
        NeoWPF::Diagnostics::Catastrophic(
            "Android surface retirement tracking failed");
        std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
        m_surfaceLeases.erase(surfaceLeaseId);
        m_surfaceAvailableLeases.erase(surfaceLeaseId);
        if (!m_lifecycle.AcknowledgeSurfaceLease()) {
            NeoWPF::Diagnostics::Catastrophic(
                "Android surface lease retirement tracking was inconsistent");
        }
        return false;
    }

    if (QueueSurfaceRetirementLocked(surfaceLeaseId)) {
        return true;
    }

    bool removedLease = false;
    {
        std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
        removedLease = m_surfaceLeases.erase(surfaceLeaseId) != 0;
        m_surfaceAvailableLeases.erase(surfaceLeaseId);
    }
    if (removedLease && !m_lifecycle.AcknowledgeSurfaceLease()) {
        NeoWPF::Diagnostics::Catastrophic(
            "Android surface lease retirement tracking was inconsistent");
    }
    return false;
}

bool AHost::QueueEvent(PendingEvent event) noexcept
{
    std::lock_guard<std::mutex> lock(m_startMutex);
    return QueueEventLocked(std::move(event));
}

bool AHost::QueueEventLocked(PendingEvent event) noexcept
{
    if (m_startFailed) {
        if (event.type == PendingEventType::SurfaceAvailable &&
            event.nativeWindow) {
            ANativeWindow_release(event.nativeWindow);
        }
        return false;
    }

    if (event.type == PendingEventType::SurfaceAvailable ||
        event.type == PendingEventType::SurfaceResized) {
        std::lock_guard<std::mutex> leaseLock(m_surfaceLeasesMutex);
        if (m_surfaceRetirementsQueued.contains(event.surfaceLeaseId)) {
            if (event.type == PendingEventType::SurfaceAvailable &&
                event.nativeWindow) {
                ANativeWindow_release(event.nativeWindow);
            }
            return true;
        }
    }

    if (m_started) {
        return ApplyEvent(event);
    }

    ANativeWindow* const nativeWindow = event.nativeWindow;
    const bool ownsNativeWindow =
        event.type == PendingEventType::SurfaceAvailable && nativeWindow;
    try {
        m_pendingEvents.push_back(std::move(event));
        return true;
    } catch (const std::exception& exception) {
        if (ownsNativeWindow) {
            ANativeWindow_release(nativeWindow);
        }
        NeoWPF::Diagnostics::Catastrophic(
            "Android pending host event enqueue failed: %s", exception.what());
    } catch (...) {
        if (ownsNativeWindow) {
            ANativeWindow_release(nativeWindow);
        }
        NeoWPF::Diagnostics::Catastrophic(
            "Android pending host event enqueue failed");
    }
    return false;
}

bool AHost::ApplyEvent(const PendingEvent& event) noexcept
{
    auto* const windowing = CurrentAndroidWindowing();
    if (!windowing) {
        if (event.type == PendingEventType::SurfaceAvailable &&
            event.nativeWindow) {
            ANativeWindow_release(event.nativeWindow);
        }
        return false;
    }

    switch (event.type) {
    case PendingEventType::SurfaceAvailable:
        return windowing->QueueSurfaceAvailable(
            event.nativeWindow,
            m_handle,
            static_cast<std::uint64_t>(event.surfaceLeaseId),
            event.width,
            event.height);
    case PendingEventType::SurfaceDestroyed:
        return windowing->QueueSurfaceDestroyed(
            static_cast<std::uint64_t>(event.surfaceLeaseId));
    case PendingEventType::SurfaceResized:
        return windowing->QueueSurfaceResized(
            static_cast<std::uint64_t>(event.surfaceLeaseId),
            event.width,
            event.height);
    case PendingEventType::DensityChanged:
        return windowing->SetDensityDpi(event.densityDpi);
    }
    return false;
}

bool AHost::SurfaceDestroyed(jlong surfaceLeaseId) noexcept
{
    if (surfaceLeaseId <= 0) {
        NeoWPF::Diagnostics::LogWarn(
            "Rejected Android surface-destroy callback with invalid lease %lld",
            static_cast<long long>(surfaceLeaseId));
        return false;
    }

    std::unique_lock<std::mutex> startLock(m_startMutex);
    if (m_startFailed) {
        return false;
    }

    bool releaseAlreadyQueued = false;
    bool trackedLeaseAdded = false;
    try {
        std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
        const bool hasSurfaceLease =
            m_surfaceLeases.contains(surfaceLeaseId);
        releaseAlreadyQueued =
            m_surfaceReleaseRequestsQueued.contains(surfaceLeaseId);
        if (!hasSurfaceLease) {
            if (!m_surfaceLeases.insert(surfaceLeaseId).second) {
                return false;
            }
            if (!m_lifecycle.TrackSurfaceLease()) {
                m_surfaceLeases.erase(surfaceLeaseId);
                NeoWPF::Diagnostics::Catastrophic(
                    "Android surface lease retirement tracking overflowed");
                return false;
            }
            trackedLeaseAdded = true;
        }
        m_surfaceRetirementsQueued.insert(surfaceLeaseId);
    } catch (const std::exception& exception) {
        if (trackedLeaseAdded) {
            std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
            m_surfaceLeases.erase(surfaceLeaseId);
            if (!m_lifecycle.AcknowledgeSurfaceLease()) {
                NeoWPF::Diagnostics::Catastrophic(
                    "Android surface lease retirement tracking was inconsistent");
            }
        }
        NeoWPF::Diagnostics::Catastrophic(
            "Android surface retirement tracking failed: %s",
            exception.what());
        return false;
    } catch (...) {
        if (trackedLeaseAdded) {
            std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
            m_surfaceLeases.erase(surfaceLeaseId);
            if (!m_lifecycle.AcknowledgeSurfaceLease()) {
                NeoWPF::Diagnostics::Catastrophic(
                    "Android surface lease retirement tracking was inconsistent");
            }
        }
        NeoWPF::Diagnostics::Catastrophic(
            "Android surface retirement tracking failed");
        return false;
    }

    if (releaseAlreadyQueued) {
        return true;
    }

    bool hasAvailableSurface = false;
    {
        std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
        hasAvailableSurface =
            m_surfaceAvailableLeases.contains(surfaceLeaseId);
        try {
            m_surfaceReleaseRequestsQueued.insert(surfaceLeaseId);
        } catch (const std::exception& exception) {
            NeoWPF::Diagnostics::Catastrophic(
                "Android surface release tracking failed: %s",
                exception.what());
            return false;
        } catch (...) {
            NeoWPF::Diagnostics::Catastrophic(
                "Android surface release tracking failed");
            return false;
        }
    }

    if (!hasAvailableSurface || !m_started) {
        if (!m_started && hasAvailableSurface) {
            for (auto event = m_pendingEvents.begin();
                 event != m_pendingEvents.end();) {
                if (event->surfaceLeaseId != surfaceLeaseId) {
                    ++event;
                    continue;
                }
                if (event->type == PendingEventType::SurfaceAvailable &&
                    event->nativeWindow) {
                    ANativeWindow_release(event->nativeWindow);
                }
                event = m_pendingEvents.erase(event);
            }
        }

        if (AQueueSurfaceLeaseRelease(m_handle, surfaceLeaseId)) {
            return true;
        }
        std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
        m_surfaceReleaseRequestsQueued.erase(surfaceLeaseId);
        return false;
    }

    PendingEvent event;
    event.type = PendingEventType::SurfaceDestroyed;
    event.surfaceLeaseId = surfaceLeaseId;
    if (QueueEventLocked(std::move(event))) {
        return true;
    }

    std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
    m_surfaceReleaseRequestsQueued.erase(surfaceLeaseId);
    return false;
}

bool AHost::QueueSurfaceRetirementLocked(
    jlong surfaceLeaseId) noexcept
{
    bool hasSurfaceLease = false;
    bool releaseAlreadyQueued = false;
    bool hasAvailableSurface = false;
    {
        std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
        hasSurfaceLease = m_surfaceLeases.contains(surfaceLeaseId);
        releaseAlreadyQueued =
            m_surfaceReleaseRequestsQueued.contains(surfaceLeaseId);
        hasAvailableSurface =
            m_surfaceAvailableLeases.contains(surfaceLeaseId);
    }
    if (!hasSurfaceLease || releaseAlreadyQueued) {
        return releaseAlreadyQueued;
    }

    try {
        std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
        if (!m_surfaceLeases.contains(surfaceLeaseId)) {
            return false;
        }
        m_surfaceReleaseRequestsQueued.insert(surfaceLeaseId);
    } catch (const std::exception& exception) {
        NeoWPF::Diagnostics::Catastrophic(
            "Android surface release tracking failed: %s",
            exception.what());
        return false;
    } catch (...) {
        NeoWPF::Diagnostics::Catastrophic(
            "Android surface release tracking failed");
        return false;
    }

    bool queued = false;
    if (!hasAvailableSurface || !m_started) {
        if (!m_started && hasAvailableSurface) {
            for (auto event = m_pendingEvents.begin();
                 event != m_pendingEvents.end();) {
                if (event->surfaceLeaseId != surfaceLeaseId) {
                    ++event;
                    continue;
                }
                if (event->type == PendingEventType::SurfaceAvailable &&
                    event->nativeWindow) {
                    ANativeWindow_release(event->nativeWindow);
                }
                event = m_pendingEvents.erase(event);
            }
        }
        queued = AQueueSurfaceLeaseRelease(m_handle, surfaceLeaseId);
    } else {
        PendingEvent event;
        event.type = PendingEventType::SurfaceDestroyed;
        event.surfaceLeaseId = surfaceLeaseId;
        queued = QueueEventLocked(std::move(event));
    }

    if (!queued) {
        std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
        m_surfaceReleaseRequestsQueued.erase(surfaceLeaseId);
    }
    return queued;
}

bool AHost::SurfaceLeaseReleased(jlong surfaceLeaseId) noexcept
{
    if (surfaceLeaseId <= 0) {
        return false;
    }

    bool removedLease = false;
    {
        std::lock_guard<std::mutex> lock(m_surfaceLeasesMutex);
        removedLease = m_surfaceLeases.erase(surfaceLeaseId) != 0;
        m_surfaceAvailableLeases.erase(surfaceLeaseId);
        m_surfaceReleaseRequestsQueued.erase(surfaceLeaseId);
    }
    if (!removedLease) {
        return false;
    }
    if (!m_lifecycle.AcknowledgeSurfaceLease()) {
        NeoWPF::Diagnostics::Catastrophic(
            "Android surface lease retirement tracking was inconsistent");
        return false;
    }
    return true;
}

void AHost::DensityChanged(int densityDpi) noexcept
{
    PendingEvent event;
    event.type = PendingEventType::DensityChanged;
    event.densityDpi = densityDpi;
    if (!QueueEvent(std::move(event))) {
        NeoWPF::Diagnostics::Catastrophic(
            "Android reported an invalid display density");
    }
}

}
