#include "FMOD/Studio/PARAMETER_DESCRIPTION.h"

#include "FMOD/Studio/PARAMETER_TYPE.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(188513460u, ::FMOD::Studio::PARAMETER_DESCRIPTION, ThisTypeBaseTypesInfo);

PARAMETER_DESCRIPTION::PARAMETER_DESCRIPTION() : index(0), minimum(0), maximum(0), defaultvalue(0)
    , type(((FMOD::Studio::PARAMETER_TYPE)0))
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PARAMETER_DESCRIPTION::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::Studio::PARAMETER_DESCRIPTION::type", this->type);
}
#endif

} // namespace Studio
} // namespace FMOD
