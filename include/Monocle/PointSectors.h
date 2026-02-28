#pragma once

#include <system/enum_helpers.h>

namespace Monocle {

// Token: 0x020000EA RID: 234
enum class PointSectors
{
    Center = 0,
    Top = 1,
    Bottom = 2,
    TopLeft = 9,
    TopRight = 5,
    Left = 8,
    Right = 4,
    BottomLeft = 10,
    BottomRight = 6
};

DECLARE_ENUM_OPERATORS(Monocle::PointSectors);
DECLARE_USING_GLOBAL_OPERATORS

} // namespace Monocle

DECLARE_USING_ENUM_OPERATORS(Monocle);



