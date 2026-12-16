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

#include <NeoWPF/UI/Content/ContentControl.h>
#include <NeoWPF/UI/Controls/Selector/Selector.h>
#include <cstddef>

namespace NeoWPF::UI {

/*
    @summary
    Displays a selectable list of items.
*/
class ListBox : public Selector {
public:
    ListBox();
    ~ListBox() override;

    /*
        @summary
        Adds an item to the list.

        @param item
        Item to add.
    */
    void AddItem(std::shared_ptr<FrameworkElement> item) override;

    /*
        @summary
        Replaces the list items.

        @param items
        Items to display.
    */
    void SetItems(const std::vector<std::shared_ptr<FrameworkElement>>& items);

    /*
        @summary
        Synchronizes the list selection with an item value.

        @param item
        Item to select.

        @internal
    */
    virtual void SyncSelection(const std::any& item);

    /*
        @summary
        Creates the visual container for an item.

        @internal
    */
    std::shared_ptr<FrameworkElement> GetContainerForItem(const std::any& data, int index) override;
    /*
        @summary
        Prepares an item container with its data and index.

        @internal
    */
    void PrepareContainer(const std::shared_ptr<FrameworkElement>& container,
                          const std::any& data,
                          int index) override;

    /*
        @summary
        Handles a change to the selected item.

        @internal
    */
    void OnSelectionChanged(int oldIndex, int newIndex, const std::any& oldItem, const std::any& newItem) override;

private:
    void AttachSelectionHandler(const std::shared_ptr<FrameworkElement>& item);
    void ApplyTheme();
    std::size_t m_themeAppliedSubscriptionId = 0;
};

/*
    @summary
    Hosts one item in a ListBox.
*/
class ListBoxItem : public Content::ContentControl {
public:
    static const Properties::DependencyProperty& IsSelectedProperty();

    ListBoxItem();
    ~ListBoxItem() override;

    /*
        @summary
        Associates the item with its owning list.

        @param owner
        Owning list.
    */
    void SetOwner(ListBox* owner) noexcept;

    /*
        @summary
        Returns the list that owns this item.
    */
    ListBox* GetOwner() const noexcept;

    /*
        @summary
        Sets the selected state of the item.

        @param selected
        Selection state.
    */
    void SetIsSelected(bool selected) noexcept;

    /*
        @summary
        Returns whether the item is currently selected.
    */
    bool GetIsSelected() const noexcept;

    /*
        @summary
        Adds the list item's drawing operations to a command list.

        @internal
    */
    void BuildRenderCommands(NeoWPF::Rendering::CommandList& commands) override;

protected:
    /*
        @summary
        Handles a change to the item's selected state.

        @internal
    */
    virtual void OnSelectionStateChanged() {}

    /*
        @summary
        Applies the active theme values to the item.

        @internal
    */
    virtual void ApplyTheme();

private:
    ListBox* m_owner = nullptr;
    std::size_t m_themeAppliedSubscriptionId = 0;
};

}
