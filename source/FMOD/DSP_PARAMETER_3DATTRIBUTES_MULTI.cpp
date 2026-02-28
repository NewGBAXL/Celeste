#include "FMOD/DSP_PARAMETER_3DATTRIBUTES_MULTI.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(3142228018u, ::FMOD::DSP_PARAMETER_3DATTRIBUTES_MULTI, ThisTypeBaseTypesInfo);

DSP_PARAMETER_3DATTRIBUTES_MULTI::DSP_PARAMETER_3DATTRIBUTES_MULTI() : numlisteners(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DSP_PARAMETER_3DATTRIBUTES_MULTI::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::DSP_PARAMETER_3DATTRIBUTES_MULTI::relative", this->relative);
    result.Add("FMOD::DSP_PARAMETER_3DATTRIBUTES_MULTI::weight", this->weight);
    result.Add("FMOD::DSP_PARAMETER_3DATTRIBUTES_MULTI::absolute", this->absolute);
}
#endif

} // namespace FMOD
