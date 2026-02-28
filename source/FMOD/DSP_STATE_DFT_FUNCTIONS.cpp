#include "FMOD/DSP_STATE_DFT_FUNCTIONS.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(3591208966u, ::FMOD::DSP_STATE_DFT_FUNCTIONS, ThisTypeBaseTypesInfo);

DSP_STATE_DFT_FUNCTIONS::DSP_STATE_DFT_FUNCTIONS()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DSP_STATE_DFT_FUNCTIONS::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::DSP_STATE_DFT_FUNCTIONS::fftreal", this->fftreal);
    result.Add("FMOD::DSP_STATE_DFT_FUNCTIONS::inversefftreal", this->inversefftreal);
}
#endif

} // namespace FMOD
