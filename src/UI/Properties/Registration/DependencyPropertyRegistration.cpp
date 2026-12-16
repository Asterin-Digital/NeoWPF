/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Properties/Registration/DependencyPropertyRegistration.h>

namespace NeoWPF::UI::Properties {

void RegisterCoreControlProperties() {
    RegisterBrushProperties();
    RegisterSolidColorBrushProperties();
    RegisterGradientStopProperties();
    RegisterGradientBrushProperties();
    RegisterLinearGradientBrushProperties();
    RegisterRadialGradientBrushProperties();
    RegisterUIElementProperties();
    RegisterFrameworkElementProperties();
    RegisterControlProperties();
    RegisterContentControlProperties();
    RegisterButtonBaseProperties();
    RegisterToggleBaseProperties();
    RegisterGroupedToggleBaseProperties();
    RegisterWindowProperties();
    RegisterApplicationProperties();
    RegisterButtonProperties();
    RegisterRangeBaseProperties();
    RegisterThumbProperties();
    RegisterCheckboxProperties();
    RegisterToggleSwitchProperties();
    RegisterRadioButtonProperties();
    RegisterItemsControlProperties();
    RegisterSelectorProperties();
    RegisterComboBoxProperties();
    RegisterComboBoxItemProperties();
    RegisterPopupProperties();
    RegisterListBoxProperties();
    RegisterListBoxItemProperties();
    RegisterScrollBarProperties();
    RegisterSliderProperties();
    RegisterProgressBarProperties();
    RegisterProgressRingProperties();
    RegisterTextBlockProperties();
    RegisterTextBoxProperties();
    RegisterImageProperties();
    RegisterBorderProperties();
    RegisterPanelProperties();
    RegisterUniformGridProperties();
    RegisterCanvasProperties();
    RegisterGridProperties();
    RegisterRowDefinitionProperties();
    RegisterColumnDefinitionProperties();
    RegisterScrollViewerProperties();
    RegisterStyleProperties();
    RegisterLocaleStringProperties();
    RegisterLocaleTableProperties();
}

}
