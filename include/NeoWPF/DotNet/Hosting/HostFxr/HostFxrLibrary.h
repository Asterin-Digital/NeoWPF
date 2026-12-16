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

#include <NeoWPF/DotNet/Hosting/HostOptions.h>

#include <filesystem>

namespace NeoWPF::DotNet::Hosting::HostFxr {

class HostFxrLibrary final {
public:
    /*
        @summary
        Loads hostfxr for the process lifetime.

        @param path
        Absolute path to the hostfxr dynamic library.

        @returns
        Status describing whether the library loaded successfully.

        @internal
    */
    HostStatus Load(const std::filesystem::path& path);

    /*
        @summary
        Gets an exported hostfxr function address.

        @param name
        Null-terminated export name.

        @returns
        The export address, or null when it is unavailable.

        @internal
    */
    void* GetExport(const char* name) const noexcept;

    /*
        @summary
        Captures hostfxr diagnostics on the current thread.

        @param setErrorWriter
        Optional hostfxr_set_error_writer export address.

        @internal
    */
    void SetErrorWriter(void* setErrorWriter) noexcept;

    /*
        @summary
        Restores the previous hostfxr error writer for the current thread.

        @internal
    */
    void ClearErrorWriter() noexcept;

    /*
        @summary
        Gets diagnostics captured from hostfxr on the current thread.

        @returns
        The captured diagnostic text.

        @internal
    */
    const std::string& GetErrorMessage() const noexcept;

    /*
        @summary
        Checks whether hostfxr exports a symbol.

        @param name
        Null-terminated export name.

        @returns
        True when the loaded library exports the name.

        @internal
    */
    bool HasExport(const char* name) const noexcept;

private:
    void* m_handle = nullptr;
};

}