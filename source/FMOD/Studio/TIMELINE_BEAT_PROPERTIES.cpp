#include "FMOD/Studio/TIMELINE_BEAT_PROPERTIES.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(979890288u, ::FMOD::Studio::TIMELINE_BEAT_PROPERTIES, ThisTypeBaseTypesInfo);

TIMELINE_BEAT_PROPERTIES::TIMELINE_BEAT_PROPERTIES() : bar(0), beat(0), position(0), tempo(0), timesignatureupper(0)
    , timesignaturelower(0)
{
}

} // namespace Studio
} // namespace FMOD
