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

#include <NeoWPF/UI/Core/Element/FrameworkElement.h>
#include <NeoWPF/UI/Core/Media/Brush.h>
#include <NeoWPF/UI/Layout/Grid/Grid.h>
#include <NeoWPF/UI/Localization/LocaleTable.h>
#include <NeoWPF/UI/Layout/LayoutEnvironment.h>
#include <memory>
#include <optional>
#include <string>

namespace NeoWPF::UI {
class Visual;
class Popup;

/*
    @summary
    Controls whether window content avoids system safe areas.
*/
enum class SafeAreaPolicy {
    Inset,
    Ignore
};

/*
    @summary
    Represents an application window.
*/
class Window : public FrameworkElement {
public:
    static const Properties::DependencyProperty& ContentProperty();
    static const Properties::DependencyProperty& TitleBarProperty();
    static const Properties::DependencyProperty& TitleProperty();
    static const Properties::DependencyProperty& LocalesProperty();
    static const Properties::DependencyProperty& BackgroundBrushProperty();
    static const Properties::DependencyProperty& AllowsTransparencyProperty();
    static const Properties::DependencyProperty& SafeAreaPolicyProperty();
    static const Properties::DependencyProperty& SafeAreaInsetsProperty();
    static const Properties::DependencyProperty& KeyboardInsetsProperty();

    /*
        @summary
        Sets the window title.

        @param title
        Title text. A null pointer clears the title.
    */
    void SetTitle(const wchar_t* title) { m_title = title ? title : L""; }

    /*
        @summary
        Sets the window title.
    */
    void SetTitle(const std::wstring& title) { m_title = title; }

    /*
        @summary
        Returns the window title.
    */
    const wchar_t* GetTitle() const noexcept { return m_title.c_str(); }

    /*
        @summary
        Enables or disables per-pixel transparency for the native window.

        @param allowsTransparency
        True to request per-pixel transparency when the native window is created.

    */
    void SetAllowsTransparency(bool allowsTransparency) noexcept;

    /*
        @summary
        Returns whether per-pixel transparency was requested for the native window.

        @returns
        True when per-pixel transparency was requested.
    */
    bool IsTransparent() const noexcept;

    /*
        @summary
        Returns the safe-area policy.
    */
    SafeAreaPolicy GetSafeAreaPolicy() const noexcept;

    /*
        @summary
        Sets the safe-area policy.
    */
    void SetSafeAreaPolicy(SafeAreaPolicy policy) noexcept;

    /*
        @summary
        Updates the window layout environment.

        @param environment
        Environment owned by the window session.

        @internal
    */
    void SetLayoutEnvironment(const NeoWPF::UI::Layout::LayoutEnvironment& environment) noexcept;

    /*
        @summary
        Returns the current safe-area inset.
    */
    Thickness GetSafeAreaInsets() const noexcept;

    /*
        @summary
        Returns the current keyboard inset.
    */
    Thickness GetKeyboardInsets() const noexcept;

    /*
        @summary
        Returns the window title value.
    */
    const std::wstring& GetTitleValue() const noexcept { return m_title; }

    /*
        @summary
        Sets the background brush used for the window clear surface.

        @param brush
        Window background brush.
    */
    void SetBackgroundBrush(std::shared_ptr<Brush> brush);

    /*
        @summary
        Returns the effective window background brush.
    */
    std::shared_ptr<Brush> GetBackgroundBrush() const;

    /*
        @summary
        Adds a locale table to the window.

        @param table
        Locale table to add. Invalid tables are ignored.
    */
    void AddLocale(std::shared_ptr<NeoWPF::UI::Localization::LocaleTable> table);

    /*
        @summary
        Returns the window locale tables.
    */
    const std::vector<std::shared_ptr<NeoWPF::UI::Localization::LocaleTable>>& GetLocales() const noexcept { return m_locales; }

    /*
        @summary
        Resolves a localized string using the window's locale tables.

        @param key
        Localization key.

        @param value
        Resolved value.

        @returns
        True when a value was found; otherwise false.

        @internal
    */
    bool TryResolveLocale(const std::wstring& key, std::wstring& value) const;

    /*
        @summary
        Sets the main content visual for the window.

        @param content
        Content visual. A null visual clears the content.
    */
    void SetContent(const std::shared_ptr<Visual>& content) {
        m_content = std::move(content);
        RebuildVisualTree();
    }

    /*
        @summary
        Returns the window content visual.
    */
    std::shared_ptr<Visual> GetContent() const noexcept {
        return m_visualRoot ? m_visualRoot : m_content;
    }

    /*
        @summary
        Sets the optional title bar visual.

        @param titleBar
        Title bar visual. A null visual removes the title bar.
    */
    void SetTitleBar(const std::shared_ptr<Visual>& titleBar) {
        m_titleBar = std::move(titleBar);
        RebuildVisualTree();
    }

    /*
        @summary
        Returns the title bar visual.
    */
    std::shared_ptr<Visual> GetTitleBar() const noexcept { return m_titleBar; }

    /*
        @summary
        Adds a visual overlay above the window content.

        @param overlay
        Overlay visual to add. Null and duplicate overlays are ignored.

        @internal
    */
    void AddOverlay(const std::shared_ptr<Visual>& overlay);

    /*
        @summary
        Removes a visual overlay from the window.

        @param overlay
        Overlay visual to remove.

        @internal
    */
    void RemoveOverlay(const std::shared_ptr<Visual>& overlay);

    /*
        @summary
        Returns the window overlays.

        @internal
    */
    const std::vector<std::shared_ptr<Visual>>& GetOverlays() const noexcept { return m_overlays; }

protected:
    /*
        @summary
        Returns the layout environment owned by this window.

        @internal
    */
    const NeoWPF::UI::Layout::LayoutEnvironment* GetLayoutEnvironment() const noexcept override
    {
        return &m_layoutEnvironment;
    }

private:
    void RebuildVisualTree() noexcept;

private:
    std::wstring m_title = L"NeoWPF";
    std::optional<std::shared_ptr<Brush>> m_backgroundBrush;
    std::shared_ptr<Visual> m_content;
    std::shared_ptr<Visual> m_titleBar;
    std::shared_ptr<Visual> m_visualRoot;
    std::vector<std::shared_ptr<Visual>> m_overlays;
    std::vector<std::shared_ptr<NeoWPF::UI::Localization::LocaleTable>> m_locales;
    NeoWPF::UI::Layout::LayoutEnvironment m_layoutEnvironment;
    SafeAreaPolicy m_safeAreaPolicy = SafeAreaPolicy::Inset;
};

}
