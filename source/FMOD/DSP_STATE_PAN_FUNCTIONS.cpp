#include "FMOD/DSP_STATE_PAN_FUNCTIONS.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(3276811601u, ::FMOD::DSP_STATE_PAN_FUNCTIONS, ThisTypeBaseTypesInfo);

DSP_STATE_PAN_FUNCTIONS::DSP_STATE_PAN_FUNCTIONS()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DSP_STATE_PAN_FUNCTIONS::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::DSP_STATE_PAN_FUNCTIONS::summonomatrix", this->summonomatrix);
    result.Add("FMOD::DSP_STATE_PAN_FUNCTIONS::sumstereomatrix", this->sumstereomatrix);
    result.Add("FMOD::DSP_STATE_PAN_FUNCTIONS::sumsurroundmatrix", this->sumsurroundmatrix);
    result.Add("FMOD::DSP_STATE_PAN_FUNCTIONS::summonotosurroundmatrix", this->summonotosurroundmatrix);
    result.Add("FMOD::DSP_STATE_PAN_FUNCTIONS::sumstereotosurroundmatrix", this->sumstereotosurroundmatrix);
    result.Add("FMOD::DSP_STATE_PAN_FUNCTIONS::getrolloffgain", this->getrolloffgain);
}
#endif

} // namespace FMOD
