#include "FMOD/DSP_PARAMETER_DESC_UNION.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(1357930001u, ::FMOD::DSP_PARAMETER_DESC_UNION, ThisTypeBaseTypesInfo);

DSP_PARAMETER_DESC_UNION::DSP_PARAMETER_DESC_UNION()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DSP_PARAMETER_DESC_UNION::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::DSP_PARAMETER_DESC_UNION::floatdesc", this->floatdesc);
    result.Add("FMOD::DSP_PARAMETER_DESC_UNION::intdesc", this->intdesc);
    result.Add("FMOD::DSP_PARAMETER_DESC_UNION::booldesc", this->booldesc);
    result.Add("FMOD::DSP_PARAMETER_DESC_UNION::datadesc", this->datadesc);
}
#endif

} // namespace FMOD
