#pragma once

#include <system/enum_helpers.h>
#include <cstdint>

namespace FMOD {

namespace Studio {

// Token: 0x020000C0 RID: 192
enum class SYSTEM_CALLBACK_TYPE : uint32_t
{
    PREUPDATE = 1U,
    POSTUPDATE = 2U,
    BANK_UNLOAD = 4U,
    ALL = 4294967295U
};

DECLARE_ENUM_OPERATORS(FMOD::Studio::SYSTEM_CALLBACK_TYPE);
DECLARE_USING_GLOBAL_OPERATORS

} // namespace Studio
} // namespace FMOD

DECLARE_USING_ENUM_OPERATORS(FMOD::Studio);



