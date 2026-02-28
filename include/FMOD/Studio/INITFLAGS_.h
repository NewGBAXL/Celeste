#pragma once

#include <system/enum_helpers.h>
#include <cstdint>

namespace FMOD {

namespace Studio {

// Token: 0x020000CE RID: 206
enum class INITFLAGS : uint32_t
{
    NORMAL = 0U,
    LIVEUPDATE = 1U,
    ALLOW_MISSING_PLUGINS = 2U,
    SYNCHRONOUS_UPDATE = 4U,
    DEFERRED_CALLBACKS = 8U,
    LOAD_FROM_UPDATE = 16U
};

DECLARE_ENUM_OPERATORS(FMOD::Studio::INITFLAGS);
DECLARE_USING_GLOBAL_OPERATORS

} // namespace Studio
} // namespace FMOD

DECLARE_USING_ENUM_OPERATORS(FMOD::Studio);



