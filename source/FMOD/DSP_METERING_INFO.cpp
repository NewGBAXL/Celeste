#include "FMOD/DSP_METERING_INFO.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(1666712314u, ::FMOD::DSP_METERING_INFO, ThisTypeBaseTypesInfo);

DSP_METERING_INFO::DSP_METERING_INFO() : numsamples(0), numchannels(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DSP_METERING_INFO::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::DSP_METERING_INFO::peaklevel", this->peaklevel);
    result.Add("FMOD::DSP_METERING_INFO::rmslevel", this->rmslevel);
}
#endif

} // namespace FMOD
