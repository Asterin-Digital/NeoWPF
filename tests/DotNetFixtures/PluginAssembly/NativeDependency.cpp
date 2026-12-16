/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#if defined(_WIN32)
#define NEO_WPF_EXPORT __declspec(dllexport)
#else
#define NEO_WPF_EXPORT __attribute__((visibility("default")))
#endif

extern "C" NEO_WPF_EXPORT int AddSeven(int value)
{
    return value + 7;
}