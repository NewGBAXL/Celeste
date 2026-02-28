#include "FMOD/DSP_PARAMETER_3DATTRIBUTES.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(3187225560u, ::FMOD::DSP_PARAMETER_3DATTRIBUTES, ThisTypeBaseTypesInfo);

DSP_PARAMETER_3DATTRIBUTES::DSP_PARAMETER_3DATTRIBUTES()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DSP_PARAMETER_3DATTRIBUTES::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::DSP_PARAMETER_3DATTRIBUTES::relative", this->relative);
    result.Add("FMOD::DSP_PARAMETER_3DATTRIBUTES::absolute", this->absolute);
}
#endif

} // namespace FMOD
