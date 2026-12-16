/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Styling/State/VisualStateManager.h>
#include <NeoWPF/UI/Core/Element/UIElement.h>

#include <algorithm>

namespace NeoWPF::UI::Styling {

void VisualStateManager::AddGroup(const std::shared_ptr<VisualStateGroup>& group) {
    if (!group) {
        return;
    }

    if (std::find_if(m_groups.begin(), m_groups.end(), [&](const auto& candidate) {
            return candidate && candidate->GetName() == group->GetName();
        }) != m_groups.end()) {
        return;
    }

    m_groups.push_back(group);
}

const std::vector<std::shared_ptr<VisualStateGroup>>& VisualStateManager::GetGroups() const noexcept {
    return m_groups;
}

std::shared_ptr<VisualStateGroup> VisualStateManager::FindGroup(const std::string& name) const {
    if (name.empty()) {
        return nullptr;
    }

    auto it = std::find_if(m_groups.begin(), m_groups.end(), [&](const auto& group) {
        return group && group->GetName() == name;
    });

    return it != m_groups.end() ? *it : nullptr;
}

std::shared_ptr<VisualState> VisualStateManager::FindState(const std::string& groupName, const std::string& stateName) const {
    if (groupName.empty() || stateName.empty()) {
        return nullptr;
    }

    if (auto group = FindGroup(groupName)) {
        return group->FindState(stateName);
    }

    return nullptr;
}

std::shared_ptr<VisualState> VisualStateManager::FindState(const std::string& stateName) const {
    if (stateName.empty()) {
        return nullptr;
    }

    for (const auto& group : m_groups) {
        if (!group) {
            continue;
        }

        if (auto state = group->FindState(stateName)) {
            return state;
        }
    }

    return nullptr;
}

bool VisualStateManager::GoToState(UIElement* element, const std::string& groupName, const std::string& stateName, bool useTransitions) {
    if (!element || groupName.empty() || stateName.empty()) {
        return false;
    }

    if (element->GetTemplate() && !element->HasTemplateChild("PART_Background") && !element->HasTemplateChild("PART_ContentHost") && !element->HasTemplateChild("PART_Border") && !element->HasTemplateChild("PART_Box") && !element->HasTemplateChild("PART_Track") && !element->HasTemplateChild("PART_Thumb") && !element->IsInitializing()) {
        return false;
    }

    if (!element->IsInitialized() && !element->IsInitializing()) {
        return false;
    }

    auto* effectiveManager = this;
    if (auto templateManager = element->GetTemplateVisualStateManager()) {
        if (templateManager->FindState(groupName, stateName)) {
            effectiveManager = templateManager.get();
        }
    }

    if (auto group = effectiveManager->FindGroup(groupName)) {
        if (auto target = group->FindState(stateName)) {
            if (target == group->GetCurrentState()) {
                return true;
            }

            group->SetCurrentState(target);
            return State::Transitions::ApplyVisualStateTransition(
                element, target, useTransitions);
        }
    }

    return false;
}

bool VisualStateManager::GoToState(UIElement* element, const std::string& stateName, bool useTransitions) {
    if (!element || stateName.empty()) {
        return false;
    }

    if (element->GetTemplate() && !element->HasTemplateChild("PART_Background") && !element->HasTemplateChild("PART_ContentHost") && !element->HasTemplateChild("PART_Border") && !element->HasTemplateChild("PART_Box") && !element->HasTemplateChild("PART_Track") && !element->HasTemplateChild("PART_Thumb") && !element->IsInitializing()) {
        return false;
    }

    if (!element->IsInitialized() && !element->IsInitializing()) {
        return false;
    }

    auto* effectiveManager = this;
    if (auto templateManager = element->GetTemplateVisualStateManager()) {
        if (templateManager->FindState(stateName)) {
            effectiveManager = templateManager.get();
        }
    }

    for (const auto& group : effectiveManager->GetGroups()) {
        if (!group) {
            continue;
        }

        if (auto target = group->FindState(stateName)) {
            group->SetCurrentState(target);
            return State::Transitions::ApplyVisualStateTransition(
                element, target, useTransitions);
        }
    }

    return false;
}

}
