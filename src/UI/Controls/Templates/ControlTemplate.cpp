/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Controls/Templates/ControlTemplate.h>
#include <NeoWPF/UI/Core/Element/UIElement.h>
#include <NeoWPF/UI/Core/Element/Visual.h>

namespace NeoWPF::UI::Templates {

bool ControlTemplateBase::CanApplyTo(UIElement* element) const
{
    return element != nullptr;
}

void ControlTemplateBase::AddRequiredPart(const std::string& name, bool required)
{
    if (name.empty()) return;
    m_requiredParts.push_back({name, required});
}

bool ControlTemplateBase::HasRequiredParts() const noexcept
{
    return !m_requiredParts.empty();
}

const std::vector<TemplatePart>& ControlTemplateBase::GetRequiredParts() const noexcept
{
    return m_requiredParts;
}

ControlTemplate::ControlTemplate() = default;

bool ControlTemplate::CanApplyTo(UIElement* element) const
{
    return ControlTemplateBase::CanApplyTo(element);
}

std::shared_ptr<Visual> ControlTemplate::GetVisualTreeRoot() const noexcept
{
    return m_visualTree;
}

std::shared_ptr<NeoWPF::UI::Styling::VisualStateManager> ControlTemplate::GetVisualStateManager() const noexcept
{
    return m_visualStateManager;
}

void ControlTemplate::SetVisualStateManager(const std::shared_ptr<NeoWPF::UI::Styling::VisualStateManager>& visualStateManager)
{
    m_visualStateManager = visualStateManager;
}

void ControlTemplate::AddVisualStateGroup(const std::shared_ptr<NeoWPF::UI::Styling::VisualStateGroup>& group)
{
    if (!m_visualStateManager) {
        m_visualStateManager = std::make_shared<NeoWPF::UI::Styling::VisualStateManager>();
    }

    m_visualStateManager->AddGroup(group);
}

void ControlTemplate::AddVisualState(const std::shared_ptr<NeoWPF::UI::Styling::VisualState>& state, const std::string& groupName)
{
    if (!state) {
        return;
    }

    if (!m_visualStateManager) {
        m_visualStateManager = std::make_shared<NeoWPF::UI::Styling::VisualStateManager>();
    }

    if (auto group = m_visualStateManager->FindGroup(groupName)) {
        group->AddState(state);
        return;
    }

    auto group = std::make_shared<NeoWPF::UI::Styling::VisualStateGroup>(groupName);
    group->AddState(state);
    m_visualStateManager->AddGroup(group);
}

void ControlTemplate::Apply(UIElement* element)
{
    if (!element) {
        return;
    }

    element->ClearTemplateChildren();

    if (!m_visualTree) {
        m_visualTree = std::make_shared<Visual>();
    }

    for (const auto& child : m_templateChildren) {
        if (child.Name.empty() || !child.Visual || child.Visual.get() == m_visualTree.get()) {
            continue;
        }

        element->RegisterTemplateChild(child.Name, child.Visual);
    }
}

void ControlTemplate::SetVisualTree(std::shared_ptr<Visual> visualTree)
{
    m_visualTree = std::move(visualTree);
}

std::shared_ptr<Visual> ControlTemplate::GetVisualTree() const noexcept
{
    return m_visualTree;
}

void ControlTemplate::AddVisualChild(std::shared_ptr<Visual> visualChild)
{
    if (!visualChild) {
        return;
    }

    if (!m_visualTree) {
        m_visualTree = std::make_shared<Visual>();
    }

    m_visualTree->AddVisualChild(visualChild);
}

void ControlTemplate::AddTemplateChild(const std::string& name, std::shared_ptr<Visual> visualChild)
{
    if (name.empty() || !visualChild) {
        return;
    }

    m_templateChildren.push_back({name, std::move(visualChild)});
}

} // namespace NeoWPF::UI::Templates
