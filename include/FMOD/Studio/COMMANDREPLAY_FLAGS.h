#pragma once

#include <system/enum_helpers.h>
#include <cstdint>

namespace FMOD {

namespace Studio {

// Token: 0x020000D1 RID: 209
enum class COMMANDREPLAY_FLAGS : uint32_t
{
    NORMAL = 0U,
    SKIP_CLEANUP = 1U,
    FAST_FORWARD = 2U,
    SKIP_BANK_LOAD = 4U
};

DECLARE_ENUM_OPERATORS(FMOD::Studio::COMMANDREPLAY_FLAGS);
DECLARE_USING_GLOBAL_OPERATORS

} // namespace Studio
} // namespace FMOD

DECLARE_USING_ENUM_OPERATORS(FMOD::Studio);



