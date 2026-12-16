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

#include <NeoWPF/UI/Layout/Grid/Grid.h>
#include <NeoWPF/UI/Properties/DependencyObject.h>
#include <NeoWPF/UI/Properties/DependencyProperty.h>
#include <any>
#include <vector>

namespace NeoWPF::UI {

/*
    @summary
    Represents the sizing and spacing characteristics of a single row in a Grid.

    @details
    RowDefinition is a DependencyObject so it can be created and configured from XAML.
    It holds Height (and related constraints) as dependency properties.
*/
class RowDefinition : public Properties::DependencyObject {
public:
    RowDefinition() = default;

    /*
        @summary
        Gets the Mode property, which defines the sizing behavior (Auto, Fixed, or Star).
    */
    static const Properties::DependencyProperty& HeightProperty();
    static const Properties::DependencyProperty& ModeProperty();
    static const Properties::DependencyProperty& MinHeightProperty();
    static const Properties::DependencyProperty& MaxHeightProperty();

    /*
        @summary
        Sets the Mode of this row (Auto, Fixed, or Star).

        @param mode
        The sizing mode.
    */
    void SetHeight(Grid::GridLength height);

    /*
        @summary
        Returns the height assigned to this row.
    */
    Grid::GridLength GetHeight() const;

    /*
        @summary
        Returns the minimum height of this row.
    */
    double GetMinHeight() const;

    /*
        @summary
        Sets the minimum height of this row.

        @param height
        The minimum height.
    */
    void SetMinHeight(double height);

    /*
        @summary
        Returns the maximum height of this row.
    */
    double GetMaxHeight() const;

    /*
        @summary
        Sets the maximum height of this row.

        @param height
        The maximum height.
    */
    void SetMaxHeight(double height);

    /*
        @summary
        Sets the sizing mode for this row.

        @param mode
        The sizing mode to apply.
    */
    void SetMode(int mode);

    /*
        @summary
        Gets the Mode of this row.

        @return
        The sizing mode as an int (cast from SizeMode enum).
    */
    int GetMode() const;

protected:
    /*
        @summary
        Notifies owning Grids when the row height changes.

        @internal
    */
    void OnDependencyPropertyChanged(const Properties::DependencyProperty& property,
                                     const Properties::PropertyMetadata& metadata,
                                     const std::any& oldValue,
                                     const std::any& newValue,
                                     Properties::PropertyValueSource source) override;

private:
    friend class Grid;

    /*
        @summary
        Registers a Grid that uses this definition.

        @internal
    */
    void AddOwner(const std::shared_ptr<GridDefinitionOwner>& owner);

    /*
        @summary
        Removes a Grid that no longer uses this definition.

        @internal
    */
    void RemoveOwner(const std::shared_ptr<GridDefinitionOwner>& owner) noexcept;

    std::vector<std::shared_ptr<GridDefinitionOwner>> m_owners;
};

}
