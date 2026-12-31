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

#include <cstdint>

namespace NeoWPF::Platform::Android {

/*
    @summary
    Tracks a retryable pass over registered Android hosts.

    @internal
*/
class AHostRescan final {
public:
    /*
        @summary
        Starts or restarts a pass through the registered host identifiers.

        @param highestHostId
        Highest identifier currently registered.

        @internal
    */
    void Request(std::int64_t highestHostId) noexcept
    {
        m_requested = true;
        m_cursor = 0;
        if (highestHostId > m_limit) {
            m_limit = highestHostId;
        }
    }

    /*
        @summary
        Returns the next registered host identifier in the current pass.

        @param hosts
        Registered hosts keyed by their identifiers.

        @returns
        The next identifier, or zero when the pass is complete.

        @internal
    */
    template <typename HostMap>
    std::int64_t TakeNext(const HostMap& hosts) noexcept
    {
        if (!m_requested) {
            return 0;
        }

        std::int64_t nextHostId = 0;
        for (const auto& [hostId, host] : hosts) {
            (void)host;
            if (hostId > m_cursor &&
                hostId <= m_limit &&
                (nextHostId == 0 || hostId < nextHostId)) {
                nextHostId = hostId;
            }
        }

        if (nextHostId == 0) {
            m_requested = false;
            m_cursor = 0;
            m_limit = 0;
            return 0;
        }

        m_cursor = nextHostId;
        return nextHostId;
    }

    /*
        @summary
        Reports whether a host pass still needs processing.

        @returns
        True when identifiers remain to be visited.

        @internal
    */
    bool IsPending() const noexcept
    {
        return m_requested;
    }

private:
    std::int64_t m_cursor = 0;
    std::int64_t m_limit = 0;
    bool m_requested = false;
};

}
