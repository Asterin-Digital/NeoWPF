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

#include <NeoWPF/UI/Core/Element/Control.h>
#include <NeoWPF/UI/Core/Element/IContentAware.h>
#include <any>
#include <memory>
#include <type_traits>

namespace NeoWPF::UI {
class UIElement;
}

namespace NeoWPF::UI::Content {

class ContentPresenter;

/*
    @summary
    Hosts content through a content presenter.
*/
class ContentControl : public NeoWPF::UI::Control, public NeoWPF::UI::IContentAware {
public:
    static const Properties::DependencyProperty& ContentProperty();

    ContentControl();
    ~ContentControl() override;

    /*
        @summary
        Sets a visual as the content.

        @param content
        Content visual.
    */
    void SetContent(const std::shared_ptr<NeoWPF::UI::UIElement>& content);

    /*
        @summary
        Sets content data for the presenter to display.

        @param content
        Content value.
    */
    void SetContentData(const std::any& content);
    /*
        @summary
        Sets a UI element as content.

        @param content
        Content visual.
    */
    template <typename T, std::enable_if_t<std::is_base_of_v<NeoWPF::UI::UIElement, T>, int> = 0>
    void SetContentData(const std::shared_ptr<T>& content)
    {
        SetContentData(std::any(std::static_pointer_cast<NeoWPF::UI::UIElement>(content)));
    }

    /*
        @summary
        Returns the current content value.
    */
    const std::any& GetContent() const noexcept { return m_content; }
    /*
        @summary
        Returns the current content when it is a UI element.
    */
    std::shared_ptr<NeoWPF::UI::UIElement> GetContentElement() const noexcept;
    /*
        @summary
        Removes the current content.
    */
    void ClearContent();

    /*
        @summary
        Sets the presenter used to display the content.

        @param presenter
        Content presenter.
    */
    void SetPresenter(const std::shared_ptr<ContentPresenter>& presenter);

    /*
        @summary
        Returns the presenter used to display the current content.
    */
    const std::shared_ptr<ContentPresenter>& GetPresenter() const noexcept { return m_presenter; }

    /*
        @summary
        Measures the content using the available layout space.

        @internal
    */
    void MeasureOverride(double availableWidth, double availableHeight) override;
    /*
        @summary
        Arranges the content within the final layout size.

        @internal
    */
    void Arrange(double finalWidth, double finalHeight) override;
    /*
        @summary
        Adds the content's drawing operations to a command list.

        @internal
    */
    void BuildRenderCommands(NeoWPF::Rendering::CommandList& commands) override;

    /*
        @summary
        Returns the bounds occupied by the content.
    */
    ContentBounds GetContentBounds() const noexcept override;

private:
    std::any m_content;
    std::shared_ptr<ContentPresenter> m_presenter;
};

}
