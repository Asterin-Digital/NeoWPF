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
    Represents the sizing and spacing characteristics of a single column in a Grid.

    @details
    ColumnDefinition is a DependencyObject so it can be created and configured from XAML.
    It holds Width (and related constraints) as dependency properties.
*/
class ColumnDefinition : public Properties::DependencyObject {
public:
    ColumnDefinition() = default;

    /*
        @summary
        Gets the Mode property, which defines the sizing behavior (Auto, Fixed, or Star).
    */
    static const Properties::DependencyProperty& WidthProperty();
    static const Properties::DependencyProperty& ModeProperty();
    static const Properties::DependencyProperty& MinWidthProperty();
    static const Properties::DependencyProperty& MaxWidthProperty();

    /*
        @summary
        Sets the Mode of this column (Auto, Fixed, or Star).

        @param mode
        The sizing mode.
    */
    void SetWidth(Grid::GridLength width);

    /*
        @summary
        Returns the width assigned to this column.
    */
    Grid::GridLength GetWidth() const;

    /*
        @summary
        Returns the minimum width of this column.
    */
    double GetMinWidth() const;

    /*
        @summary
        Sets the minimum width of this column.

        @param width
        The minimum width.
    */
    void SetMinWidth(double width);

    /*
        @summary
        Returns the maximum width of this column.
    */
    double GetMaxWidth() const;

    /*
        @summary
        Sets the maximum width of this column.

        @param width
        The maximum width.
    */
    void SetMaxWidth(double width);

    /*
        @summary
        Sets the sizing mode for this column.

        @param mode
        The sizing mode to apply.
    */
    void SetMode(int mode);

    /*
        @summary
        Gets the Mode of this column.

        @return
        The sizing mode as an int (cast from SizeMode enum).
    */
    int GetMode() const;

protected:
    /*
        @summary
        Notifies owning Grids when the column width changes.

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
