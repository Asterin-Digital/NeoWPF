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

#include <cassert>
#include <thread>

namespace NeoWPF::Core::Threading {

/*
    @summary
    Identifies the registered role of the current thread.

    @internal
*/
enum class ThreadKind {
    /*
        @summary
        The current thread has no registered role.

        @internal
    */
    Unknown,

    /*
        @summary
        The current thread is registered as the application thread.

        @internal
    */
    Main,

    /*
        @summary
        The current thread is registered as the render thread.

        @internal
    */
    Render,
};

/*
    @summary
    Represents a thread identifier used by thread-affinity registration.

    @internal
*/
using ThreadId = std::thread::id;

/*
    @summary
    Registers and queries the application and render thread identities.

    @internal
*/
class ThreadAffinity {
public:
    /*
        @summary
        Returns the identifier of the calling thread.

        @returns
        The current thread identifier.

        @internal
    */
    static ThreadId GetCurrentThreadId() noexcept;

    /*
        @summary
        Returns the registered role of the calling thread.

        @returns
        The thread role, or Unknown if the caller is not registered.

        @internal
    */
    static ThreadKind GetCurrentThreadKind() noexcept;

    /*
        @summary
        Registers the calling thread as the application thread.

        @internal
    */
    static void RegisterMainThread() noexcept;

    /*
        @summary
        Registers the calling thread as the render thread.

        @internal
    */
    static void RegisterRenderThread() noexcept;

    /*
        @summary
        Clears the application-thread registration.

        @internal
    */
    static void ClearMainThread() noexcept;

    /*
        @summary
        Clears the render-thread registration.

        @internal
    */
    static void ClearRenderThread() noexcept;

    /*
        @summary
        Returns whether the caller is the registered application thread.

        @returns
        True when the caller is registered as the application thread.

        @internal
    */
    static bool IsMainThread() noexcept;

    /*
        @summary
        Returns whether an application thread has been registered.

        @returns
        True when an application-thread identifier is registered.

        @internal
    */
    static bool IsMainThreadRegistered() noexcept;

    /*
        @summary
        Returns whether the caller is the registered render thread.

        @returns
        True when the caller is registered as the render thread.

        @internal
    */
    static bool IsRenderThread() noexcept;

    /*
        @summary
        Returns whether a render thread has been registered.

        @returns
        True when a render-thread identifier is registered.

        @internal
    */
    static bool IsRenderThreadRegistered() noexcept;
};

}

/*
    @summary
    Asserts that the caller is allowed to perform application-thread work.

    @details
    The check applies after application-thread registration and rejects the registered render thread. It is disabled when NDEBUG is defined.

    @internal
*/
#define NEOWPF_ASSERT_APPLICATION_THREAD() \
    do { \
        assert((!::NeoWPF::Core::Threading::ThreadAffinity::IsMainThreadRegistered() || \
                ::NeoWPF::Core::Threading::ThreadAffinity::IsMainThread()) && \
               !::NeoWPF::Core::Threading::ThreadAffinity::IsRenderThread() && \
               "This operation must run on the application thread"); \
    } while (false)

/*
    @summary
    Asserts that the caller is allowed to perform render-thread work.

    @details
    The check applies after render-thread registration. It is disabled when NDEBUG is defined.

    @internal
*/
#define NEOWPF_ASSERT_RENDER_THREAD() \
    do { \
        assert((!::NeoWPF::Core::Threading::ThreadAffinity::IsRenderThreadRegistered() || \
                ::NeoWPF::Core::Threading::ThreadAffinity::IsRenderThread()) && \
               "This operation must run on the render thread"); \
    } while (false)

/*
    @summary
    Asserts that the caller is not the registered render thread.

    @details
    The check is disabled when NDEBUG is defined.

    @internal
*/
#define NEOWPF_ASSERT_NOT_RENDER_THREAD() \
    do { \
        assert(!::NeoWPF::Core::Threading::ThreadAffinity::IsRenderThread() && \
               "This operation must not run on the render thread"); \
    } while (false)
