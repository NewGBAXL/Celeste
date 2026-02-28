#include "FMOD/DSP_PARAMETER_DESC_BOOL.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(810521672u, ::FMOD::DSP_PARAMETER_DESC_BOOL, ThisTypeBaseTypesInfo);

DSP_PARAMETER_DESC_BOOL::DSP_PARAMETER_DESC_BOOL() : defaultval(false), valuenames(IntPtrZero)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DSP_PARAMETER_DESC_BOOL::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::DSP_PARAMETER_DESC_BOOL::valuenames", this->valuenames);
}
#endif

} // namespace FMOD
