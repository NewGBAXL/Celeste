#include "FMOD/DSP_PARAMETER_DESC_INT.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(2819692881u, ::FMOD::DSP_PARAMETER_DESC_INT, ThisTypeBaseTypesInfo);

DSP_PARAMETER_DESC_INT::DSP_PARAMETER_DESC_INT() : min(0), max(0), defaultval(0), goestoinf(false)
    , valuenames(IntPtrZero)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DSP_PARAMETER_DESC_INT::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::DSP_PARAMETER_DESC_INT::valuenames", this->valuenames);
}
#endif

} // namespace FMOD
