#include "FMOD/ADVANCEDSETTINGS.h"

#include "FMOD/DSP_RESAMPLER.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(152559329u, ::FMOD::ADVANCEDSETTINGS, ThisTypeBaseTypesInfo);

ADVANCEDSETTINGS::ADVANCEDSETTINGS() : cbSize(0), maxMPEGCodecs(0), maxADPCMCodecs(0), maxXMACodecs(0)
    , maxVorbisCodecs(0), maxAT9Codecs(0), maxFADPCMCodecs(0), maxPCMCodecs(0), ASIONumChannels(0)
    , ASIOChannelList(IntPtrZero), ASIOSpeakerList(IntPtrZero), HRTFMinAngle(0), HRTFMaxAngle(0), HRTFFreq(0)
    , vol0virtualvol(0), defaultDecodeBufferSize(0), profilePort(0), geometryMaxFadeTime(0)
    , distanceFilterCenterFreq(0), reverb3Dinstance(0), DSPBufferPoolSize(0), stackSizeStream(0)
    , stackSizeNonBlocking(0), stackSizeMixer(0), resamplerMethod(((FMOD::DSP_RESAMPLER)0)), commandQueueSize(0)
    , randomSeed(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ADVANCEDSETTINGS::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::ADVANCEDSETTINGS::ASIOChannelList", this->ASIOChannelList);
    result.Add("FMOD::ADVANCEDSETTINGS::ASIOSpeakerList", this->ASIOSpeakerList);
    result.Add("FMOD::ADVANCEDSETTINGS::resamplerMethod", this->resamplerMethod);
}
#endif

} // namespace FMOD
