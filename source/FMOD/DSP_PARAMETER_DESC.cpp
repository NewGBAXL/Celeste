#include "FMOD/DSP_PARAMETER_DESC.h"

#include "FMOD/DSP_PARAMETER_TYPE.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(766829601u, ::FMOD::DSP_PARAMETER_DESC, ThisTypeBaseTypesInfo);

DSP_PARAMETER_DESC::DSP_PARAMETER_DESC() : type(((FMOD::DSP_PARAMETER_TYPE)0))
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DSP_PARAMETER_DESC::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::DSP_PARAMETER_DESC::type", this->type);
    result.Add("FMOD::DSP_PARAMETER_DESC::name", this->name);
    result.Add("FMOD::DSP_PARAMETER_DESC::label", this->label);
    result.Add("FMOD::DSP_PARAMETER_DESC::desc", this->desc);
}
#endif

} // namespace FMOD
