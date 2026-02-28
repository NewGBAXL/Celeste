#include "FMOD/Studio/BUFFER_USAGE.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(3683466516u, ::FMOD::Studio::BUFFER_USAGE, ThisTypeBaseTypesInfo);

BUFFER_USAGE::BUFFER_USAGE()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BUFFER_USAGE::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::Studio::BUFFER_USAGE::studiocommandqueue", this->studiocommandqueue);
    result.Add("FMOD::Studio::BUFFER_USAGE::studiohandle", this->studiohandle);
}
#endif

} // namespace Studio
} // namespace FMOD
