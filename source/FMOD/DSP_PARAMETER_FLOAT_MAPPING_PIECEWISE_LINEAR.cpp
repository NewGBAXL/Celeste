#include "FMOD/DSP_PARAMETER_FLOAT_MAPPING_PIECEWISE_LINEAR.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(3920246262u, ::FMOD::DSP_PARAMETER_FLOAT_MAPPING_PIECEWISE_LINEAR, ThisTypeBaseTypesInfo);

DSP_PARAMETER_FLOAT_MAPPING_PIECEWISE_LINEAR::DSP_PARAMETER_FLOAT_MAPPING_PIECEWISE_LINEAR() : numpoints(0)
    , pointparamvalues(IntPtrZero), pointpositions(IntPtrZero)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DSP_PARAMETER_FLOAT_MAPPING_PIECEWISE_LINEAR::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::DSP_PARAMETER_FLOAT_MAPPING_PIECEWISE_LINEAR::pointparamvalues", this->pointparamvalues);
    result.Add("FMOD::DSP_PARAMETER_FLOAT_MAPPING_PIECEWISE_LINEAR::pointpositions", this->pointpositions);
}
#endif

} // namespace FMOD
