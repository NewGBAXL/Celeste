#include "FMOD/DSP_BUFFER_ARRAY.h"

#include "FMOD/SPEAKERMODE.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(720097460u, ::FMOD::DSP_BUFFER_ARRAY, ThisTypeBaseTypesInfo);

DSP_BUFFER_ARRAY::DSP_BUFFER_ARRAY() : numbuffers(0), speakermode(((FMOD::SPEAKERMODE)0))
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DSP_BUFFER_ARRAY::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::DSP_BUFFER_ARRAY::buffernumchannels", this->buffernumchannels);
    result.Add("FMOD::DSP_BUFFER_ARRAY::bufferchannelmask", this->bufferchannelmask);
    result.Add("FMOD::DSP_BUFFER_ARRAY::buffers", this->buffers);
    result.Add("FMOD::DSP_BUFFER_ARRAY::speakermode", this->speakermode);
}
#endif

} // namespace FMOD
