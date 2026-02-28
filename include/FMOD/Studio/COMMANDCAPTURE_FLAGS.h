#pragma once

#include <system/enum_helpers.h>
#include <cstdint>

namespace FMOD {

namespace Studio {

// Token: 0x020000D0 RID: 208
enum class COMMANDCAPTURE_FLAGS : uint32_t
{
    NORMAL = 0U,
    FILEFLUSH = 1U,
    SKIP_INITIAL_STATE = 2U
};

DECLARE_ENUM_OPERATORS(FMOD::Studio::COMMANDCAPTURE_FLAGS);
DECLARE_USING_GLOBAL_OPERATORS

} // namespace Studio
} // namespace FMOD

DECLARE_USING_ENUM_OPERATORS(FMOD::Studio);



