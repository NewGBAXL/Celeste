#include "FMOD/DSP_STATE_FUNCTIONS.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(2661965779u, ::FMOD::DSP_STATE_FUNCTIONS, ThisTypeBaseTypesInfo);

DSP_STATE_FUNCTIONS::DSP_STATE_FUNCTIONS() : dft(IntPtrZero), pan(IntPtrZero)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DSP_STATE_FUNCTIONS::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::DSP_STATE_FUNCTIONS::alloc", this->alloc);
    result.Add("FMOD::DSP_STATE_FUNCTIONS::realloc", this->realloc);
    result.Add("FMOD::DSP_STATE_FUNCTIONS::free", this->free);
    result.Add("FMOD::DSP_STATE_FUNCTIONS::getsamplerate", this->getsamplerate);
    result.Add("FMOD::DSP_STATE_FUNCTIONS::getblocksize", this->getblocksize);
    result.Add("FMOD::DSP_STATE_FUNCTIONS::dft", this->dft);
    result.Add("FMOD::DSP_STATE_FUNCTIONS::pan", this->pan);
    result.Add("FMOD::DSP_STATE_FUNCTIONS::getspeakermode", this->getspeakermode);
    result.Add("FMOD::DSP_STATE_FUNCTIONS::getclock", this->getclock);
    result.Add("FMOD::DSP_STATE_FUNCTIONS::getlistenerattributes", this->getlistenerattributes);
    result.Add("FMOD::DSP_STATE_FUNCTIONS::log", this->log);
    result.Add("FMOD::DSP_STATE_FUNCTIONS::getuserdata", this->getuserdata);
}
#endif

} // namespace FMOD
