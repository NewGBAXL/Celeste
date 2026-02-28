#include "FMOD/Studio/COMMAND_INFO.h"

#include "FMOD/Studio/INSTANCETYPE.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(3236173268u, ::FMOD::Studio::COMMAND_INFO, ThisTypeBaseTypesInfo);

COMMAND_INFO::COMMAND_INFO() : parentcommandindex(0), framenumber(0), frametime(0)
    , instancetype(((FMOD::Studio::INSTANCETYPE)0)), outputtype(((FMOD::Studio::INSTANCETYPE)0)), instancehandle(0)
    , outputhandle(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void COMMAND_INFO::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::Studio::COMMAND_INFO::instancetype", this->instancetype);
    result.Add("FMOD::Studio::COMMAND_INFO::outputtype", this->outputtype);
}
#endif

} // namespace Studio
} // namespace FMOD
