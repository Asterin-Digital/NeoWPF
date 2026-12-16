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

#include <NeoWPF/UI/Controls/ItemsControl/ItemsControl.h>
#include <any>
#include <vector>

namespace NeoWPF::UI {

/*
    @summary
    Defines how a selector stores selected items.
*/
enum class SelectionMode {
    Single,
    Multiple,
    Extended
};

/*
    @summary
    Adds selection state to an items control.
*/
class Selector : public ItemsControl {
public:
    static const Properties::DependencyProperty& SelectedIndexProperty();
    static const Properties::DependencyProperty& SelectedItemProperty();
    static const Properties::DependencyProperty& SelectionModeProperty();

    Selector();
    ~Selector() override;

    /*
        @summary
        Returns the index of the currently selected item.
    */
    int GetSelectedIndex() const noexcept;

    /*
        @summary
        Selects an item by index.

        @param index
        Index of the item to select.
    */
    void SetSelectedIndex(int index);

    /*
        @summary
        Returns the currently selected item value.
    */
    std::any GetSelectedItem() const noexcept;

    /*
        @summary
        Selects an item by value.

        @param item
        Item to select.
    */
    void SetSelectedItem(const std::any& item);

    /*
        @summary
        Returns the mode that controls how selection behaves.
    */
    SelectionMode GetSelectionMode() const noexcept;

    /*
        @summary
        Sets the selection mode.

        @param mode
        Selection mode to use.
    */
    void SetSelectionMode(SelectionMode mode) noexcept;

    /*
        @summary
        Reports whether an item is currently selected.

        @param item
        Item to check.
    */
    bool IsSelected(const std::any& item) const;

protected:
    /*
        @summary
        Handles a change to the selected item and its index.

        @param oldIndex
        Previous selected index.

        @param newIndex
        New selected index.

        @param oldItem
        Previously selected item.

        @param newItem
        Newly selected item.

        @internal
    */
    virtual void OnSelectionChanged(int oldIndex, int newIndex, const std::any& oldItem, const std::any& newItem);

private:
    void UpdateSelectionState(const std::any& item);
    void SyncSelectedIndexFromState();

    std::vector<std::any> m_selectedItems;
};

}
