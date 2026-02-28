#pragma once

#include <system/enum_helpers.h>
#include <cstdint>

namespace FMOD {

// Token: 0x0200003C RID: 60
enum class DRIVER_STATE : uint32_t
{
    CONNECTED = 1U,
    DEFAULT = 2U
};

DECLARE_ENUM_OPERATORS(FMOD::DRIVER_STATE);
DECLARE_USING_GLOBAL_OPERATORS

} // namespace FMOD

DECLARE_USING_ENUM_OPERATORS(FMOD);



