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

#include <jni.h>

#include <cstdint>

namespace NeoWPF::Platform::Android {

class AEnvironment final {
public:
    explicit AEnvironment(JavaVM* javaVm) noexcept;
    ~AEnvironment();

    AEnvironment(const AEnvironment&) = delete;
    AEnvironment& operator=(const AEnvironment&) = delete;

    JNIEnv* Get() const noexcept;

private:
    JavaVM* m_javaVm = nullptr;
    JNIEnv* m_environment = nullptr;
    bool m_attachedByThisScope = false;
};

void ASetJavaVm(JavaVM* javaVm) noexcept;
JavaVM* AGetJavaVm() noexcept;
jmethodID AGetFinishActivityMethod() noexcept;
void ASetFinishActivityMethod(jmethodID method) noexcept;
/*
    @summary
    Returns the process-owned NativeBridge class reference.

    @returns
    The retained bridge class, or null before JNI initialization.

    @internal
*/
jclass AGetBridgeClass() noexcept;
/*
    @summary
    Starts the process channel for Java surface-release commands.

    @param environment
    JNI environment used to retain the bridge class.

    @param bridgeClass
    NativeBridge class.

    @param releaseSurfaceLeaseMethod
    Static Java method that accepts a host and lease identifier.

    @returns
    True when the command channel started.

    @internal
*/
bool AStartJniCommandQueue(
    JNIEnv* environment,
    jclass bridgeClass,
    jmethodID releaseSurfaceLeaseMethod) noexcept;
/*
    @summary
    Queues a Java-owned surface lease for main-thread release.

    @param hostId
    Process host identifier.

    @param surfaceLeaseId
    Java surface lease identifier.

    @returns
    True when the command was queued.

    @internal
*/
bool AQueueSurfaceLeaseRelease(
    std::int64_t hostId,
    std::uint64_t surfaceLeaseId) noexcept;
/*
    @summary
    Drains and stops the process JNI command channel.

    @param environment
    JNI environment used to release the bridge class reference.

    @internal
*/
void AStopJniCommandQueue(JNIEnv* environment) noexcept;
bool AClearPendingException(JNIEnv* environment, const char* operation) noexcept;

}
