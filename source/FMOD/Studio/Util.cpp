#include "FMOD/Studio/Util.h"

#include <system/text/encoding.h>
#include <system/guid.h>

#include "FMOD/RESULT.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(3843395508u, ::FMOD::Studio::Util, ThisTypeBaseTypesInfo);

RESULT Util::ParseID(System::String idString, System::Guid& id)
{
    return Util::FMOD_Studio_ParseID(System::Text::Encoding::get_UTF8()->GetBytes(idString + u"\u0000"), id);
}

RESULT Util::FMOD_Studio_ParseID(System::ArrayPtr<uint8_t> idString, System::Guid& id)
{
}

} // namespace Studio
} // namespace FMOD
