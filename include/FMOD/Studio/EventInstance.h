#pragma once

#include <system/multicast_delegate.h>
#include <system/enum_helpers.h>
#include <system/array.h>
#include <cstdint>

#include "FMOD/Studio/HandleBase_.h"
#include "FMOD/Studio/EVENT_CALLBACK_TYPE.h"

namespace FMOD
{
class ChannelGroup;
enum class RESULT;
namespace Studio
{
class _3D_ATTRIBUTES;
using EVENT_CALLBACK = System::MulticastDelegate<FMOD::RESULT(FMOD::Studio::EVENT_CALLBACK_TYPE, IntPtr, IntPtr)>;
enum class EVENT_PROPERTY;
class EventDescription;
class ParameterInstance;
enum class PLAYBACK_STATE;
enum class STOP_MODE;
} // namespace Studio
} // namespace FMOD

namespace FMOD {

namespace Studio {

// Token: 0x020000E0 RID: 224
class EventInstance : public HandleBase
{
    typedef EventInstance ThisType;
    typedef HandleBase BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RESULT getDescription(System::SharedPtr<EventDescription>& description);
    RESULT getVolume(float& volume, float& finalvolume);
    RESULT setVolume(float volume);
    RESULT getPitch(float& pitch, float& finalpitch);
    RESULT setPitch(float pitch);
    RESULT get3DAttributes(_3D_ATTRIBUTES& attributes);
    RESULT set3DAttributes(_3D_ATTRIBUTES attributes);
    RESULT getListenerMask(uint32_t& mask);
    RESULT setListenerMask(uint32_t mask);
    RESULT getProperty(EVENT_PROPERTY index, float& value);
    RESULT setProperty(EVENT_PROPERTY index, float value);
    RESULT getReverbLevel(int32_t index, float& level);
    RESULT setReverbLevel(int32_t index, float level);
    RESULT getPaused(bool& paused);
    RESULT setPaused(bool paused);
    RESULT start();
    RESULT stop(STOP_MODE mode);
    RESULT getTimelinePosition(int32_t& position);
    RESULT setTimelinePosition(int32_t position);
    RESULT getPlaybackState(PLAYBACK_STATE& state);
    RESULT getChannelGroup(System::SharedPtr<ChannelGroup>& group);
    RESULT release();
    RESULT isVirtual(bool& virtualstate);
    RESULT getParameter(System::String name, System::SharedPtr<ParameterInstance>& instance);
    RESULT getParameterCount(int32_t& count);
    RESULT getParameterByIndex(int32_t index, System::SharedPtr<ParameterInstance>& instance);
    RESULT getParameterValue(System::String name, float& value, float& finalvalue);
    RESULT setParameterValue(System::String name, float value);
    RESULT getParameterValueByIndex(int32_t index, float& value, float& finalvalue);
    RESULT setParameterValueByIndex(int32_t index, float value);
    RESULT setParameterValuesByIndices(System::ArrayPtr<int32_t> indices, System::ArrayPtr<float> values, int32_t count);
    RESULT triggerCue();
    RESULT setCallback(EVENT_CALLBACK callback, EVENT_CALLBACK_TYPE callbackmask = FMOD::Studio::EVENT_CALLBACK_TYPE::ALL);
    RESULT getUserData(IntPtr& userdata);
    RESULT setUserData(IntPtr userdata);
    
    EventInstance(IntPtr raw);
    
protected:

    bool isValidInternal() override;
    
private:

    static bool FMOD_Studio_EventInstance_IsValid(IntPtr _event);
    static RESULT FMOD_Studio_EventInstance_GetDescription(IntPtr _event, IntPtr& description);
    static RESULT FMOD_Studio_EventInstance_GetVolume(IntPtr _event, float& volume, float& finalvolume);
    static RESULT FMOD_Studio_EventInstance_SetVolume(IntPtr _event, float volume);
    static RESULT FMOD_Studio_EventInstance_GetPitch(IntPtr _event, float& pitch, float& finalpitch);
    static RESULT FMOD_Studio_EventInstance_SetPitch(IntPtr _event, float pitch);
    static RESULT FMOD_Studio_EventInstance_Get3DAttributes(IntPtr _event, _3D_ATTRIBUTES& attributes);
    static RESULT FMOD_Studio_EventInstance_Set3DAttributes(IntPtr _event, _3D_ATTRIBUTES& attributes);
    static RESULT FMOD_Studio_EventInstance_GetListenerMask(IntPtr _event, uint32_t& mask);
    static RESULT FMOD_Studio_EventInstance_SetListenerMask(IntPtr _event, uint32_t mask);
    static RESULT FMOD_Studio_EventInstance_GetProperty(IntPtr _event, EVENT_PROPERTY index, float& value);
    static RESULT FMOD_Studio_EventInstance_SetProperty(IntPtr _event, EVENT_PROPERTY index, float value);
    static RESULT FMOD_Studio_EventInstance_GetReverbLevel(IntPtr _event, int32_t index, float& level);
    static RESULT FMOD_Studio_EventInstance_SetReverbLevel(IntPtr _event, int32_t index, float level);
    static RESULT FMOD_Studio_EventInstance_GetPaused(IntPtr _event, bool& paused);
    static RESULT FMOD_Studio_EventInstance_SetPaused(IntPtr _event, bool paused);
    static RESULT FMOD_Studio_EventInstance_Start(IntPtr _event);
    static RESULT FMOD_Studio_EventInstance_Stop(IntPtr _event, STOP_MODE mode);
    static RESULT FMOD_Studio_EventInstance_GetTimelinePosition(IntPtr _event, int32_t& position);
    static RESULT FMOD_Studio_EventInstance_SetTimelinePosition(IntPtr _event, int32_t position);
    static RESULT FMOD_Studio_EventInstance_GetPlaybackState(IntPtr _event, PLAYBACK_STATE& state);
    static RESULT FMOD_Studio_EventInstance_GetChannelGroup(IntPtr _event, IntPtr& group);
    static RESULT FMOD_Studio_EventInstance_Release(IntPtr _event);
    static RESULT FMOD_Studio_EventInstance_IsVirtual(IntPtr _event, bool& virtualstate);
    static RESULT FMOD_Studio_EventInstance_GetParameter(IntPtr _event, System::ArrayPtr<uint8_t> name, IntPtr& parameter);
    static RESULT FMOD_Studio_EventInstance_GetParameterByIndex(IntPtr _event, int32_t index, IntPtr& parameter);
    static RESULT FMOD_Studio_EventInstance_GetParameterCount(IntPtr _event, int32_t& count);
    static RESULT FMOD_Studio_EventInstance_GetParameterValue(IntPtr _event, System::ArrayPtr<uint8_t> name, float& value, float& finalvalue);
    static RESULT FMOD_Studio_EventInstance_SetParameterValue(IntPtr _event, System::ArrayPtr<uint8_t> name, float value);
    static RESULT FMOD_Studio_EventInstance_GetParameterValueByIndex(IntPtr _event, int32_t index, float& value, float& finalvalue);
    static RESULT FMOD_Studio_EventInstance_SetParameterValueByIndex(IntPtr _event, int32_t index, float value);
    static RESULT FMOD_Studio_EventInstance_SetParameterValuesByIndices(IntPtr _event, System::ArrayPtr<int32_t> indices, System::ArrayPtr<float> values, int32_t count);
    static RESULT FMOD_Studio_EventInstance_TriggerCue(IntPtr _event);
    static RESULT FMOD_Studio_EventInstance_SetCallback(IntPtr _event, EVENT_CALLBACK callback, EVENT_CALLBACK_TYPE callbackmask);
    static RESULT FMOD_Studio_EventInstance_GetUserData(IntPtr _event, IntPtr& userdata);
    static RESULT FMOD_Studio_EventInstance_SetUserData(IntPtr _event, IntPtr userdata);
    
};

} // namespace Studio
} // namespace FMOD


