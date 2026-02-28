#include "FMOD/Studio/CPU_USAGE.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(3628326616u, ::FMOD::Studio::CPU_USAGE, ThisTypeBaseTypesInfo);

CPU_USAGE::CPU_USAGE() : dspusage(0), streamusage(0), geometryusage(0), updateusage(0), studiousage(0)
{
}

} // namespace Studio
} // namespace FMOD
