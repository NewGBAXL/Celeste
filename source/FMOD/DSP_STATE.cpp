#include "FMOD/DSP_STATE.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(275336535u, ::FMOD::DSP_STATE, ThisTypeBaseTypesInfo);

DSP_STATE::DSP_STATE() : instance(IntPtrZero), plugindata(IntPtrZero), channelmask(0), source_speakermode(0)
    , sidechaindata(IntPtrZero), sidechainchannels(0), functions(IntPtrZero), systemobject(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DSP_STATE::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::DSP_STATE::instance", this->instance);
    result.Add("FMOD::DSP_STATE::plugindata", this->plugindata);
    result.Add("FMOD::DSP_STATE::sidechaindata", this->sidechaindata);
    result.Add("FMOD::DSP_STATE::functions", this->functions);
}
#endif

} // namespace FMOD
