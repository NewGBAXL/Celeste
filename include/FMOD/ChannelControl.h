#pragma once

#include <system/multicast_delegate.h>
#include <system/enum_helpers.h>
#include <system/array.h>
#include <cstdint>

#include "FMOD/HandleBase.h"

namespace FMOD
{
class Channel;
enum class CHANNELCONTROL_CALLBACK_TYPE;
enum class CHANNELCONTROL_TYPE;
class ChannelGroup;
class DSP;
enum class MODE : uint32_t;
enum class RESULT;
using CHANNEL_CALLBACK = System::MulticastDelegate<FMOD::RESULT(IntPtr, FMOD::CHANNELCONTROL_TYPE, FMOD::CHANNELCONTROL_CALLBACK_TYPE, IntPtr, IntPtr)>;
class System;
class VECTOR;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000043 RID: 67
class ChannelControl : public HandleBase
{
    typedef ChannelControl ThisType;
    typedef HandleBase BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend class Channel;
    friend class ChannelGroup;
    
public:

    RESULT getSystemObject(System::SharedPtr<System>& system);
    RESULT stop();
    RESULT setPaused(bool paused);
    RESULT getPaused(bool& paused);
    RESULT setVolume(float volume);
    RESULT getVolume(float& volume);
    RESULT setVolumeRamp(bool ramp);
    RESULT getVolumeRamp(bool& ramp);
    RESULT getAudibility(float& audibility);
    RESULT setPitch(float pitch);
    RESULT getPitch(float& pitch);
    RESULT setMute(bool mute);
    RESULT getMute(bool& mute);
    RESULT setReverbProperties(int32_t instance, float wet);
    RESULT getReverbProperties(int32_t instance, float& wet);
    RESULT setLowPassGain(float gain);
    RESULT getLowPassGain(float& gain);
    RESULT setMode(MODE mode);
    RESULT getMode(MODE& mode);
    RESULT setCallback(CHANNEL_CALLBACK callback);
    RESULT isPlaying(bool& isplaying);
    RESULT setPan(float pan);
    RESULT setMixLevelsOutput(float frontleft, float frontright, float center, float lfe, float surroundleft, float surroundright, float backleft, float backright);
    RESULT setMixLevelsInput(System::ArrayPtr<float> levels, int32_t numlevels);
    RESULT setMixMatrix(System::ArrayPtr<float> matrix, int32_t outchannels, int32_t inchannels, int32_t inchannel_hop = 0);
    RESULT getMixMatrix(System::ArrayPtr<float> matrix, int32_t& outchannels, int32_t& inchannels, int32_t inchannel_hop = 0);
    RESULT getDSPClock(uint64_t& dspclock, uint64_t& parentclock);
    RESULT setDelay(uint64_t dspclock_start, uint64_t dspclock_end, bool stopchannels = true);
    RESULT getDelay(uint64_t& dspclock_start, uint64_t& dspclock_end, bool& stopchannels);
    RESULT addFadePoint(uint64_t dspclock, float volume);
    RESULT setFadePointRamp(uint64_t dspclock, float volume);
    RESULT removeFadePoints(uint64_t dspclock_start, uint64_t dspclock_end);
    RESULT getFadePoints(uint32_t& numpoints, System::ArrayPtr<uint64_t> point_dspclock, System::ArrayPtr<float> point_volume);
    RESULT getDSP(int32_t index, System::SharedPtr<DSP>& dsp);
    RESULT addDSP(int32_t index, System::SharedPtr<DSP> dsp);
    RESULT removeDSP(System::SharedPtr<DSP> dsp);
    RESULT getNumDSPs(int32_t& numdsps);
    RESULT setDSPIndex(System::SharedPtr<DSP> dsp, int32_t index);
    RESULT getDSPIndex(System::SharedPtr<DSP> dsp, int32_t& index);
    RESULT set3DAttributes(VECTOR& pos, VECTOR& vel, VECTOR& alt_pan_pos);
    RESULT get3DAttributes(VECTOR& pos, VECTOR& vel, VECTOR& alt_pan_pos);
    RESULT set3DMinMaxDistance(float mindistance, float maxdistance);
    RESULT get3DMinMaxDistance(float& mindistance, float& maxdistance);
    RESULT set3DConeSettings(float insideconeangle, float outsideconeangle, float outsidevolume);
    RESULT get3DConeSettings(float& insideconeangle, float& outsideconeangle, float& outsidevolume);
    RESULT set3DConeOrientation(VECTOR& orientation);
    RESULT get3DConeOrientation(VECTOR& orientation);
    RESULT set3DCustomRolloff(VECTOR& points, int32_t numpoints);
    RESULT get3DCustomRolloff(IntPtr& points, int32_t& numpoints);
    RESULT set3DOcclusion(float directocclusion, float reverbocclusion);
    RESULT get3DOcclusion(float& directocclusion, float& reverbocclusion);
    RESULT set3DSpread(float angle);
    RESULT get3DSpread(float& angle);
    RESULT set3DLevel(float level);
    RESULT get3DLevel(float& level);
    RESULT set3DDopplerLevel(float level);
    RESULT get3DDopplerLevel(float& level);
    RESULT set3DDistanceFilter(bool custom, float customLevel, float centerFreq);
    RESULT get3DDistanceFilter(bool& custom, float& customLevel, float& centerFreq);
    RESULT setUserData(IntPtr userdata);
    RESULT getUserData(IntPtr& userdata);
    
protected:

    ChannelControl(IntPtr raw);
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(ChannelControl, CODEPORTING_ARGS(IntPtr raw));
    
private:

    static RESULT FMOD_ChannelGroup_Stop(IntPtr channelgroup);
    static RESULT FMOD_ChannelGroup_SetPaused(IntPtr channelgroup, bool paused);
    static RESULT FMOD_ChannelGroup_GetPaused(IntPtr channelgroup, bool& paused);
    static RESULT FMOD_ChannelGroup_GetVolume(IntPtr channelgroup, float& volume);
    static RESULT FMOD_ChannelGroup_SetVolumeRamp(IntPtr channelgroup, bool ramp);
    static RESULT FMOD_ChannelGroup_GetVolumeRamp(IntPtr channelgroup, bool& ramp);
    static RESULT FMOD_ChannelGroup_GetAudibility(IntPtr channelgroup, float& audibility);
    static RESULT FMOD_ChannelGroup_SetPitch(IntPtr channelgroup, float pitch);
    static RESULT FMOD_ChannelGroup_GetPitch(IntPtr channelgroup, float& pitch);
    static RESULT FMOD_ChannelGroup_SetMute(IntPtr channelgroup, bool mute);
    static RESULT FMOD_ChannelGroup_GetMute(IntPtr channelgroup, bool& mute);
    static RESULT FMOD_ChannelGroup_SetReverbProperties(IntPtr channelgroup, int32_t instance, float wet);
    static RESULT FMOD_ChannelGroup_GetReverbProperties(IntPtr channelgroup, int32_t instance, float& wet);
    static RESULT FMOD_ChannelGroup_SetLowPassGain(IntPtr channelgroup, float gain);
    static RESULT FMOD_ChannelGroup_GetLowPassGain(IntPtr channelgroup, float& gain);
    static RESULT FMOD_ChannelGroup_SetMode(IntPtr channelgroup, MODE mode);
    static RESULT FMOD_ChannelGroup_GetMode(IntPtr channelgroup, MODE& mode);
    static RESULT FMOD_ChannelGroup_SetCallback(IntPtr channelgroup, CHANNEL_CALLBACK callback);
    static RESULT FMOD_ChannelGroup_IsPlaying(IntPtr channelgroup, bool& isplaying);
    static RESULT FMOD_ChannelGroup_SetPan(IntPtr channelgroup, float pan);
    static RESULT FMOD_ChannelGroup_SetMixLevelsOutput(IntPtr channelgroup, float frontleft, float frontright, float center, float lfe, float surroundleft, float surroundright, float backleft, float backright);
    static RESULT FMOD_ChannelGroup_SetMixLevelsInput(IntPtr channelgroup, System::ArrayPtr<float> levels, int32_t numlevels);
    static RESULT FMOD_ChannelGroup_SetMixMatrix(IntPtr channelgroup, System::ArrayPtr<float> matrix, int32_t outchannels, int32_t inchannels, int32_t inchannel_hop);
    static RESULT FMOD_ChannelGroup_GetMixMatrix(IntPtr channelgroup, System::ArrayPtr<float> matrix, int32_t& outchannels, int32_t& inchannels, int32_t inchannel_hop);
    static RESULT FMOD_ChannelGroup_GetDSPClock(IntPtr channelgroup, uint64_t& dspclock, uint64_t& parentclock);
    static RESULT FMOD_ChannelGroup_SetDelay(IntPtr channelgroup, uint64_t dspclock_start, uint64_t dspclock_end, bool stopchannels);
    static RESULT FMOD_ChannelGroup_GetDelay(IntPtr channelgroup, uint64_t& dspclock_start, uint64_t& dspclock_end, bool& stopchannels);
    static RESULT FMOD_ChannelGroup_AddFadePoint(IntPtr channelgroup, uint64_t dspclock, float volume);
    static RESULT FMOD_ChannelGroup_SetFadePointRamp(IntPtr channelgroup, uint64_t dspclock, float volume);
    static RESULT FMOD_ChannelGroup_RemoveFadePoints(IntPtr channelgroup, uint64_t dspclock_start, uint64_t dspclock_end);
    static RESULT FMOD_ChannelGroup_GetFadePoints(IntPtr channelgroup, uint32_t& numpoints, System::ArrayPtr<uint64_t> point_dspclock, System::ArrayPtr<float> point_volume);
    static RESULT FMOD_ChannelGroup_Set3DAttributes(IntPtr channelgroup, VECTOR& pos, VECTOR& vel, VECTOR& alt_pan_pos);
    static RESULT FMOD_ChannelGroup_Get3DAttributes(IntPtr channelgroup, VECTOR& pos, VECTOR& vel, VECTOR& alt_pan_pos);
    static RESULT FMOD_ChannelGroup_Set3DMinMaxDistance(IntPtr channelgroup, float mindistance, float maxdistance);
    static RESULT FMOD_ChannelGroup_Get3DMinMaxDistance(IntPtr channelgroup, float& mindistance, float& maxdistance);
    static RESULT FMOD_ChannelGroup_Set3DConeSettings(IntPtr channelgroup, float insideconeangle, float outsideconeangle, float outsidevolume);
    static RESULT FMOD_ChannelGroup_Get3DConeSettings(IntPtr channelgroup, float& insideconeangle, float& outsideconeangle, float& outsidevolume);
    static RESULT FMOD_ChannelGroup_Set3DConeOrientation(IntPtr channelgroup, VECTOR& orientation);
    static RESULT FMOD_ChannelGroup_Get3DConeOrientation(IntPtr channelgroup, VECTOR& orientation);
    static RESULT FMOD_ChannelGroup_Set3DCustomRolloff(IntPtr channelgroup, VECTOR& points, int32_t numpoints);
    static RESULT FMOD_ChannelGroup_Get3DCustomRolloff(IntPtr channelgroup, IntPtr& points, int32_t& numpoints);
    static RESULT FMOD_ChannelGroup_Set3DOcclusion(IntPtr channelgroup, float directocclusion, float reverbocclusion);
    static RESULT FMOD_ChannelGroup_Get3DOcclusion(IntPtr channelgroup, float& directocclusion, float& reverbocclusion);
    static RESULT FMOD_ChannelGroup_Set3DSpread(IntPtr channelgroup, float angle);
    static RESULT FMOD_ChannelGroup_Get3DSpread(IntPtr channelgroup, float& angle);
    static RESULT FMOD_ChannelGroup_Set3DLevel(IntPtr channelgroup, float level);
    static RESULT FMOD_ChannelGroup_Get3DLevel(IntPtr channelgroup, float& level);
    static RESULT FMOD_ChannelGroup_Set3DDopplerLevel(IntPtr channelgroup, float level);
    static RESULT FMOD_ChannelGroup_Get3DDopplerLevel(IntPtr channelgroup, float& level);
    static RESULT FMOD_ChannelGroup_Set3DDistanceFilter(IntPtr channelgroup, bool custom, float customLevel, float centerFreq);
    static RESULT FMOD_ChannelGroup_Get3DDistanceFilter(IntPtr channelgroup, bool& custom, float& customLevel, float& centerFreq);
    static RESULT FMOD_ChannelGroup_GetSystemObject(IntPtr channelgroup, IntPtr& system);
    static RESULT FMOD_ChannelGroup_SetVolume(IntPtr channelgroup, float volume);
    static RESULT FMOD_ChannelGroup_GetDSP(IntPtr channelgroup, int32_t index, IntPtr& dsp);
    static RESULT FMOD_ChannelGroup_AddDSP(IntPtr channelgroup, int32_t index, IntPtr dsp);
    static RESULT FMOD_ChannelGroup_RemoveDSP(IntPtr channelgroup, IntPtr dsp);
    static RESULT FMOD_ChannelGroup_GetNumDSPs(IntPtr channelgroup, int32_t& numdsps);
    static RESULT FMOD_ChannelGroup_SetDSPIndex(IntPtr channelgroup, IntPtr dsp, int32_t index);
    static RESULT FMOD_ChannelGroup_GetDSPIndex(IntPtr channelgroup, IntPtr dsp, int32_t& index);
    static RESULT FMOD_ChannelGroup_SetUserData(IntPtr channelgroup, IntPtr userdata);
    static RESULT FMOD_ChannelGroup_GetUserData(IntPtr channelgroup, IntPtr& userdata);
    
};

} // namespace FMOD


