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

#include <string>
#include <NeoWPF/UI/Controls/Base/ToggleBase/ToggleBase.h>

namespace NeoWPF::UI {

/*
    @summary
    Provides mutually exclusive checked state for grouped toggle controls.

    @details
    Grouped controls use the visual tree as their group scope. Derived controls
    can override IsGroupedPeer to restrict which controls participate in a group.
*/
class GroupedToggleBase : public ToggleBase {
public:
    static const Properties::DependencyProperty& GroupNameProperty();

    GroupedToggleBase();
    ~GroupedToggleBase() override = default;

    /*
        @summary
        Sets the checked state while maintaining the group selection.

        @param value
        True to select this control.
    */
    void SetChecked(bool value) noexcept override;

    /*
        @summary
        Sets the name used to group mutually exclusive controls.

        @param groupName
        Group identifier.
    */
    void SetGroupName(const std::wstring& groupName);
    /*
        @summary
        Returns the name used to group mutually exclusive controls.
    */
    const std::wstring& GetGroupName() const noexcept { return m_groupName; }

protected:
    /*
        @summary
        Determines whether a visual participates as a peer in this group.

        @internal
    */
    virtual bool IsGroupedPeer(const Visual* visual) const noexcept;
    /*
        @summary
        Handles a grouped peer becoming unchecked.

        @internal
    */
    virtual void OnGroupedPeerUnchecked(GroupedToggleBase* peer) noexcept;

private:
    void UncheckGroupedPeers() noexcept;

    std::wstring m_groupName;
    bool m_isUpdatingGroup = false;
};

}