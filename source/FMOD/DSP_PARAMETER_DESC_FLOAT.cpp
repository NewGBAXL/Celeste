#include "FMOD/DSP_PARAMETER_DESC_FLOAT.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(4226778398u, ::FMOD::DSP_PARAMETER_DESC_FLOAT, ThisTypeBaseTypesInfo);

DSP_PARAMETER_DESC_FLOAT::DSP_PARAMETER_DESC_FLOAT() : min(0), max(0), defaultval(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DSP_PARAMETER_DESC_FLOAT::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::DSP_PARAMETER_DESC_FLOAT::mapping", this->mapping);
}
#endif

} // namespace FMOD
