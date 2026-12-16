/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Controls/Window.h>
#include <NeoWPF/Core/Application/ApplicationTheme.h>
#include <NeoWPF/Core/Application/Resources/ApplicationResources.h>
#include <NeoWPF/UI/Localization/LocalizationManager.h>
#include <NeoWPF/Input/InputManager.h>
#include <algorithm>

namespace NeoWPF::UI {

void Window::SetAllowsTransparency(bool allowsTransparency) noexcept
{
    SetValue(AllowsTransparencyProperty(), allowsTransparency);
}

bool Window::IsTransparent() const noexcept
{
    return GetValue<bool>(AllowsTransparencyProperty());
}

SafeAreaPolicy Window::GetSafeAreaPolicy() const noexcept
{
    return m_safeAreaPolicy;
}

void Window::SetSafeAreaPolicy(SafeAreaPolicy policy) noexcept
{
    if (m_safeAreaPolicy == policy) {
        return;
    }
    m_safeAreaPolicy = policy;
    InvalidateMeasure();
}

Thickness Window::GetSafeAreaInsets() const noexcept
{
    return m_layoutEnvironment.safeArea;
}

Thickness Window::GetKeyboardInsets() const noexcept
{
    return m_layoutEnvironment.keyboard;
}

void Window::SetLayoutEnvironment(
    const NeoWPF::UI::Layout::LayoutEnvironment& environment) noexcept
{
    m_layoutEnvironment = environment;
    InvalidateMeasure();
}

std::shared_ptr<Brush> Window::GetBackgroundBrush() const
{
    if (m_backgroundBrush.has_value()) {
        return *m_backgroundBrush;
    }

    std::shared_ptr<Brush> resourceBrush;
    if (NeoWPF::Core::ApplicationResources::Resources::TryGetBrush(
            "Window.BackgroundBrush", resourceBrush)) {
        return resourceBrush;
    }

    return NeoWPF::Core::ApplicationThemes::GetPaletteBrush(
        NeoWPF::Core::ApplicationThemes::PaletteBrush::Background);
}

void Window::SetBackgroundBrush(std::shared_ptr<Brush> brush)
{
    if (!IsApplyingPropertyValue()) {
        SetValue(BackgroundBrushProperty(), brush);
        return;
    }

    m_backgroundBrush = std::move(brush);
}

void Window::AddOverlay(const std::shared_ptr<Visual>& overlay)
{
    if (!overlay || std::find(m_overlays.begin(), m_overlays.end(), overlay) != m_overlays.end()) {
        return;
    }
    m_overlays.push_back(overlay);
    MarkTreeDirty();
}

void Window::RemoveOverlay(const std::shared_ptr<Visual>& overlay)
{
    const auto it = std::remove(m_overlays.begin(), m_overlays.end(), overlay);
    if (it == m_overlays.end()) {
        return;
    }
    m_overlays.erase(it, m_overlays.end());
    MarkTreeDirty();
}

void Window::AddLocale(std::shared_ptr<NeoWPF::UI::Localization::LocaleTable> table)
{
    if (!table || !table->IsValid()) {
        return;
    }
    m_locales.push_back(std::move(table));
    NeoWPF::UI::Localization::LocalizationManager::Get().NotifyLocaleChanged();
}

bool Window::TryResolveLocale(const std::wstring& key, std::wstring& value) const
{
    const auto& manager = NeoWPF::UI::Localization::LocalizationManager::Get();
    const auto active = manager.GetActiveLocale();
    const auto tryCulture = [this, &key, &value](
        const NeoWPF::UI::Localization::Culture& culture) {
        for (const auto& candidate : culture.GetFallbackChain()) {
            for (const auto& table : m_locales) {
                if (table && table->GetCulture() == candidate && table->TryGet(key, value)) {
                    return true;
                }
            }
        }
        return false;
    };
    return tryCulture(active);
}

void Window::RebuildVisualTree() noexcept
{
    if (m_visualRoot) {
        NeoWPF::Input::InputManager::GetInstance().NotifyVisualTreeReplaced(m_visualRoot.get());
    }

    if (m_visualRoot) {
        RemoveVisualChild(m_visualRoot);
    }

    if (!m_content && !m_titleBar) {
        m_visualRoot = nullptr;
        return;
    }

    auto root = std::make_shared<Grid>();
    root->AddRow(SizeMode::Auto, 0);
    root->AddRow(SizeMode::Star, 1);
    root->AddColumn(SizeMode::Star, 1);

    if (m_titleBar) {
        root->AddChild(m_titleBar, 0, 0);
    }
    if (m_content) {
        root->AddChild(m_content, 1, 0);
    }

    m_visualRoot = root;
    AddVisualChild(m_visualRoot);
}

}
