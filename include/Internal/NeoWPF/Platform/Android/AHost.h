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

#include <NeoWPF/Feedback/Result.h>
#include <NeoWPF/Platform/Android/AHostLifecycle.h>

#include <android/native_window.h>
#include <jni.h>

#include <deque>
#include <filesystem>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <unordered_set>

namespace NeoWPF::Platform::Android {

class AHost final {
public:
    AHost(
        jlong handle,
        JavaVM* javaVm,
        jobject activity,
        jclass bridgeClass,
        jmethodID finishActivityMethod,
        std::filesystem::path applicationDataDirectory,
        NeoWPF::Result<std::optional<std::string>> dataUri,
        int densityDpi);
    ~AHost();

    bool Start() noexcept;
    /*
        @summary
        Queues a Java-owned Android surface lease for the application.

        @param environment
        JNI environment for the current callback.

        @param surfaceLeaseId
        Java surface lease identifier.

        @param surface
        Java Surface object.

        @param width
        Surface width in pixels.

        @param height
        Surface height in pixels.

        @returns
        True when the native window reference was queued.

        @internal
    */
    bool SurfaceChanged(JNIEnv* environment, jlong surfaceLeaseId, jobject surface,
                        int width, int height) noexcept;
    /*
        @summary
        Queues retirement of the specified Java-owned surface lease.

        @param surfaceLeaseId
        Java surface lease identifier.

        @returns
        True when the retirement event was queued.

        @internal
    */
    bool SurfaceDestroyed(jlong surfaceLeaseId) noexcept;
    /*
        @summary
        Acknowledges release of a Java-owned surface lease.

        @param surfaceLeaseId
        Java surface lease identifier.

        @returns
        True when the lease was outstanding for this host.

        @internal
    */
    bool SurfaceLeaseReleased(jlong surfaceLeaseId) noexcept;
    void DensityChanged(int densityDpi) noexcept;
    bool Destroy(JNIEnv* environment) noexcept;
    /*
        @summary
        Reaps the application thread and finalizes host retirement.

        @internal
    */
    void ReapApplication() noexcept;

    jlong Handle() const noexcept;
    AHostLifecycle& Lifecycle() noexcept;

private:
    friend jlong CreateAHost(
        JNIEnv* environment,
        jclass bridgeClass,
        jobject activity,
        std::filesystem::path applicationDataDirectory,
        NeoWPF::Result<std::optional<std::string>> dataUri,
        int densityDpi) noexcept;
    friend void FinalizeAHost(jlong handle) noexcept;

    void RunApplication() noexcept;
    void RequestFinishActivity() noexcept;
    void ReleaseJavaReferences(JNIEnv* environment) noexcept;
    /*
        @summary
        Releases buffered host resources after a queued start fails.

        @returns
        True when every accepted lease release was queued.

        @internal
    */
    bool FailPendingStart() noexcept;

    enum class PendingEventType {
        SurfaceAvailable,
        SurfaceDestroyed,
        SurfaceResized,
        DensityChanged,
    };

    struct PendingEvent final {
        PendingEventType type;
        ANativeWindow* nativeWindow = nullptr;
        jlong surfaceLeaseId = 0;
        unsigned int width = 0;
        unsigned int height = 0;
        int densityDpi = 0;
    };

    /*
        @summary
        Queues host work until its process-wide platform is available.

        @param event
        Pending lifecycle or surface event.

        @returns
        True when the event was queued or applied.

        @internal
    */
    bool QueueEvent(PendingEvent event) noexcept;
    /*
        @summary
        Queues host work while the startup lock is held.

        @param event
        Pending lifecycle or surface event.

        @returns
        True when the platform or pending queue accepted the event.

        @internal
    */
    bool QueueEventLocked(PendingEvent event) noexcept;
    /*
        @summary
        Queues surface retirement or its process-level release command.

        @param surfaceLeaseId
        Java surface lease identifier.

        @returns
        True when a release path was queued.

        @internal
    */
    bool QueueSurfaceRetirementLocked(jlong surfaceLeaseId) noexcept;
    /*
        @summary
        Applies a pending event to the registered Android platform.

        @param event
        Pending lifecycle or surface event.

        @returns
        True when the platform accepted the event.

        @internal
    */
    bool ApplyEvent(const PendingEvent& event) noexcept;

    const jlong m_handle;
    JavaVM* const m_javaVm;
    jobject m_activity;
    jclass m_bridgeClass;
    jmethodID const m_finishActivityMethod;
    std::filesystem::path m_applicationDataDirectory;
    NeoWPF::Result<std::optional<std::string>> m_dataUri;
    const int m_initialDensityDpi;
    AHostLifecycle m_lifecycle;
    std::thread m_applicationThread;
    std::mutex m_startMutex;
    std::deque<PendingEvent> m_pendingEvents;
    bool m_started = false;
    bool m_startFailed = false;
    bool m_startFailureHandled = false;
    bool m_javaReferencesReleased = false;
    std::mutex m_surfaceLeasesMutex;
    std::unordered_set<jlong> m_surfaceLeases;
    std::unordered_set<jlong> m_surfaceAvailableLeases;
    std::unordered_set<jlong> m_surfaceRetirementsQueued;
    std::unordered_set<jlong> m_surfaceReleaseRequestsQueued;
};

jlong CreateAHost(
    JNIEnv* environment,
    jclass bridgeClass,
    jobject activity,
    std::filesystem::path applicationDataDirectory,
    NeoWPF::Result<std::optional<std::string>> dataUri,
    int densityDpi) noexcept;

std::shared_ptr<AHost> FindAHost(jlong handle) noexcept;

bool DestroyAHost(
    jlong handle,
    JNIEnv* environment) noexcept;

/*
    @summary
    Finishes host retirement in the process registry.

    @param handle
    Host handle being finalized.

    @internal
*/
void FinalizeAHost(jlong handle) noexcept;

}
