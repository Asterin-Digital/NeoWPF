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

#include <memory>
#include <vector>
#include <unordered_map>
#include <NeoWPF/UI/Core/Element/FrameworkElement.h>
#include <NeoWPF/UI/Controls/ItemsControl/Virtualization/ItemTemplate.h>

namespace NeoWPF::UI { class ItemsControl; }

namespace NeoWPF::UI::Controls::ItemsControl::Virtualization {

class ItemContainerGenerator {
public:
    explicit ItemContainerGenerator(NeoWPF::UI::ItemsControl* owner) noexcept;

    std::shared_ptr<NeoWPF::UI::FrameworkElement> Acquire(const std::any& data, int index, const ItemTemplate& templ);
    void Recycle(int index, const std::shared_ptr<NeoWPF::UI::FrameworkElement>& element) noexcept;

private:
    NeoWPF::UI::ItemsControl* m_owner;
    std::unordered_map<int, std::weak_ptr<NeoWPF::UI::FrameworkElement>> m_activeContainers;
};

}
