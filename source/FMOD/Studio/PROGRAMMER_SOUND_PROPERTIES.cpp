#include "FMOD/Studio/PROGRAMMER_SOUND_PROPERTIES.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(3635598586u, ::FMOD::Studio::PROGRAMMER_SOUND_PROPERTIES, ThisTypeBaseTypesInfo);

PROGRAMMER_SOUND_PROPERTIES::PROGRAMMER_SOUND_PROPERTIES() : sound(IntPtrZero), subsoundIndex(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PROGRAMMER_SOUND_PROPERTIES::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::Studio::PROGRAMMER_SOUND_PROPERTIES::sound", this->sound);
}
#endif

} // namespace Studio
} // namespace FMOD
