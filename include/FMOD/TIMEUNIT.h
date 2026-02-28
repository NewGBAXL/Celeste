#pragma once

#include <system/enum_helpers.h>
#include <cstdint>

namespace FMOD {

// Token: 0x02000036 RID: 54
enum class TIMEUNIT : uint32_t
{
    MS = 1U,
    PCM = 2U,
    PCMBYTES = 4U,
    RAWBYTES = 8U,
    PCMFRACTION = 16U,
    MODORDER = 256U,
    MODROW = 512U,
    MODPATTERN = 1024U
};

DECLARE_ENUM_OPERATORS(FMOD::TIMEUNIT);
DECLARE_USING_GLOBAL_OPERATORS

} // namespace FMOD

DECLARE_USING_ENUM_OPERATORS(FMOD);



