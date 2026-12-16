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

#include <NeoWPF/UI/Localization/Culture.h>
#include <NeoWPF/UI/Localization/LocaleTable.h>
#include <NeoWPF/Core/Events/Notification.h>

#include <mutex>
#include <shared_mutex>
#include <string>
#include <functional>
#include <unordered_map>

namespace NeoWPF::UI::Localization {

/*
    @summary
    Defines how unresolved localization keys are represented.
*/
enum class MissingKeyPolicy {
    Marker,
    Empty,
    Key
};

/*
    @summary
    Stores locale tables and resolves localized strings.
*/
class LocalizationManager {
public:
    /*
        @summary
        Returns the localization manager singleton.
    */
    static LocalizationManager& Get();
    /*
        @summary
        Returns the localization manager singleton.
    */
    static LocalizationManager& Instance() { return Get(); }

    /*
        @summary
        Registers one application-owned translation table.
    */
    bool RegisterTable(const LocaleTable& table);

    /*
        @summary
        Replaces the translation table for a culture.
    */
    bool ReplaceTable(const LocaleTable& table);

    /*
        @summary
        Removes the translation table for a culture.
    */
    bool RemoveTable(const Culture& culture);

    /*
        @summary
        Removes all registered tables and resets locale configuration.
    */
    void Clear();

    /*
        @summary
        Sets the active locale and refreshes attached localization expressions.

        @param culture
        The locale to activate.
    */
    bool SetActiveLocale(const Culture& culture);

    /*
        @summary
        Sets the active locale by culture string and refreshes attached localization expressions.

        @param culture
        Culture identifier to activate.
    */
    bool SetActiveLocale(const std::wstring& culture);

    /*
        @summary
        Returns the active locale.
    */
    Culture GetActiveLocale() const;

    /*
        @summary
        Sets the locale used when the active locale has no matching translation.

        @param culture
        The fallback locale to use.
    */
    bool SetFallbackLocale(const Culture& culture);

    /*
        @summary
        Sets the fallback locale by culture string when the active locale has no matching translation.

        @param culture
        Culture identifier to use as fallback.
    */
    bool SetFallbackLocale(const std::wstring& culture);

    /*
        @summary
        Returns the configured fallback locale.
    */
    Culture GetFallbackLocale() const;

    /*
        @summary
        Removes the configured fallback locale.
    */
    void ClearFallbackLocale();

    /*
        @summary
        Sets the behavior used when a key cannot be resolved.
    */
    void SetMissingKeyPolicy(MissingKeyPolicy policy);

    /*
        @summary
        Returns the current missing-key policy.
    */
    MissingKeyPolicy GetMissingKeyPolicy() const;

    /*
        @summary
        Attempts to resolve a localized string.

        @param key
        The application-owned localization key.

        @param value
        Receives the resolved string when the key is found.

        @returns
        `true` when a translation was found.
    */
    bool TryResolve(const std::wstring& key, std::wstring& value) const;

    /*
        @summary
        Resolves a localized string using the active locale and fallback rules.
    */
    std::wstring Resolve(const std::wstring& key) const;

    /*
        @summary
        Notifies subscribers that localization state has changed.

        @internal
    */
    void NotifyLocaleChanged();

    /*
        @summary
        Subscribes to localization changes.

        @param handler
        Callback invoked after localization state changes.

        @returns
        The subscription identifier, or zero for an invalid handler.
    */
    std::size_t Subscribe(std::function<void()> handler);

    /*
        @summary
        Removes a localization-change subscription.
    */
    void Unsubscribe(std::size_t subscriptionId);

private:
    LocalizationManager() = default;

    bool SetTable(const LocaleTable& table, bool replace);
    bool TryResolveLocked(const std::wstring& key, std::wstring& value) const;
    void NotifySubscribers() const;

    mutable std::shared_mutex m_mutex;
    std::unordered_map<std::wstring, LocaleTable> m_tables;
    Culture m_activeLocale;
    Culture m_fallbackLocale;
    MissingKeyPolicy m_missingKeyPolicy = MissingKeyPolicy::Marker;
    NeoWPF::Core::Notification<> m_notifications;
};

}
