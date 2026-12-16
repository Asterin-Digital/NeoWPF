/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#pragma once

/*
    Application-side extended umbrella for people who want to use shorter names.
    If you don't need shorter names include NeoWPF.h

    Alsoo please don't rename this to something else, I want NeoWPFx.h because it's short, regardless if it technically violates ApiRules.md
*/

#include <NeoWPF/NeoWPF.h>

#ifndef NEOWPF_NO_GLOBAL_USINGS
using NeoWPF::Window;

using NeoWPF::Thickness;
using NeoWPF::SizeMode;
using NeoWPF::Canvas;
using NeoWPF::Orientation;
using NeoWPF::RowDefinition;
using NeoWPF::ColumnDefinition;
using NeoWPF::GridLength;
using NeoWPF::CornerRadius;
using NeoWPF::Point;

using NeoWPF::UIElement;
using NeoWPF::FrameworkElement;
using NeoWPF::Visual;
using NeoWPF::Control;

using NeoWPF::Color;
using NeoWPF::Brush;
using NeoWPF::SolidColorBrush;
using NeoWPF::SolidBrush;

using NeoWPF::Panel;
using NeoWPF::StackPanel;
using NeoWPF::Grid;
using NeoWPF::Border;
using NeoWPF::TextBlock;
using NeoWPF::TextBox;
using NeoWPF::Image;
using NeoWPF::HorizontalAlignment;
using NeoWPF::VerticalAlignment;
using NeoWPF::Button;
using NeoWPF::Checkbox;
using NeoWPF::RadioButton;
using NeoWPF::ItemsControl;
using NeoWPF::ScrollViewer;
using NeoWPF::ContentControl;
using NeoWPF::ContentPresenter;
using NeoWPF::ScrollBar;
using NeoWPF::Slider;
using NeoWPF::ToggleSwitch;
using NeoWPF::ListBox;
using NeoWPF::ListBoxItem;
using NeoWPF::Popup;
using NeoWPF::PopupPlacement;

using NeoWPF::TextWrapping;
using NeoWPF::FontStyle;
using NeoWPF::FontWeight;
using NeoWPF::SelectionMode;

using NeoWPF::LaunchContext;

using NeoWPF::KeyboardEventArgs;
using NeoWPF::RoutedEventArgs;
using NeoWPF::PointerPhase;
using NeoWPF::PointerDeviceType;

using NeoWPF::Storyboard;
using NeoWPF::DoubleAnimation;
using NeoWPF::Style;
using NeoWPF::Setter;
using NeoWPF::Trigger;
using NeoWPF::DataTrigger;
using NeoWPF::EventTrigger;

using NeoWPF::Paint;

namespace Triggers = NeoWPF::Triggers;
namespace Styling = NeoWPF::Styling;
namespace Animation = NeoWPF::Animation;
namespace Themes = NeoWPF::Themes;
namespace Capabilities = NeoWPF::Capabilities;
namespace Input = NeoWPF::Input;
namespace Threading = NeoWPF::Threading;
namespace Services = NeoWPF::Services;
namespace Locales = NeoWPF::Locales;
namespace Dev = NeoWPF::Dev;
#endif
