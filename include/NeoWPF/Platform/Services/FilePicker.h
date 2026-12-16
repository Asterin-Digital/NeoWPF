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

#include <string>
#include <vector>

#include <NeoWPF/Core/Events/Event.h>
#include <NeoWPF/Contracts/IGeneral.h>

namespace NeoWPF::Platform::Services {

enum class FilePickerMode {
    Open,
    Save
};

class FilePicker {
public:
    void SetTitle(const std::wstring& title);
    const std::wstring& GetTitle() const noexcept { return m_title; }

    void SetInitialDirectory(const std::wstring& directory);
    const std::wstring& GetInitialDirectory() const noexcept { return m_initialDirectory; }

    void SetDefaultFileName(const std::wstring& fileName);
    const std::wstring& GetDefaultFileName() const noexcept { return m_defaultFileName; }

    void SetAllowMultiSelect(bool value) noexcept;
    bool GetAllowMultiSelect() const noexcept { return m_allowMultiSelect; }

    void SetDialogMode(FilePickerMode mode) noexcept;
    FilePickerMode GetDialogMode() const noexcept { return m_dialogMode; }

    void SetFilters(const std::vector<NeoWPF::Contracts::FileDialogFilter>& filters);
    const std::vector<NeoWPF::Contracts::FileDialogFilter>& GetFilters() const noexcept { return m_filters; }

    NeoWPF::Contracts::FileDialogResult ShowOpenFileDialog();
    NeoWPF::Contracts::FileDialogResult ShowSaveFileDialog();
    NeoWPF::Contracts::FileDialogResult ShowDialog();

    NeoWPF::Core::Event<const NeoWPF::Contracts::FileDialogResult&> FilePicked;

private:
    std::wstring m_title = L"Open File";
    std::wstring m_initialDirectory;
    std::wstring m_defaultFileName;
    std::vector<NeoWPF::Contracts::FileDialogFilter> m_filters;
    bool m_allowMultiSelect = false;
    FilePickerMode m_dialogMode = FilePickerMode::Open;
};

}
