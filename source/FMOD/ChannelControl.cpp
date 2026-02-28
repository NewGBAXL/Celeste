#include "FMOD/ChannelControl.h"

#include "FMOD/VECTOR.h"
#include "FMOD/System_.h"
#include "FMOD/RESULT.h"
#include "FMOD/MODE.h"
#include "FMOD/DSP.h"
#include "FMOD/CHANNELCONTROL_TYPE.h"
#include "FMOD/CHANNELCONTROL_CALLBACK_TYPE.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(4028335670u, ::FMOD::ChannelControl, ThisTypeBaseTypesInfo);

RESULT ChannelControl::getSystemObject(System::SharedPtr<System>& system)
{
    system.reset();
    IntPtr raw;
    RESULT result = ChannelControl::FMOD_ChannelGroup_GetSystemObject(this->rawPtr, raw);
    system = System::MakeObject<System>(raw);
    return result;
}

RESULT ChannelControl::stop()
{
    return ChannelControl::FMOD_ChannelGroup_Stop(this->rawPtr);
}

RESULT ChannelControl::setPaused(bool paused)
{
    return ChannelControl::FMOD_ChannelGroup_SetPaused(this->rawPtr, paused);
}

RESULT ChannelControl::getPaused(bool& paused)
{
    return ChannelControl::FMOD_ChannelGroup_GetPaused(this->rawPtr, paused);
}

RESULT ChannelControl::setVolume(float volume)
{
    return ChannelControl::FMOD_ChannelGroup_SetVolume(this->rawPtr, volume);
}

RESULT ChannelControl::getVolume(float& volume)
{
    return ChannelControl::FMOD_ChannelGroup_GetVolume(this->rawPtr, volume);
}

RESULT ChannelControl::setVolumeRamp(bool ramp)
{
    return ChannelControl::FMOD_ChannelGroup_SetVolumeRamp(this->rawPtr, ramp);
}

RESULT ChannelControl::getVolumeRamp(bool& ramp)
{
    return ChannelControl::FMOD_ChannelGroup_GetVolumeRamp(this->rawPtr, ramp);
}

RESULT ChannelControl::getAudibility(float& audibility)
{
    return ChannelControl::FMOD_ChannelGroup_GetAudibility(this->rawPtr, audibility);
}

RESULT ChannelControl::setPitch(float pitch)
{
    return ChannelControl::FMOD_ChannelGroup_SetPitch(this->rawPtr, pitch);
}

RESULT ChannelControl::getPitch(float& pitch)
{
    return ChannelControl::FMOD_ChannelGroup_GetPitch(this->rawPtr, pitch);
}

RESULT ChannelControl::setMute(bool mute)
{
    return ChannelControl::FMOD_ChannelGroup_SetMute(this->rawPtr, mute);
}

RESULT ChannelControl::getMute(bool& mute)
{
    return ChannelControl::FMOD_ChannelGroup_GetMute(this->rawPtr, mute);
}

RESULT ChannelControl::setReverbProperties(int32_t instance, float wet)
{
    return ChannelControl::FMOD_ChannelGroup_SetReverbProperties(this->rawPtr, instance, wet);
}

RESULT ChannelControl::getReverbProperties(int32_t instance, float& wet)
{
    return ChannelControl::FMOD_ChannelGroup_GetReverbProperties(this->rawPtr, instance, wet);
}

RESULT ChannelControl::setLowPassGain(float gain)
{
    return ChannelControl::FMOD_ChannelGroup_SetLowPassGain(this->rawPtr, gain);
}

RESULT ChannelControl::getLowPassGain(float& gain)
{
    return ChannelControl::FMOD_ChannelGroup_GetLowPassGain(this->rawPtr, gain);
}

RESULT ChannelControl::setMode(MODE mode)
{
    return ChannelControl::FMOD_ChannelGroup_SetMode(this->rawPtr, mode);
}

RESULT ChannelControl::getMode(MODE& mode)
{
    return ChannelControl::FMOD_ChannelGroup_GetMode(this->rawPtr, mode);
}

RESULT ChannelControl::setCallback(CHANNEL_CALLBACK callback)
{
    return ChannelControl::FMOD_ChannelGroup_SetCallback(this->rawPtr, callback);
}

RESULT ChannelControl::isPlaying(bool& isplaying)
{
    return ChannelControl::FMOD_ChannelGroup_IsPlaying(this->rawPtr, isplaying);
}

RESULT ChannelControl::setPan(float pan)
{
    return ChannelControl::FMOD_ChannelGroup_SetPan(this->rawPtr, pan);
}

RESULT ChannelControl::setMixLevelsOutput(float frontleft, float frontright, float center, float lfe, float surroundleft, float surroundright, float backleft, float backright)
{
    return ChannelControl::FMOD_ChannelGroup_SetMixLevelsOutput(this->rawPtr, frontleft, frontright, center, lfe, surroundleft, surroundright, backleft, backright);
}

RESULT ChannelControl::setMixLevelsInput(System::ArrayPtr<float> levels, int32_t numlevels)
{
    return ChannelControl::FMOD_ChannelGroup_SetMixLevelsInput(this->rawPtr, levels, numlevels);
}

RESULT ChannelControl::setMixMatrix(System::ArrayPtr<float> matrix, int32_t outchannels, int32_t inchannels, int32_t inchannel_hop /* = 0*/)
{
    return ChannelControl::FMOD_ChannelGroup_SetMixMatrix(this->rawPtr, matrix, outchannels, inchannels, inchannel_hop);
}

RESULT ChannelControl::getMixMatrix(System::ArrayPtr<float> matrix, int32_t& outchannels, int32_t& inchannels, int32_t inchannel_hop /* = 0*/)
{
    return ChannelControl::FMOD_ChannelGroup_GetMixMatrix(this->rawPtr, matrix, outchannels, inchannels, inchannel_hop);
}

RESULT ChannelControl::getDSPClock(uint64_t& dspclock, uint64_t& parentclock)
{
    return ChannelControl::FMOD_ChannelGroup_GetDSPClock(this->rawPtr, dspclock, parentclock);
}

RESULT ChannelControl::setDelay(uint64_t dspclock_start, uint64_t dspclock_end, bool stopchannels /* = true*/)
{
    return ChannelControl::FMOD_ChannelGroup_SetDelay(this->rawPtr, dspclock_start, dspclock_end, stopchannels);
}

RESULT ChannelControl::getDelay(uint64_t& dspclock_start, uint64_t& dspclock_end, bool& stopchannels)
{
    return ChannelControl::FMOD_ChannelGroup_GetDelay(this->rawPtr, dspclock_start, dspclock_end, stopchannels);
}

RESULT ChannelControl::addFadePoint(uint64_t dspclock, float volume)
{
    return ChannelControl::FMOD_ChannelGroup_AddFadePoint(this->rawPtr, dspclock, volume);
}

RESULT ChannelControl::setFadePointRamp(uint64_t dspclock, float volume)
{
    return ChannelControl::FMOD_ChannelGroup_SetFadePointRamp(this->rawPtr, dspclock, volume);
}

RESULT ChannelControl::removeFadePoints(uint64_t dspclock_start, uint64_t dspclock_end)
{
    return ChannelControl::FMOD_ChannelGroup_RemoveFadePoints(this->rawPtr, dspclock_start, dspclock_end);
}

RESULT ChannelControl::getFadePoints(uint32_t& numpoints, System::ArrayPtr<uint64_t> point_dspclock, System::ArrayPtr<float> point_volume)
{
    return ChannelControl::FMOD_ChannelGroup_GetFadePoints(this->rawPtr, System::Ref(numpoints), point_dspclock, point_volume);
}

RESULT ChannelControl::getDSP(int32_t index, System::SharedPtr<DSP>& dsp)
{
    dsp.reset();
    IntPtr raw;
    RESULT result = ChannelControl::FMOD_ChannelGroup_GetDSP(this->rawPtr, index, raw);
    dsp = System::MakeObject<DSP>(raw);
    return result;
}

RESULT ChannelControl::addDSP(int32_t index, System::SharedPtr<DSP> dsp)
{
    return ChannelControl::FMOD_ChannelGroup_AddDSP(this->rawPtr, index, dsp->getRaw());
}

RESULT ChannelControl::removeDSP(System::SharedPtr<DSP> dsp)
{
    return ChannelControl::FMOD_ChannelGroup_RemoveDSP(this->rawPtr, dsp->getRaw());
}

RESULT ChannelControl::getNumDSPs(int32_t& numdsps)
{
    return ChannelControl::FMOD_ChannelGroup_GetNumDSPs(this->rawPtr, numdsps);
}

RESULT ChannelControl::setDSPIndex(System::SharedPtr<DSP> dsp, int32_t index)
{
    return ChannelControl::FMOD_ChannelGroup_SetDSPIndex(this->rawPtr, dsp->getRaw(), index);
}

RESULT ChannelControl::getDSPIndex(System::SharedPtr<DSP> dsp, int32_t& index)
{
    return ChannelControl::FMOD_ChannelGroup_GetDSPIndex(this->rawPtr, dsp->getRaw(), index);
}

RESULT ChannelControl::set3DAttributes(VECTOR& pos, VECTOR& vel, VECTOR& alt_pan_pos)
{
    return ChannelControl::FMOD_ChannelGroup_Set3DAttributes(this->rawPtr, System::Ref(pos), System::Ref(vel), System::Ref(alt_pan_pos));
}

RESULT ChannelControl::get3DAttributes(VECTOR& pos, VECTOR& vel, VECTOR& alt_pan_pos)
{
    return ChannelControl::FMOD_ChannelGroup_Get3DAttributes(this->rawPtr, pos, vel, alt_pan_pos);
}

RESULT ChannelControl::set3DMinMaxDistance(float mindistance, float maxdistance)
{
    return ChannelControl::FMOD_ChannelGroup_Set3DMinMaxDistance(this->rawPtr, mindistance, maxdistance);
}

RESULT ChannelControl::get3DMinMaxDistance(float& mindistance, float& maxdistance)
{
    return ChannelControl::FMOD_ChannelGroup_Get3DMinMaxDistance(this->rawPtr, mindistance, maxdistance);
}

RESULT ChannelControl::set3DConeSettings(float insideconeangle, float outsideconeangle, float outsidevolume)
{
    return ChannelControl::FMOD_ChannelGroup_Set3DConeSettings(this->rawPtr, insideconeangle, outsideconeangle, outsidevolume);
}

RESULT ChannelControl::get3DConeSettings(float& insideconeangle, float& outsideconeangle, float& outsidevolume)
{
    return ChannelControl::FMOD_ChannelGroup_Get3DConeSettings(this->rawPtr, insideconeangle, outsideconeangle, outsidevolume);
}

RESULT ChannelControl::set3DConeOrientation(VECTOR& orientation)
{
    return ChannelControl::FMOD_ChannelGroup_Set3DConeOrientation(this->rawPtr, System::Ref(orientation));
}

RESULT ChannelControl::get3DConeOrientation(VECTOR& orientation)
{
    return ChannelControl::FMOD_ChannelGroup_Get3DConeOrientation(this->rawPtr, orientation);
}

RESULT ChannelControl::set3DCustomRolloff(VECTOR& points, int32_t numpoints)
{
    return ChannelControl::FMOD_ChannelGroup_Set3DCustomRolloff(this->rawPtr, System::Ref(points), numpoints);
}

RESULT ChannelControl::get3DCustomRolloff(IntPtr& points, int32_t& numpoints)
{
    return ChannelControl::FMOD_ChannelGroup_Get3DCustomRolloff(this->rawPtr, points, numpoints);
}

RESULT ChannelControl::set3DOcclusion(float directocclusion, float reverbocclusion)
{
    return ChannelControl::FMOD_ChannelGroup_Set3DOcclusion(this->rawPtr, directocclusion, reverbocclusion);
}

RESULT ChannelControl::get3DOcclusion(float& directocclusion, float& reverbocclusion)
{
    return ChannelControl::FMOD_ChannelGroup_Get3DOcclusion(this->rawPtr, directocclusion, reverbocclusion);
}

RESULT ChannelControl::set3DSpread(float angle)
{
    return ChannelControl::FMOD_ChannelGroup_Set3DSpread(this->rawPtr, angle);
}

RESULT ChannelControl::get3DSpread(float& angle)
{
    return ChannelControl::FMOD_ChannelGroup_Get3DSpread(this->rawPtr, angle);
}

RESULT ChannelControl::set3DLevel(float level)
{
    return ChannelControl::FMOD_ChannelGroup_Set3DLevel(this->rawPtr, level);
}

RESULT ChannelControl::get3DLevel(float& level)
{
    return ChannelControl::FMOD_ChannelGroup_Get3DLevel(this->rawPtr, level);
}

RESULT ChannelControl::set3DDopplerLevel(float level)
{
    return ChannelControl::FMOD_ChannelGroup_Set3DDopplerLevel(this->rawPtr, level);
}

RESULT ChannelControl::get3DDopplerLevel(float& level)
{
    return ChannelControl::FMOD_ChannelGroup_Get3DDopplerLevel(this->rawPtr, level);
}

RESULT ChannelControl::set3DDistanceFilter(bool custom, float customLevel, float centerFreq)
{
    return ChannelControl::FMOD_ChannelGroup_Set3DDistanceFilter(this->rawPtr, custom, customLevel, centerFreq);
}

RESULT ChannelControl::get3DDistanceFilter(bool& custom, float& customLevel, float& centerFreq)
{
    return ChannelControl::FMOD_ChannelGroup_Get3DDistanceFilter(this->rawPtr, custom, customLevel, centerFreq);
}

RESULT ChannelControl::setUserData(IntPtr userdata)
{
    return ChannelControl::FMOD_ChannelGroup_SetUserData(this->rawPtr, userdata);
}

RESULT ChannelControl::getUserData(IntPtr& userdata)
{
    return ChannelControl::FMOD_ChannelGroup_GetUserData(this->rawPtr, userdata);
}

RESULT ChannelControl::FMOD_ChannelGroup_Stop(IntPtr channelgroup)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_SetPaused(IntPtr channelgroup, bool paused)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_GetPaused(IntPtr channelgroup, bool& paused)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_GetVolume(IntPtr channelgroup, float& volume)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_SetVolumeRamp(IntPtr channelgroup, bool ramp)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_GetVolumeRamp(IntPtr channelgroup, bool& ramp)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_GetAudibility(IntPtr channelgroup, float& audibility)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_SetPitch(IntPtr channelgroup, float pitch)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_GetPitch(IntPtr channelgroup, float& pitch)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_SetMute(IntPtr channelgroup, bool mute)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_GetMute(IntPtr channelgroup, bool& mute)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_SetReverbProperties(IntPtr channelgroup, int32_t instance, float wet)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_GetReverbProperties(IntPtr channelgroup, int32_t instance, float& wet)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_SetLowPassGain(IntPtr channelgroup, float gain)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_GetLowPassGain(IntPtr channelgroup, float& gain)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_SetMode(IntPtr channelgroup, MODE mode)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_GetMode(IntPtr channelgroup, MODE& mode)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_SetCallback(IntPtr channelgroup, CHANNEL_CALLBACK callback)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_IsPlaying(IntPtr channelgroup, bool& isplaying)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_SetPan(IntPtr channelgroup, float pan)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_SetMixLevelsOutput(IntPtr channelgroup, float frontleft, float frontright, float center, float lfe, float surroundleft, float surroundright, float backleft, float backright)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_SetMixLevelsInput(IntPtr channelgroup, System::ArrayPtr<float> levels, int32_t numlevels)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_SetMixMatrix(IntPtr channelgroup, System::ArrayPtr<float> matrix, int32_t outchannels, int32_t inchannels, int32_t inchannel_hop)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_GetMixMatrix(IntPtr channelgroup, System::ArrayPtr<float> matrix, int32_t& outchannels, int32_t& inchannels, int32_t inchannel_hop)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_GetDSPClock(IntPtr channelgroup, uint64_t& dspclock, uint64_t& parentclock)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_SetDelay(IntPtr channelgroup, uint64_t dspclock_start, uint64_t dspclock_end, bool stopchannels)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_GetDelay(IntPtr channelgroup, uint64_t& dspclock_start, uint64_t& dspclock_end, bool& stopchannels)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_AddFadePoint(IntPtr channelgroup, uint64_t dspclock, float volume)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_SetFadePointRamp(IntPtr channelgroup, uint64_t dspclock, float volume)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_RemoveFadePoints(IntPtr channelgroup, uint64_t dspclock_start, uint64_t dspclock_end)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_GetFadePoints(IntPtr channelgroup, uint32_t& numpoints, System::ArrayPtr<uint64_t> point_dspclock, System::ArrayPtr<float> point_volume)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Set3DAttributes(IntPtr channelgroup, VECTOR& pos, VECTOR& vel, VECTOR& alt_pan_pos)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Get3DAttributes(IntPtr channelgroup, VECTOR& pos, VECTOR& vel, VECTOR& alt_pan_pos)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Set3DMinMaxDistance(IntPtr channelgroup, float mindistance, float maxdistance)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Get3DMinMaxDistance(IntPtr channelgroup, float& mindistance, float& maxdistance)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Set3DConeSettings(IntPtr channelgroup, float insideconeangle, float outsideconeangle, float outsidevolume)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Get3DConeSettings(IntPtr channelgroup, float& insideconeangle, float& outsideconeangle, float& outsidevolume)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Set3DConeOrientation(IntPtr channelgroup, VECTOR& orientation)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Get3DConeOrientation(IntPtr channelgroup, VECTOR& orientation)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Set3DCustomRolloff(IntPtr channelgroup, VECTOR& points, int32_t numpoints)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Get3DCustomRolloff(IntPtr channelgroup, IntPtr& points, int32_t& numpoints)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Set3DOcclusion(IntPtr channelgroup, float directocclusion, float reverbocclusion)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Get3DOcclusion(IntPtr channelgroup, float& directocclusion, float& reverbocclusion)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Set3DSpread(IntPtr channelgroup, float angle)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Get3DSpread(IntPtr channelgroup, float& angle)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Set3DLevel(IntPtr channelgroup, float level)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Get3DLevel(IntPtr channelgroup, float& level)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Set3DDopplerLevel(IntPtr channelgroup, float level)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Get3DDopplerLevel(IntPtr channelgroup, float& level)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Set3DDistanceFilter(IntPtr channelgroup, bool custom, float customLevel, float centerFreq)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_Get3DDistanceFilter(IntPtr channelgroup, bool& custom, float& customLevel, float& centerFreq)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_GetSystemObject(IntPtr channelgroup, IntPtr& system)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_SetVolume(IntPtr channelgroup, float volume)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_GetDSP(IntPtr channelgroup, int32_t index, IntPtr& dsp)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_AddDSP(IntPtr channelgroup, int32_t index, IntPtr dsp)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_RemoveDSP(IntPtr channelgroup, IntPtr dsp)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_GetNumDSPs(IntPtr channelgroup, int32_t& numdsps)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_SetDSPIndex(IntPtr channelgroup, IntPtr dsp, int32_t index)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_GetDSPIndex(IntPtr channelgroup, IntPtr dsp, int32_t& index)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_SetUserData(IntPtr channelgroup, IntPtr userdata)
{
}

RESULT ChannelControl::FMOD_ChannelGroup_GetUserData(IntPtr channelgroup, IntPtr& userdata)
{
}

ChannelControl::ChannelControl(IntPtr raw) : HandleBase(raw)
{
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(ChannelControl, CODEPORTING_ARGS(IntPtr raw), CODEPORTING_ARGS(raw));

} // namespace FMOD
