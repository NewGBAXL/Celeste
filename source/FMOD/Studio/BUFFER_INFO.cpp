#include "FMOD/Studio/BUFFER_INFO.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(1174964795u, ::FMOD::Studio::BUFFER_INFO, ThisTypeBaseTypesInfo);

BUFFER_INFO::BUFFER_INFO() : currentusage(0), peakusage(0), capacity(0), stallcount(0), stalltime(0)
{
}

} // namespace Studio
} // namespace FMOD
