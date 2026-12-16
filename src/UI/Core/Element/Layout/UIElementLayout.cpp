/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Core/Element/UIElement.h>
#include <NeoWPF/UI/Properties/DependencyObject.h>
#include <NeoWPF/UI/Properties/DependencyProperty.h>
#include <NeoWPF/Core/Threading/ThreadAffinity.h>

namespace NeoWPF::UI {

void UIElement::InvalidateVisual() {
    NEOWPF_ASSERT_APPLICATION_THREAD();
    m_isDirty = true;
    MarkTreeDirty();
}

void UIElement::InvalidateMeasure() {
    NEOWPF_ASSERT_APPLICATION_THREAD();
    m_isDirty = true;
    MarkLayoutDirty();
}

void UIElement::InvalidateArrange() {
    NEOWPF_ASSERT_APPLICATION_THREAD();
    m_isDirty = true;
    MarkLayoutDirty();
}

void UIElement::ClearDirty() noexcept {
    NEOWPF_ASSERT_APPLICATION_THREAD();
    m_isDirty = false;
    ClearTreeDirty();
}

void UIElement::OnDependencyPropertyChanged(const Properties::DependencyProperty& property,
                                             const Properties::PropertyMetadata& metadata,
                                             const std::any& oldValue,
                                             const std::any& newValue,
                                             Properties::PropertyValueSource source)
{
    if (HasFlag(metadata.Flags, Properties::PropertyFlags::AffectsMeasure)) {
        InvalidateMeasure();
        return;
    }

    if (HasFlag(metadata.Flags, Properties::PropertyFlags::AffectsArrange)) {
        InvalidateArrange();
        return;
    }

    if (HasFlag(metadata.Flags, Properties::PropertyFlags::AffectsRender)) {
        InvalidateVisual();
    }
}

}
