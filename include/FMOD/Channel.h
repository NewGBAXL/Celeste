#pragma once

#include <system/enum_helpers.h>
#include <cstdint>

#include "FMOD/ChannelControl.h"

namespace FMOD
{
class ChannelGroup;
enum class MODE : uint32_t;
enum class RESULT;
class Sound;
enum class TIMEUNIT : uint32_t;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000044 RID: 68
class Channel : public ChannelControl
{
    typedef Channel ThisType;
    typedef ChannelControl BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RESULT setFrequency(float frequency);
    RESULT getFrequency(float& frequency);
    RESULT setPriority(int32_t priority);
    RESULT getPriority(int32_t& priority);
    RESULT setPosition(uint32_t position, TIMEUNIT postype);
    RESULT getPosition(uint32_t& position, TIMEUNIT postype);
    RESULT setChannelGroup(System::SharedPtr<ChannelGroup> channelgroup);
    RESULT getChannelGroup(System::SharedPtr<ChannelGroup>& channelgroup);
    RESULT setLoopCount(int32_t loopcount);
    RESULT getLoopCount(int32_t& loopcount);
    RESULT setLoopPoints(uint32_t loopstart, TIMEUNIT loopstarttype, uint32_t loopend, TIMEUNIT loopendtype);
    RESULT getLoopPoints(uint32_t& loopstart, TIMEUNIT loopstarttype, uint32_t& loopend, TIMEUNIT loopendtype);
    RESULT isVirtual(bool& isvirtual);
    RESULT getCurrentSound(System::SharedPtr<Sound>& sound);
    RESULT getIndex(int32_t& index);
    
    Channel(IntPtr raw);
    
private:

    static RESULT FMOD_Channel_SetFrequency(IntPtr channel, float frequency);
    static RESULT FMOD_Channel_GetFrequency(IntPtr channel, float& frequency);
    static RESULT FMOD_Channel_SetPriority(IntPtr channel, int32_t priority);
    static RESULT FMOD_Channel_GetPriority(IntPtr channel, int32_t& priority);
    static RESULT FMOD_Channel_SetChannelGroup(IntPtr channel, IntPtr channelgroup);
    static RESULT FMOD_Channel_GetChannelGroup(IntPtr channel, IntPtr& channelgroup);
    static RESULT FMOD_Channel_IsVirtual(IntPtr channel, bool& isvirtual);
    static RESULT FMOD_Channel_GetCurrentSound(IntPtr channel, IntPtr& sound);
    static RESULT FMOD_Channel_GetIndex(IntPtr channel, int32_t& index);
    static RESULT FMOD_Channel_SetPosition(IntPtr channel, uint32_t position, TIMEUNIT postype);
    static RESULT FMOD_Channel_GetPosition(IntPtr channel, uint32_t& position, TIMEUNIT postype);
    static RESULT FMOD_Channel_SetMode(IntPtr channel, MODE mode);
    static RESULT FMOD_Channel_GetMode(IntPtr channel, MODE& mode);
    static RESULT FMOD_Channel_SetLoopCount(IntPtr channel, int32_t loopcount);
    static RESULT FMOD_Channel_GetLoopCount(IntPtr channel, int32_t& loopcount);
    static RESULT FMOD_Channel_SetLoopPoints(IntPtr channel, uint32_t loopstart, TIMEUNIT loopstarttype, uint32_t loopend, TIMEUNIT loopendtype);
    static RESULT FMOD_Channel_GetLoopPoints(IntPtr channel, uint32_t& loopstart, TIMEUNIT loopstarttype, uint32_t& loopend, TIMEUNIT loopendtype);
    static RESULT FMOD_Channel_SetUserData(IntPtr channel, IntPtr userdata);
    static RESULT FMOD_Channel_GetUserData(IntPtr channel, IntPtr& userdata);
    
};

} // namespace FMOD


