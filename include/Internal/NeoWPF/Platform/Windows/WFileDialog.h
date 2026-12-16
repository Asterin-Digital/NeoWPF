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

#include <NeoWPF/Contracts/IGeneral.h>

#include <string>
#include <vector>

namespace NeoWPF::Platform::Windows {

class WFileDialog final {
public:
    /*
        @summary
        Normalizes a filter list for the native Windows dialog.
    */
    static std::vector<NeoWPF::Contracts::FileDialogFilter> BuildFilterSpecs(
        const std::vector<NeoWPF::Contracts::FileDialogFilter>& filters);

    /*
        @summary
        Shows the native Windows open dialog.
    */
    static NeoWPF::Contracts::FileDialogResult ShowOpenFileDialog(
        const std::wstring& title,
        const std::wstring& initialDirectory,
        const std::vector<NeoWPF::Contracts::FileDialogFilter>& filters,
        bool allowMultiSelect = false);

    /*
        @summary
        Shows the native Windows save dialog.
    */
    static NeoWPF::Contracts::FileDialogResult ShowSaveFileDialog(
        const std::wstring& title,
        const std::wstring& initialDirectory,
        const std::wstring& defaultFileName,
        const std::vector<NeoWPF::Contracts::FileDialogFilter>& filters);
};

}
