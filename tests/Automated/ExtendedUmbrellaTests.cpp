/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/NeoWPFx.h>

#include <tuple>
#include <type_traits>

using ExtendedTypes = std::tuple<
    Window,
    Thickness,
    SizeMode,
    Canvas,
    Orientation,
    RowDefinition,
    ColumnDefinition,
    GridLength,
    CornerRadius,
    Point,
    UIElement,
    FrameworkElement,
    Visual,
    Control,
    Color,
    Brush,
    SolidColorBrush,
    SolidBrush,
    Panel,
    StackPanel,
    Grid,
    Border,
    TextBlock,
    TextBox,
    Image,
    HorizontalAlignment,
    VerticalAlignment,
    Button,
    Checkbox,
    RadioButton,
    ItemsControl,
    ScrollViewer,
    ContentControl,
    ContentPresenter,
    ScrollBar,
    Slider,
    ToggleSwitch,
    ListBox,
    ListBoxItem,
    Popup,
    PopupPlacement,
    TextWrapping,
    FontStyle,
    FontWeight,
    SelectionMode,
    LaunchContext,
    KeyboardEventArgs,
    RoutedEventArgs,
    PointerPhase,
    PointerDeviceType,
    Storyboard,
    DoubleAnimation,
    Style,
    Setter,
    Trigger,
    DataTrigger,
    EventTrigger,
    Paint>;

using ExtendedNamespaceTypes = std::tuple<
    Triggers::Trigger,
    Styling::Style,
    Animation::Storyboard,
    Themes::ThemeManager,
    Capabilities::Capability,
    Input::Key,
    Threading::BackgroundExecutor,
    Services::Clipboard,
    Locales::Culture,
    Dev::Level>;

using NewBrushResult = decltype(New<SolidBrush>(0xFF1E1E1Eu));

static_assert(std::is_same_v<Window, NeoWPF::UI::Window>);
static_assert(std::is_same_v<NeoWPF::Window, NeoWPF::UI::Window>);
static_assert(std::is_same_v<GridLength, NeoWPF::UI::Grid::GridLength>);
static_assert(std::is_same_v<NewBrushResult, std::shared_ptr<SolidBrush>>);
static_assert(std::tuple_size_v<ExtendedTypes> > 0);
static_assert(std::tuple_size_v<ExtendedNamespaceTypes> > 0);
