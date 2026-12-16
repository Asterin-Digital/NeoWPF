/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

#include <NeoWPF/UI/Layout/Placement/Orientation.h>

namespace NeoWPF::UI {

namespace {

int GetMainAxisExtent(int width, int height, Orientation orientation)
{
    return orientation == Orientation::Horizontal ? width : height;
}

int GetCrossAxisExtent(int width, int height, Orientation orientation)
{
    return orientation == Orientation::Horizontal ? height : width;
}

}

int GetMajorAxisSize(int width, int height, Orientation orientation)
{
    return GetMainAxisExtent(width, height, orientation);
}

int GetMinorAxisSize(int width, int height, Orientation orientation)
{
    return GetCrossAxisExtent(width, height, orientation);
}

}
