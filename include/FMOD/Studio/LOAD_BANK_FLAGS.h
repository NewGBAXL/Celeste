#pragma once

#include <system/enum_helpers.h>
#include <cstdint>

namespace FMOD {

namespace Studio {

// Token: 0x020000CF RID: 207
enum class LOAD_BANK_FLAGS : uint32_t
{
    NORMAL = 0U,
    NONBLOCKING = 1U,
    DECOMPRESS_SAMPLES = 2U
};

DECLARE_ENUM_OPERATORS(FMOD::Studio::LOAD_BANK_FLAGS);
DECLARE_USING_GLOBAL_OPERATORS

} // namespace Studio
} // namespace FMOD

DECLARE_USING_ENUM_OPERATORS(FMOD::Studio);



