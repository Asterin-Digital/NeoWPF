/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Core/Element/FrameworkElement.h>
#include <NeoWPF/UI/Layout/LayoutUtilities.h>
#include <NeoWPF/UI/Layout/Responsive/ResponsiveRule.h>
#include <NeoWPF/UI/Styling/Triggers/Setter.h>
#include <NeoWPF/Core/Application/Application.h>
#include <NeoWPF/UI/Animation/AnimationController.h>
#include <NeoWPF/UI/Animation/Storyboards/Storyboard.h>
#include <NeoWPF/UI/Properties/DependencyProperty.h>
#include <NeoWPF/UI/Properties/Converters/CommonConverters.h>
#include <NeoWPF/Core/Threading/ThreadAffinity.h>
#include <NeoWPF/Diagnostics/Logger.h>
#include <NeoWPF/Diagnostics/CallStackTracer.h>
#include <algorithm>
#include <typeinfo>

namespace NeoWPF::UI {

namespace {

void RefreshBindingsRecursively(Visual* node) {
    if (!node) {
        return;
    }

    if (auto depObj = dynamic_cast<Properties::DependencyObject*>(node)) {
        depObj->RefreshBindingExpressions();
    }

    for (auto child : node->GetVisualChildren()) {
        RefreshBindingsRecursively(child);
    }
}

}

void FrameworkElement::OnAddChild(Visual* child)
{
    if (!child) {
        return;
    }

    /* @note
    / Refreshing bindings here is required,
    / if we don't do this layout in XAML or C++ may look off or be missing entirely
    */
    RefreshBindingsRecursively(child);
}

bool FrameworkElement::s_frameworkElementLogging = false;

std::any FrameworkElement::GetDataContext() const noexcept
{
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("DataContext", *this);
    if (property) {
        const auto value = GetRawValue(*property);
        if (value.has_value()) {
            NeoWPF::Diagnostics::Log(NeoWPF::Diagnostics::Category::Application, NeoWPF::Diagnostics::Level::Info, 
                "[GetDataContext] Found DataContext via property on %p, type=%s", this, value.type().name());
            return value;
        }
    }
    
    if (m_dataContext.has_value()) {
        NeoWPF::Diagnostics::Log(NeoWPF::Diagnostics::Category::Application, NeoWPF::Diagnostics::Level::Info, 
            "[GetDataContext] Found local m_dataContext on %p, type=%s", this, m_dataContext.type().name());
        return m_dataContext;
    }
    
    if (const auto* parent = GetInheritanceParent()) {
        if (auto parentFE = dynamic_cast<const FrameworkElement*>(parent)) {
            NeoWPF::Diagnostics::Log(NeoWPF::Diagnostics::Category::Application, NeoWPF::Diagnostics::Level::Info, 
                "[GetDataContext] Walking to parent %p from %p", parent, this);
            return parentFE->GetDataContext();
        }
    }
    
    NeoWPF::Diagnostics::Log(NeoWPF::Diagnostics::Category::Application, NeoWPF::Diagnostics::Level::Info, 
        "[GetDataContext] No DataContext found on %p, returning empty", this);
    return std::any();
}

void FrameworkElement::SetDataContext(const std::any& dataContext) noexcept
{
    if (IsApplyingPropertyValue()) {
        m_dataContext = dataContext;
        return;
    }

    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("DataContext", *this);
    if (property) {
        NeoWPF::Diagnostics::Log(NeoWPF::Diagnostics::Category::Application, NeoWPF::Diagnostics::Level::Info, 
            "[SetDataContext] Setting DataContext via DependencyProperty on %p, refreshing bindings", this);
        SetValue(*property, dataContext);

        RefreshBindingsRecursively(this);
        return;
    }

    NeoWPF::Diagnostics::Log(NeoWPF::Diagnostics::Category::Application, NeoWPF::Diagnostics::Level::Info, 
        "[SetDataContext] Setting local DataContext on %p, refreshing bindings", this);
    m_dataContext = dataContext;

    RefreshBindingsRecursively(this);
}

LayoutSizeMode FrameworkElement::GetWidthMode() const noexcept
{
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("WidthMode", *this);
     if (property) {
        try {
            return GetValue<LayoutSizeMode>(*property);
        } catch (const std::bad_any_cast&) {
            return m_widthMode;
        }
    }

    return m_widthMode;
}

LayoutSizeMode FrameworkElement::GetHeightMode() const noexcept
{
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("HeightMode", *this);
    if (property) {
        try {
            return GetValue<LayoutSizeMode>(*property);
        } catch (const std::bad_any_cast&) {
            return m_heightMode;
        }
    }

    return m_heightMode;
}

double FrameworkElement::GetWidth() const noexcept
{
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("Width", *this);
    if (property) {
        try {
            return GetValue<double>(*property);
        } catch (const std::bad_any_cast&) {
            return m_width;
        }
    }

    return m_width;
}

void FrameworkElement::SetWidth(double width) noexcept
{
    const double clampedWidth = width < 0.0 ? 0.0 : width;
    if (IsApplyingPropertyValue()) {
        m_width = clampedWidth;
        return;
    }

    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("Width", *this);
    if (property) {
        SetValue(*property, clampedWidth);
        return;
    }

    m_width = clampedWidth;
    InvalidateVisual();
}

double FrameworkElement::GetHeight() const noexcept
{
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("Height", *this);
    if (property) {
        try {
            return GetValue<double>(*property);
        } catch (const std::bad_any_cast&) {
            return m_height;
        }
    }

    return m_height;
}

Thickness FrameworkElement::GetMargin() const noexcept
{
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("Margin", *this);
    if (property) {
        try {
            return GetValue<Thickness>(*property);
        } catch (const std::bad_any_cast&) {
            return m_margin;
        }
    }

    return m_margin;
}

void FrameworkElement::SetMargin(Thickness margin) noexcept
{
    if (IsApplyingPropertyValue()) {
        m_margin = margin;
        return;
    }

    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("Margin", *this);
    if (property) {
        if (GetMargin() != margin) {
            SetValue(*property, margin);
        }
        return;
    }

    if (m_margin != margin) {
        m_margin = margin;
        InvalidateMeasure();
    }
}

void FrameworkElement::SetMargin(double uniform) noexcept
{
    SetMargin(Thickness(uniform));
}

void FrameworkElement::SetMargin(double left, double top, double right, double bottom) noexcept
{
    SetMargin(Thickness(left, top, right, bottom));
}

double FrameworkElement::GetMarginLeft() const noexcept
{
    return m_margin.Left;
}

double FrameworkElement::GetMarginTop() const noexcept
{
    return m_margin.Top;
}

double FrameworkElement::GetMarginRight() const noexcept
{
    return m_margin.Right;
}

double FrameworkElement::GetMarginBottom() const noexcept
{
    return m_margin.Bottom;
}

double FrameworkElement::GetMarginHorizontal() const noexcept
{
    return m_margin.Left + m_margin.Right;
}

double FrameworkElement::GetMarginVertical() const noexcept
{
    return m_margin.Top + m_margin.Bottom;
}

Spacing FrameworkElement::GetSpacing() const noexcept
{
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("Spacing", *this);
    if (property) {
        try {
            return GetValue<Spacing>(*property);
        } catch (const std::bad_any_cast&) {
            return m_spacing;
        }
    }

    return m_spacing;
}

void FrameworkElement::SetSpacing(Spacing spacing) noexcept
{
    if (IsApplyingPropertyValue()) {
        m_spacing = spacing;
        return;
    }

    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("Spacing", *this);
    if (property) {
        if (GetSpacing() != spacing) {
            SetValue(*property, spacing);
        }
        return;
    }

    if (m_spacing != spacing) {
        m_spacing = spacing;
        InvalidateMeasure();
        InvalidateArrange();
        InvalidateVisual();
    }
}

void FrameworkElement::SetSpacing(double uniform) noexcept
{
    SetSpacing(Spacing(uniform));
}

double FrameworkElement::GetHorizontalSpacing() const noexcept
{
    return m_spacing.Horizontal;
}

void FrameworkElement::SetHorizontalSpacing(double spacing) noexcept
{
    if (m_spacing.Horizontal != spacing) {
        m_spacing.Horizontal = spacing;
        InvalidateMeasure();
        InvalidateArrange();
        InvalidateVisual();
    }
}

double FrameworkElement::GetVerticalSpacing() const noexcept
{
    return m_spacing.Vertical;
}

void FrameworkElement::SetVerticalSpacing(double spacing) noexcept
{
    if (m_spacing.Vertical != spacing) {
        m_spacing.Vertical = spacing;
        InvalidateMeasure();
        InvalidateArrange();
        InvalidateVisual();
    }
}

void FrameworkElement::SetHeight(double height) noexcept
{
    const double clampedHeight = height < 0.0 ? 0.0 : height;
    if (IsApplyingPropertyValue()) {
        m_height = clampedHeight;
        return;
    }

    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("Height", *this);
    if (property) {
        SetValue(*property, clampedHeight);
        return;
    }

    m_height = clampedHeight;
    InvalidateVisual();
}

double FrameworkElement::GetMinWidth() const noexcept
{
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("MinWidth", *this);
    return property ? GetValue<double>(*property) : m_minWidth;
}

void FrameworkElement::SetMinWidth(double width) noexcept
{
    const double clampedWidth = std::max(0.0, width);
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("MinWidth", *this);
    if (property) {
        SetValue(*property, clampedWidth);
        return;
    }
    m_minWidth = clampedWidth;
    InvalidateMeasure();
}

double FrameworkElement::GetMaxWidth() const noexcept
{
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("MaxWidth", *this);
    return property ? GetValue<double>(*property) : m_maxWidth;
}

void FrameworkElement::SetMaxWidth(double width) noexcept
{
    const double clampedWidth = std::max(0.0, width);
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("MaxWidth", *this);
    if (property) {
        SetValue(*property, clampedWidth);
        return;
    }
    m_maxWidth = clampedWidth;
    InvalidateMeasure();
}

double FrameworkElement::GetMinHeight() const noexcept
{
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("MinHeight", *this);
    return property ? GetValue<double>(*property) : m_minHeight;
}

void FrameworkElement::SetMinHeight(double height) noexcept
{
    const double clampedHeight = std::max(0.0, height);
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("MinHeight", *this);
    if (property) {
        SetValue(*property, clampedHeight);
        return;
    }
    m_minHeight = clampedHeight;
    InvalidateMeasure();
}

double FrameworkElement::GetMaxHeight() const noexcept
{
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("MaxHeight", *this);
    return property ? GetValue<double>(*property) : m_maxHeight;
}

void FrameworkElement::SetMaxHeight(double height) noexcept
{
    const double clampedHeight = std::max(0.0, height);
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("MaxHeight", *this);
    if (property) {
        SetValue(*property, clampedHeight);
        return;
    }
    m_maxHeight = clampedHeight;
    InvalidateMeasure();
}

bool FrameworkElement::IsClipToBounds() const noexcept
{
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("ClipToBounds", *this);
    if (property) {
        try {
            return GetValue<bool>(*property);
        } catch (const std::bad_any_cast&) {
            return m_clipToBounds;
        }
    }

    return m_clipToBounds;
}

void FrameworkElement::SetClipToBounds(bool clipToBounds) noexcept
{
    if (IsApplyingPropertyValue()) {
        m_clipToBounds = clipToBounds;
        return;
    }

    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("ClipToBounds", *this);
    if (property) {
        SetValue(*property, clipToBounds);
        return;
    }

    if (m_clipToBounds != clipToBounds) {
        m_clipToBounds = clipToBounds;
        InvalidateVisual();
    }
}

void FrameworkElement::SetWidthMode(LayoutSizeMode mode) noexcept
{
    if (IsApplyingPropertyValue()) {
        m_widthMode = mode;
        return;
    }

    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("WidthMode", *this);
    if (property) {
        SetValue(*property, mode);
        return;
    }

    m_widthMode = mode;
    InvalidateVisual();
}

void FrameworkElement::SetHeightMode(LayoutSizeMode mode) noexcept
{
    if (IsApplyingPropertyValue()) {
        m_heightMode = mode;
        return;
    }

    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("HeightMode", *this);
    if (property) {
        SetValue(*property, mode);
        return;
    }

    m_heightMode = mode;
    InvalidateVisual();
}

NeoWPF::UI::CornerRadius FrameworkElement::GetCornerRadius() const noexcept
{
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("CornerRadius", *this);
    if (property) {
        try {
            return GetValue<NeoWPF::UI::CornerRadius>(*property);
        } catch (const std::bad_any_cast&) {
            return m_cornerRadius;
        }
    }

    return m_cornerRadius;
}

void FrameworkElement::SetCornerRadius(NeoWPF::UI::CornerRadius cornerRadius) noexcept
{
    if (IsApplyingPropertyValue()) {
        m_cornerRadius = cornerRadius;
        NeoWPF::Diagnostics::LogInfo("[FrameworkElement] SetCornerRadius applying=%f,%f,%f,%f", cornerRadius.TopLeft, cornerRadius.TopRight, cornerRadius.BottomRight, cornerRadius.BottomLeft);
        return;
    }

    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("CornerRadius", *this);
    if (property) {
        NeoWPF::Diagnostics::LogInfo("[FrameworkElement] SetCornerRadius via property value=%f,%f,%f,%f", cornerRadius.TopLeft, cornerRadius.TopRight, cornerRadius.BottomRight, cornerRadius.BottomLeft);
        SetValue(*property, cornerRadius);
        return;
    }

    if (m_cornerRadius != cornerRadius) {
        m_cornerRadius = cornerRadius;
        InvalidateVisual();
    }
}

HorizontalAlignment FrameworkElement::GetHorizontalAlignment() const noexcept
{
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("HorizontalAlignment", *this);
    if (property) {
        try {
            return GetValue<HorizontalAlignment>(*property);
        } catch (const std::bad_any_cast&) {
            return m_horizontalAlignment;
        }
    }

    return m_horizontalAlignment;
}

void FrameworkElement::SetHorizontalAlignment(HorizontalAlignment align) noexcept
{
    if (IsApplyingPropertyValue()) {
        m_horizontalAlignment = align;
        return;
    }

    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("HorizontalAlignment", *this);
    if (property) {
        SetValue(*property, align);
        return;
    }

    m_horizontalAlignment = align;
}

VerticalAlignment FrameworkElement::GetVerticalAlignment() const noexcept
{
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("VerticalAlignment", *this);
    if (property) {
        try {
            return GetValue<VerticalAlignment>(*property);
        } catch (const std::bad_any_cast&) {
            return m_verticalAlignment;
        }
    }

    return m_verticalAlignment;
}

void FrameworkElement::SetVerticalAlignment(VerticalAlignment align) noexcept
{
    if (IsApplyingPropertyValue()) {
        m_verticalAlignment = align;
        return;
    }

    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("VerticalAlignment", *this);
    if (property) {
        SetValue(*property, align);
        return;
    }

    m_verticalAlignment = align;
}

const std::string& FrameworkElement::GetName() const noexcept
{
    return m_name;
}

void FrameworkElement::SetName(const std::string& name)
{
    m_name = name;
    const auto* property = Properties::DependencyPropertyRegistry::Get().FindProperty("Name", *this);
    if (property) {
        SetValue(*property, name);
        return;
    }
    m_name = name;
}

const std::vector<std::shared_ptr<ResponsiveRule>>&
FrameworkElement::GetResponsiveRules() const noexcept
{
    return m_responsiveRules;
}

void FrameworkElement::AddResponsiveRule(std::shared_ptr<ResponsiveRule> rule)
{
    if (!rule) {
        return;
    }
    m_responsiveRules.push_back(std::move(rule));
    InvalidateMeasure();
}

void FrameworkElement::RemoveResponsiveRule(
    const std::shared_ptr<ResponsiveRule>& rule)
{
    const auto removed = std::find(m_responsiveRules.begin(), m_responsiveRules.end(), rule);
    if (removed == m_responsiveRules.end()) {
        return;
    }
    m_responsiveRules.erase(removed);
    for (auto& [target, properties] : m_appliedResponsiveValues) {
        if (!target) {
            continue;
        }
        for (const auto* property : properties) {
            target->ClearResponsiveValue(*property);
        }
    }
    m_appliedResponsiveValues.clear();
    InvalidateMeasure();
}

FrameworkElement* FrameworkElement::FindNameDescendant(const std::string& name) noexcept
{
    if (name.empty()) {
        return this;
    }
    for (auto* descendant : GetVisualDescendants()) {
        auto* element = dynamic_cast<FrameworkElement*>(descendant);
        if (element && element->GetName() == name) {
            return element;
        }
    }
    return nullptr;
}

const FrameworkElement* FrameworkElement::FindNameDescendant(
    const std::string& name) const noexcept
{
    return const_cast<FrameworkElement*>(this)->FindNameDescendant(name);
}

double FrameworkElement::ResolveWidth(double availableWidth, double desiredWidth) const
{
    if (GetWidthMode() == LayoutSizeMode::Stretch) {
        double resolved = (std::max)(0.0, availableWidth);
        resolved = std::clamp(resolved, GetMinWidth(), GetMaxWidth());
        return resolved;
    }

    if (!GetParent() && Layout::IsBounded(availableWidth)) {
        double resolved = (std::max)(0.0, availableWidth);
        resolved = std::clamp(resolved, GetMinWidth(), GetMaxWidth());
        return resolved;
    }

    const double preferredWidth = GetWidth() > 0.0 ? GetWidth() : desiredWidth;
    return std::clamp((std::max)(0.0, preferredWidth), GetMinWidth(), GetMaxWidth());
}

double FrameworkElement::ResolveHeight(double availableHeight, double desiredHeight) const
{
    if (GetHeightMode() == LayoutSizeMode::Stretch) {
        double resolved = (std::max)(0.0, availableHeight);
        resolved = std::clamp(resolved, GetMinHeight(), GetMaxHeight());
        return resolved;
    }

    if (!GetParent() && Layout::IsBounded(availableHeight)) {
        double resolved = (std::max)(0.0, availableHeight);
        resolved = std::clamp(resolved, GetMinHeight(), GetMaxHeight());
        return resolved;
    }

    const double preferredHeight = GetHeight() > 0.0 ? GetHeight() : desiredHeight;
    return std::clamp((std::max)(0.0, preferredHeight), GetMinHeight(), GetMaxHeight());
}

void FrameworkElement::BeginAnimation(double fromWidth, double toWidth, double fromHeight, double toHeight, float durationSeconds)
{
    this->BeginAnimation("Width", fromWidth, toWidth, durationSeconds);
    this->BeginAnimation("Height", fromHeight, toHeight, durationSeconds);
}

void FrameworkElement::BeginAnimation(HorizontalAlignment horizontal, VerticalAlignment vertical, float durationSeconds)
{
    this->BeginAnimation("HorizontalAlignment", GetHorizontalAlignment(), horizontal, durationSeconds);
    this->BeginAnimation("VerticalAlignment", GetVerticalAlignment(), vertical, durationSeconds);
}

void FrameworkElement::MeasureOverride(double availableWidth, double availableHeight)
{
    if (s_frameworkElementLogging) {
        NeoWPF::Diagnostics::LogInfo(
            "[FrameworkElement::Measure] Type=%s, Available=(%g x %g)",
            typeid(*this).name(),
            availableWidth,
            availableHeight
        );
    }
    m_desiredWidth = availableWidth;
    m_desiredHeight = availableHeight;

    if (NeoWPF::Core::Application::IsLayoutInspectionEnabled()) {
        NeoWPF::Diagnostics::Log(NeoWPF::Diagnostics::Category::GridLayout, NeoWPF::Diagnostics::Level::Info,
            "[Layout] Measure %s desired=(%g x %g) available=(%g x %g)",
            typeid(*this).name(),
            m_desiredWidth,
            m_desiredHeight,
            availableWidth,
            availableHeight);
    }
}

void FrameworkElement::Measure(double availableWidth, double availableHeight)
{
    NEOWPF_ASSERT_APPLICATION_THREAD();
    std::unordered_map<
        FrameworkElement*,
        std::vector<const Properties::DependencyProperty*>> desiredValues;

    Layout::LayoutEnvironment fallbackEnvironment;
    fallbackEnvironment.contentWidth = availableWidth;
    fallbackEnvironment.contentHeight = availableHeight;

    const Layout::LayoutEnvironment* environment = nullptr;
    for (Visual* ancestor = this; ancestor; ancestor = ancestor->GetParent()) {
        auto* frameworkElement = dynamic_cast<FrameworkElement*>(ancestor);
        if (frameworkElement) {
            environment = frameworkElement->GetLayoutEnvironment();
            if (environment) {
                break;
            }
        }
    }
    if (!environment) {
        environment = &fallbackEnvironment;
    }

    const bool keyboardShown = environment->keyboard.Left > 0.0 ||
                               environment->keyboard.Top > 0.0 ||
                               environment->keyboard.Right > 0.0 ||
                               environment->keyboard.Bottom > 0.0;

    for (const auto& rule : m_responsiveRules) {
        if (!rule) {
            continue;
        }

        double scopeWidth = availableWidth;
        double scopeHeight = availableHeight;
        if (rule->GetScope() == ResponsiveScope::Window) {
            scopeWidth = environment->contentWidth;
            scopeHeight = environment->contentHeight;
        }
        if (!rule->Matches(
                scopeWidth,
                scopeHeight,
                environment->pointer,
                environment->hover,
                keyboardShown)) {
            continue;
        }

        for (const auto& setter : rule->GetSetters()) {
            if (!setter || setter->GetProperty().empty()) {
                continue;
            }

            FrameworkElement* target = this;
            if (!setter->GetTargetName().empty()) {
                target = FindNameDescendant(setter->GetTargetName());
                if (!target) {
                    continue;
                }
            }

            const Properties::DependencyProperty* property =
                target->FindDependencyProperty(setter->GetProperty());
            if (!property) {
                continue;
            }

            std::any convertedValue;
            if (!Properties::TryConvertValue(*property, setter->GetValue(), convertedValue)) {
                continue;
            }
            desiredValues[target].push_back(property);
            target->SetValueInternal(*property, convertedValue, Properties::PropertyValueSource::Responsive);
        }
    }

    for (auto& [target, properties] : m_appliedResponsiveValues) {
        if (!target) {
            continue;
        }
        const auto desiredTarget = desiredValues.find(target);
        for (const auto* property : properties) {
            const bool stillDesired = desiredTarget != desiredValues.end() &&
                std::find(desiredTarget->second.begin(), desiredTarget->second.end(), property) !=
                    desiredTarget->second.end();
            if (!stillDesired) {
                target->ClearResponsiveValue(*property);
            }
        }
    }
    m_appliedResponsiveValues = std::move(desiredValues);
    MeasureOverride(availableWidth, availableHeight);
}

void FrameworkElement::Arrange(double finalWidth, double finalHeight)
{
    NEOWPF_ASSERT_APPLICATION_THREAD();
    if (s_frameworkElementLogging) {
        NeoWPF::Diagnostics::LogInfo(
            "[FrameworkElement::Arrange] Type=%s, Final=(%g x %g)",
            typeid(*this).name(),
            finalWidth,
            finalHeight
        );

        NeoWPF::Diagnostics::CallStackEntry stack[4];
        int count = NeoWPF::Diagnostics::CaptureCallStack(stack, 4, 1);
        for (int i = 0; i < count; ++i) {
            if (stack[i].symbol[0] != '\0') {
                NeoWPF::Diagnostics::LogInfo("  caller[%d] %s @ %p", i, stack[i].symbol, stack[i].address);
            } else {
                NeoWPF::Diagnostics::LogInfo("  caller[%d] <unknown> @ %p", i, stack[i].address);
            }
        }
    }

    const bool stretchWidth = GetHorizontalAlignment() == HorizontalAlignment::Stretch;
    const bool stretchHeight = GetVerticalAlignment() == VerticalAlignment::Stretch;
    const bool hasExplicitWidth = GetWidth() > 0;
    const bool hasExplicitHeight = GetHeight() > 0;

    if (stretchWidth && !hasExplicitWidth && finalWidth >= 0) {
        m_finalWidth = std::max(0.0, finalWidth);
    } else {
        m_finalWidth = ResolveWidth(finalWidth, m_desiredWidth);
    }

    if (stretchHeight && !hasExplicitHeight && finalHeight >= 0) {
        m_finalHeight = std::max(0.0, finalHeight);
    } else {
        m_finalHeight = ResolveHeight(finalHeight, m_desiredHeight);
    }

    if (NeoWPF::Core::Application::IsLayoutInspectionEnabled()) {
        NeoWPF::Diagnostics::Log(NeoWPF::Diagnostics::Category::GridLayout, NeoWPF::Diagnostics::Level::Info,
            "[Layout] Arrange %s desired=(%g x %g) final=(%g x %g) offset=(%g,%g)",
            typeid(*this).name(),
            m_desiredWidth,
            m_desiredHeight,
            m_finalWidth,
            m_finalHeight,
            m_offsetX,
            m_offsetY);
    }
}

const Properties::DependencyObject* FrameworkElement::GetInheritanceParent() const noexcept
{
    return dynamic_cast<const Properties::DependencyObject*>(GetParent());
}

void FrameworkElement::OnDependencyPropertyChanged(const Properties::DependencyProperty& property,
                                             const Properties::PropertyMetadata& metadata,
                                             const std::any& oldValue,
                                             const std::any& newValue,
                                             Properties::PropertyValueSource source)
{
    UIElement::OnDependencyPropertyChanged(property, metadata, oldValue, newValue, source);

    if (property.GetName() == "DataContext") {
        RefreshBindingsRecursively(this);
    }
}

}
