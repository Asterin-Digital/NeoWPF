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

#include <NeoWPF/Contracts/IWindowChrome.h>
#include <NeoWPF/UI/Controls/Button/Button.h>
#include <NeoWPF/UI/Controls/Text/TextBlock.h>
#include <NeoWPF/UI/Core/Element/FrameworkElement.h>
#include <NeoWPF/UI/Core/Media/Brush.h>
#include <NeoWPF/UI/Layout/Border/Border.h>
#include <NeoWPF/UI/Layout/Grid/Grid.h>
#include <NeoWPF/UI/Layout/Panel/StackPanel.h>

#include <functional>
#include <memory>
#include <string>

namespace NeoWPF::UI {

/*
    @summary
    Provides a default title bar with window controls.
*/
class DefaultTitleBar : public Border {
public:
    DefaultTitleBar();
    ~DefaultTitleBar() override = default;

    /*
        @summary
        Sets the title bar text.

        @param title
        Title text.
    */
    void SetTitle(const std::wstring& title);

    /*
        @summary
        Returns the current title bar text.
    */
    const std::wstring& GetTitle() const noexcept;

    /*
        @summary
        Sets the title text foreground brush.

            @param brush
            Brush used for the title text and window controls.
    */
        void SetForeground(std::shared_ptr<Brush> brush);

        /*
            @summary
            Returns the foreground brush used for the title text.
        */
        std::shared_ptr<Brush> GetForeground() const;

    /*
        @summary
        Sets the callback for the minimize button.

        @param handler
        Callback invoked when the button is clicked.
    */
    void SetOnMinimizeClicked(std::function<void()> handler);

    /*
        @summary
        Sets the callback for the maximize button.

        @param handler
        Callback invoked when the button is clicked.
    */
    void SetOnMaximizeClicked(std::function<void()> handler);

    /*
        @summary
        Sets the callback for the close button.

        @param handler
        Callback invoked when the button is clicked.
    */
    void SetOnCloseClicked(std::function<void()> handler);

private:
    void ApplyThemeResources();

    std::shared_ptr<Grid> m_root;
    std::shared_ptr<TextBlock> m_titleText;
    std::shared_ptr<Button> m_minimizeButton;
    std::shared_ptr<Button> m_maximizeButton;
    std::shared_ptr<Button> m_closeButton;

    std::function<void()> m_onMinimize;
    std::function<void()> m_onMaximize;
    std::function<void()> m_onClose;

    std::wstring m_title = L"NeoWPF";
    std::shared_ptr<Brush> m_foregroundBrush;
};

}
