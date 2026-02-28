#include "FMOD/DSP_PARAMETER_FLOAT_MAPPING.h"

#include "FMOD/DSP_PARAMETER_FLOAT_MAPPING_TYPE.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(2091700251u, ::FMOD::DSP_PARAMETER_FLOAT_MAPPING, ThisTypeBaseTypesInfo);

DSP_PARAMETER_FLOAT_MAPPING::DSP_PARAMETER_FLOAT_MAPPING() : type(((FMOD::DSP_PARAMETER_FLOAT_MAPPING_TYPE)0))
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DSP_PARAMETER_FLOAT_MAPPING::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::DSP_PARAMETER_FLOAT_MAPPING::type", this->type);
    result.Add("FMOD::DSP_PARAMETER_FLOAT_MAPPING::piecewiselinearmapping", this->piecewiselinearmapping);
}
#endif

} // namespace FMOD
