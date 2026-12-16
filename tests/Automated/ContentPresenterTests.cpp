/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <gtest/gtest.h>

#include <any>

#include <NeoWPF/UI/Content/ContentPresenter.h>
#include <NeoWPF/UI/Controls/Text/TextBlock.h>

TEST(ContentPresenterTests, SetContentData_AttachesDerivedUIElementSharedPointerAsContent)
{
    auto presenter = std::make_shared<NeoWPF::UI::Content::ContentPresenter>();
    auto content = std::make_shared<NeoWPF::UI::TextBlock>(L"content");

    presenter->SetContentData(content);
    presenter->Measure(100.0, 100.0);

    EXPECT_EQ(content->GetParent(), presenter.get());
}
