#include "COMMAND_INFO_INTERNAL.h"

#include "FMOD/Studio/MarshallingHelper.h"
#include "FMOD/Studio/INSTANCETYPE.h"
#include "FMOD/Studio/COMMAND_INFO.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(4105178888u, ::FMOD::Studio::COMMAND_INFO_INTERNAL, ThisTypeBaseTypesInfo);

COMMAND_INFO COMMAND_INFO_INTERNAL::createPublic()
{
    return [&]{ auto tmp_0 = COMMAND_INFO(); tmp_0.commandname = MarshallingHelper::stringFromNativeUtf8((*this).commandname); tmp_0.parentcommandindex = (*this).parentcommandindex; tmp_0.framenumber = (*this).framenumber; tmp_0.frametime = (*this).frametime; tmp_0.instancetype = (*this).instancetype; tmp_0.outputtype = (*this).outputtype; tmp_0.instancehandle = (*this).instancehandle; tmp_0.outputhandle = (*this).outputhandle; return tmp_0; }();
}

COMMAND_INFO_INTERNAL::COMMAND_INFO_INTERNAL() : commandname(IntPtrZero), parentcommandindex(0), framenumber(0)
    , frametime(0), instancetype(((FMOD::Studio::INSTANCETYPE)0)), outputtype(((FMOD::Studio::INSTANCETYPE)0))
    , instancehandle(0), outputhandle(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void COMMAND_INFO_INTERNAL::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::Studio::COMMAND_INFO_INTERNAL::commandname", this->commandname);
    result.Add("FMOD::Studio::COMMAND_INFO_INTERNAL::instancetype", this->instancetype);
    result.Add("FMOD::Studio::COMMAND_INFO_INTERNAL::outputtype", this->outputtype);
}
#endif

} // namespace Studio
} // namespace FMOD
