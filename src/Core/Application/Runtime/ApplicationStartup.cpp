/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/Core/Application/ApplicationInternal.h>
#include <NeoWPF/Core/Application/Application.h>
#include <NeoWPF/Diagnostics/Logger.h>
#include <NeoWPF/Diagnostics/VisualTreeDumper.h>
#include <NeoWPF/UI/Core/Element/Visual.h>

namespace NeoWPF::Core {

void DumpTree(const NeoWPF::Diagnostics::VisualTreeDumpOptions& options)
{
    auto& appState = GetAppState();
    if (appState.windowSessions.empty()) {
        NeoWPF::Diagnostics::LogWarn("No tree to dump, no windows have content attached");
        return;
    }

    for (const auto& windowSession : appState.windowSessions) {
        if (windowSession.windowHost && windowSession.windowHost->GetContent()) {
            auto rootVisual = windowSession.windowHost->GetContent();
            rootVisual->Initialize();
            NeoWPF::Diagnostics::VisualTreeDumper::DumpTree(rootVisual.get(), options);
        }
    }
}

}
