#pragma once

#include <system/object.h>
#include <cstdint>

namespace FMOD
{
enum class DSP_RESAMPLER;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200003B RID: 59
class ADVANCEDSETTINGS : public System::Object, public System::Details::BoxableObjectBase
{
    typedef ADVANCEDSETTINGS ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t cbSize;
    int32_t maxMPEGCodecs;
    int32_t maxADPCMCodecs;
    int32_t maxXMACodecs;
    int32_t maxVorbisCodecs;
    int32_t maxAT9Codecs;
    int32_t maxFADPCMCodecs;
    int32_t maxPCMCodecs;
    int32_t ASIONumChannels;
    IntPtr ASIOChannelList;
    IntPtr ASIOSpeakerList;
    float HRTFMinAngle;
    float HRTFMaxAngle;
    float HRTFFreq;
    float vol0virtualvol;
    uint32_t defaultDecodeBufferSize;
    uint16_t profilePort;
    uint32_t geometryMaxFadeTime;
    float distanceFilterCenterFreq;
    int32_t reverb3Dinstance;
    int32_t DSPBufferPoolSize;
    uint32_t stackSizeStream;
    uint32_t stackSizeNonBlocking;
    uint32_t stackSizeMixer;
    DSP_RESAMPLER resamplerMethod;
    uint32_t commandQueueSize;
    uint32_t randomSeed;
    
    ADVANCEDSETTINGS();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace FMOD


