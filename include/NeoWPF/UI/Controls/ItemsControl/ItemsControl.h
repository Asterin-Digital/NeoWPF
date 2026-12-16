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
#include <NeoWPF/UI/Content/ContentControl.h>
#include <NeoWPF/UI/Core/Element/FrameworkElement.h>
#include <NeoWPF/UI/Controls/ItemsControl/Virtualization/ItemsControlVirtualization.h>
#include <NeoWPF/UI/Controls/ItemsControl/Virtualization/ItemTemplate.h>
#include <any>
#include <functional>
#include <unordered_map>
#include <NeoWPF/UI/Layout/Scrolling/IScrollInfo.h>
#include <NeoWPF/UI/Controls/ItemsControl/Virtualization/ItemContainerGenerator.h>

namespace NeoWPF::UI {

/*
    @summary
    A control for presenting a collection of items.

    @details
    This control stores a set of child elements and renders them in a
    vertical layout.
*/
class ItemsControl : public NeoWPF::UI::Content::ContentControl, public Layout::Scrolling::IScrollInfo {
public:
    /*
        @summary
        Represents a collection of framework-element item containers.
    */
    using ItemCollection = std::vector<std::shared_ptr<FrameworkElement>>;

    static const Properties::DependencyProperty& ItemsProperty();

    ItemsControl();
    ~ItemsControl();

    /*
        @summary
        Replaces the current item collection.

        @param items
        The items to display.
    */
    void SetItems(const std::vector<std::shared_ptr<FrameworkElement>>& items);

    /*
        @summary
        Appends a single item to the collection.

        @param item
        The item to add.
    */
    virtual void AddItem(std::shared_ptr<FrameworkElement> item);

    /*
        @summary
        Removes all items from the collection.
    */
    void ClearItems();

    /*
        @summary
        Sets an external items source for the control.

        @param source
        A vector of values (`std::any`) that represent the data items. When
        using an `ItemsSource`, the control will materialize visuals via the
        configured item template or the generator.
    */
    void SetItemsSource(const std::vector<std::any>& source);

    /*
        @summary
        Sets an external item source with values of a comparable type.

        @param source
        Values to expose as item data.
    */
    template<typename T>
    requires Properties::TypeTraits::IsAnyEqualityComparable<T>::value
    void SetItemsSource(const std::vector<T>& source)
    {
        Properties::RegisterAnyEqualityComparer<T>();
        std::vector<std::any> erasedSource;
        erasedSource.reserve(source.size());
        for (const auto& item : source) {
            erasedSource.emplace_back(item);
        }
        SetItemsSource(erasedSource);
    }

    /*
        @summary
        Sets the factory used to create item visuals from an `ItemsSource` item.

        @param templ
        A callable that produces a `FrameworkElement` given a source item and
        its index.
    */
    void SetItemTemplate(const Controls::ItemsControl::Virtualization::ItemTemplate& templ);

    /*
        @summary
        Requests a custom item container for a source item.

        @param data
        The source object for the item.

        @param index
        The index of the item in the source collection.

        @returns A custom container instance, or nullptr to use the item template.

        @internal
    */
    virtual std::shared_ptr<FrameworkElement> GetContainerForItem(const std::any& data, int index);

    /*
        @summary
        Prepares a container for display using the source item data.

        @param container
        The container to prepare.

        @param data
        The source object for the item.

        @param index
        The index of the item in the source collection.

        @internal
    */
    virtual void PrepareContainer(const std::shared_ptr<FrameworkElement>& container,
                                  const std::any& data,
                                  int index);

    /*
        @summary
        Applies an item template to a realized container.

        @internal
    */
    virtual void ApplyItemTemplate(const std::shared_ptr<FrameworkElement>& container,
                                   const std::any& data,
                                   int index,
                                   const Controls::ItemsControl::Virtualization::ItemTemplate& templ);

    /*
        @summary
        Returns the current collection of items.
    */
    const std::vector<std::shared_ptr<FrameworkElement>>& GetItems() const noexcept { return m_items; }

    /*
        @summary
        Replaces the item collection used by the control.

        @param items
        Items to assign.
    */
    void SetItemsValue(const ItemCollection& items) { SetItems(items); }

    /*
        @summary
        Returns the number of items in the active item collection.
    */
    int GetItemCount() const noexcept { return static_cast<int>(m_hasItemsSource ? m_itemsSource.size() : m_items.size()); }

    /*
        @summary
        Sets the spacing between items.

        @param spacing
        The spacing in pixels.
    */
    void SetSpacing(double spacing) noexcept {
        SetVerticalSpacing(spacing);
        InvalidateMeasure();
        InvalidateArrange();
        InvalidateVisual();
    }

    /*
        @summary
        Returns the spacing between items.
    */
    double GetSpacing() const noexcept { return GetVerticalSpacing(); }

    /*
        @summary
        Returns whether the control participates in hit testing.
    */
    bool IsHitTestVisible() const noexcept override { return false; }

    /*
        @summary
        Measures the control and determines the space it needs.

        @param availableWidth
        Width available for layout.

        @param availableHeight
        Height available for layout.

        @internal
    */
    void MeasureOverride(double availableWidth, double availableHeight) override;

    /*
        @summary
        Positions the control and its items within the allocated area.

        @param finalWidth
        The width assigned to the control.

        @param finalHeight
        The height assigned to the control.

        @internal
    */
    void Arrange(double finalWidth, double finalHeight) override;

    /*
        @summary
        Builds the render commands used to draw the control.

        @param commands
        The command list that receives the rendering instructions.

        @internal
    */
    void BuildRenderCommands(NeoWPF::Rendering::CommandList& commands) override;

    /*
        @summary
        Returns the total horizontal extent of the item content.

        @internal
    */
    double GetExtentWidth() const noexcept override;
    /*
        @summary
        Returns the total vertical extent of the item content.

        @internal
    */
    double GetExtentHeight() const noexcept override;

    /*
        @summary
        Returns the horizontal viewport size.

        @internal
    */
    double GetViewportWidth() const noexcept override;
    /*
        @summary
        Returns the vertical viewport size.

        @internal
    */
    double GetViewportHeight() const noexcept override;

    /*
        @summary
        Returns the horizontal scroll offset.

        @internal
    */
    double GetHorizontalOffset() const noexcept override;
    /*
        @summary
        Returns the vertical scroll offset.

        @internal
    */
    double GetVerticalOffset() const noexcept override;

    /*
        @summary
        Sets the horizontal scroll offset.

        @internal
    */
    void SetHorizontalOffset(double offset) noexcept override;
    /*
        @summary
        Sets the vertical scroll offset.

        @internal
    */
    void SetVerticalOffset(double offset) noexcept override;

    /*
        @summary
        Scrolls the viewport one step to the left.

        @internal
    */
    void LineLeft() noexcept override;
    /*
        @summary
        Scrolls the viewport one step to the right.

        @internal
    */
    void LineRight() noexcept override;
    /*
        @summary
        Scrolls the viewport one step up.

        @internal
    */
    void LineUp() noexcept override;
    /*
        @summary
        Scrolls the viewport one step down.

        @internal
    */
    void LineDown() noexcept override;

    /*
        @summary
        Scrolls the viewport one page to the left.

        @internal
    */
    void PageLeft() noexcept override;
    /*
        @summary
        Scrolls the viewport one page to the right.

        @internal
    */
    void PageRight() noexcept override;
    /*
        @summary
        Scrolls the viewport one page up.

        @internal
    */
    void PageUp() noexcept override;
    /*
        @summary
        Scrolls the viewport one page down.

        @internal
    */
    void PageDown() noexcept override;

    /*
        @summary
        Scrolls the viewport in response to a wheel delta.

        @internal
    */
    void MouseWheel(int delta) noexcept override;

private:
    std::vector<std::shared_ptr<FrameworkElement>> m_items;
    std::shared_ptr<Controls::ItemsControl::Virtualization::ItemsControlVirtualizer> m_virtualization;
    std::vector<std::any> m_itemsSource;
    bool m_hasItemsSource = false;
    Controls::ItemsControl::Virtualization::ItemTemplate m_itemTemplate;
    std::unordered_map<int, std::shared_ptr<FrameworkElement>> m_realizedItems;
    std::shared_ptr<Controls::ItemsControl::Virtualization::ItemContainerGenerator> m_generator;
    void ClearRealizedItems() noexcept;
    void RealizeSourceItems();
    /*
        @summary
        Ensure visual containers exist for the half-open index range [first, last].

        @param first
        First index to realize (inclusive).

        @param last
        Last index to realize.

        @internal
    */
    void RealizeRange(int first, int last);
public:
    /*
        @summary
        Get the item container generator used to acquire/recycle item visuals.

        @internal
    */
    std::shared_ptr<Controls::ItemsControl::Virtualization::ItemContainerGenerator> GetGenerator() const noexcept { return m_generator; }

    /*
        @summary
        Get the configured item template.
    */
    const Controls::ItemsControl::Virtualization::ItemTemplate& GetItemTemplate() const noexcept { return m_itemTemplate; }

    /*
        @summary
        Returns the current items source vector (may be empty for inline items).
    */
    const std::vector<std::any>& GetItemsSource() const noexcept { return m_itemsSource; }

    /*
        @summary
        Set a custom virtualization engine instance.
    */
    void SetVirtualization(const std::shared_ptr<Controls::ItemsControl::Virtualization::ItemsControlVirtualizer>& virtualization) noexcept { m_virtualization = virtualization; }

    /*
        @summary
        Get the assigned virtualization engine, or `nullptr` if none.
    */
    std::shared_ptr<Controls::ItemsControl::Virtualization::ItemsControlVirtualizer> GetVirtualization() const noexcept { return m_virtualization; }

    /*
        @summary
        Toggle a default virtualization engine on or off.

        @param enabled
        Enables or disables virtualization.
    */
    void SetVirtualization(bool enabled) noexcept;
};

}
