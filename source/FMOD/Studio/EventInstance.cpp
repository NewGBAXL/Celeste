#include "FMOD/Studio/EventInstance.h"

#include <system/text/encoding.h>

#include "FMOD/Studio/STOP_MODE.h"
#include "FMOD/Studio/PLAYBACK_STATE.h"
#include "FMOD/Studio/ParameterInstance.h"
#include "FMOD/Studio/EventDescription.h"
#include "FMOD/Studio/EVENT_PROPERTY.h"
#include "FMOD/Studio/_3D_ATTRIBUTES.h"
#include "FMOD/RESULT.h"
#include "FMOD/ChannelGroup.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(1317159645u, ::FMOD::Studio::EventInstance, ThisTypeBaseTypesInfo);

RESULT EventInstance::getDescription(System::SharedPtr<EventDescription>& description)
{
    description.reset();
    IntPtr raw;
    RESULT result = EventInstance::FMOD_Studio_EventInstance_GetDescription(this->rawPtr, raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    description = System::MakeObject<EventDescription>(raw);
    return result;
}

RESULT EventInstance::getVolume(float& volume, float& finalvolume)
{
    return EventInstance::FMOD_Studio_EventInstance_GetVolume(this->rawPtr, volume, finalvolume);
}

RESULT EventInstance::setVolume(float volume)
{
    return EventInstance::FMOD_Studio_EventInstance_SetVolume(this->rawPtr, volume);
}

RESULT EventInstance::getPitch(float& pitch, float& finalpitch)
{
    return EventInstance::FMOD_Studio_EventInstance_GetPitch(this->rawPtr, pitch, finalpitch);
}

RESULT EventInstance::setPitch(float pitch)
{
    return EventInstance::FMOD_Studio_EventInstance_SetPitch(this->rawPtr, pitch);
}

RESULT EventInstance::get3DAttributes(_3D_ATTRIBUTES& attributes)
{
    return EventInstance::FMOD_Studio_EventInstance_Get3DAttributes(this->rawPtr, attributes);
}

RESULT EventInstance::set3DAttributes(_3D_ATTRIBUTES attributes)
{
    return EventInstance::FMOD_Studio_EventInstance_Set3DAttributes(this->rawPtr, System::Ref(attributes));
}

RESULT EventInstance::getListenerMask(uint32_t& mask)
{
    return EventInstance::FMOD_Studio_EventInstance_GetListenerMask(this->rawPtr, mask);
}

RESULT EventInstance::setListenerMask(uint32_t mask)
{
    return EventInstance::FMOD_Studio_EventInstance_SetListenerMask(this->rawPtr, mask);
}

RESULT EventInstance::getProperty(EVENT_PROPERTY index, float& value)
{
    return EventInstance::FMOD_Studio_EventInstance_GetProperty(this->rawPtr, index, value);
}

RESULT EventInstance::setProperty(EVENT_PROPERTY index, float value)
{
    return EventInstance::FMOD_Studio_EventInstance_SetProperty(this->rawPtr, index, value);
}

RESULT EventInstance::getReverbLevel(int32_t index, float& level)
{
    return EventInstance::FMOD_Studio_EventInstance_GetReverbLevel(this->rawPtr, index, level);
}

RESULT EventInstance::setReverbLevel(int32_t index, float level)
{
    return EventInstance::FMOD_Studio_EventInstance_SetReverbLevel(this->rawPtr, index, level);
}

RESULT EventInstance::getPaused(bool& paused)
{
    return EventInstance::FMOD_Studio_EventInstance_GetPaused(this->rawPtr, paused);
}

RESULT EventInstance::setPaused(bool paused)
{
    return EventInstance::FMOD_Studio_EventInstance_SetPaused(this->rawPtr, paused);
}

RESULT EventInstance::start()
{
    return EventInstance::FMOD_Studio_EventInstance_Start(this->rawPtr);
}

RESULT EventInstance::stop(STOP_MODE mode)
{
    return EventInstance::FMOD_Studio_EventInstance_Stop(this->rawPtr, mode);
}

RESULT EventInstance::getTimelinePosition(int32_t& position)
{
    return EventInstance::FMOD_Studio_EventInstance_GetTimelinePosition(this->rawPtr, position);
}

RESULT EventInstance::setTimelinePosition(int32_t position)
{
    return EventInstance::FMOD_Studio_EventInstance_SetTimelinePosition(this->rawPtr, position);
}

RESULT EventInstance::getPlaybackState(PLAYBACK_STATE& state)
{
    return EventInstance::FMOD_Studio_EventInstance_GetPlaybackState(this->rawPtr, state);
}

RESULT EventInstance::getChannelGroup(System::SharedPtr<ChannelGroup>& group)
{
    group.reset();
    IntPtr raw = 0;
    RESULT result = EventInstance::FMOD_Studio_EventInstance_GetChannelGroup(this->rawPtr, raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    group = System::MakeObject<ChannelGroup>(raw);
    return result;
}

RESULT EventInstance::release()
{
    return EventInstance::FMOD_Studio_EventInstance_Release(this->rawPtr);
}

RESULT EventInstance::isVirtual(bool& virtualstate)
{
    return EventInstance::FMOD_Studio_EventInstance_IsVirtual(this->rawPtr, virtualstate);
}

RESULT EventInstance::getParameter(System::String name, System::SharedPtr<ParameterInstance>& instance)
{
    instance.reset();
    IntPtr raw = 0;
    RESULT result = EventInstance::FMOD_Studio_EventInstance_GetParameter(this->rawPtr, System::Text::Encoding::get_UTF8()->GetBytes(name + u"\u0000"), raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    instance = System::MakeObject<ParameterInstance>(raw);
    return result;
}

RESULT EventInstance::getParameterCount(int32_t& count)
{
    return EventInstance::FMOD_Studio_EventInstance_GetParameterCount(this->rawPtr, count);
}

RESULT EventInstance::getParameterByIndex(int32_t index, System::SharedPtr<ParameterInstance>& instance)
{
    instance.reset();
    IntPtr raw = 0;
    RESULT result = EventInstance::FMOD_Studio_EventInstance_GetParameterByIndex(this->rawPtr, index, raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    instance = System::MakeObject<ParameterInstance>(raw);
    return result;
}

RESULT EventInstance::getParameterValue(System::String name, float& value, float& finalvalue)
{
    return EventInstance::FMOD_Studio_EventInstance_GetParameterValue(this->rawPtr, System::Text::Encoding::get_UTF8()->GetBytes(name + u"\u0000"), value, finalvalue);
}

RESULT EventInstance::setParameterValue(System::String name, float value)
{
    return EventInstance::FMOD_Studio_EventInstance_SetParameterValue(this->rawPtr, System::Text::Encoding::get_UTF8()->GetBytes(name + u"\u0000"), value);
}

RESULT EventInstance::getParameterValueByIndex(int32_t index, float& value, float& finalvalue)
{
    return EventInstance::FMOD_Studio_EventInstance_GetParameterValueByIndex(this->rawPtr, index, value, finalvalue);
}

RESULT EventInstance::setParameterValueByIndex(int32_t index, float value)
{
    return EventInstance::FMOD_Studio_EventInstance_SetParameterValueByIndex(this->rawPtr, index, value);
}

RESULT EventInstance::setParameterValuesByIndices(System::ArrayPtr<int32_t> indices, System::ArrayPtr<float> values, int32_t count)
{
    return EventInstance::FMOD_Studio_EventInstance_SetParameterValuesByIndices(this->rawPtr, indices, values, count);
}

RESULT EventInstance::triggerCue()
{
    return EventInstance::FMOD_Studio_EventInstance_TriggerCue(this->rawPtr);
}

RESULT EventInstance::setCallback(EVENT_CALLBACK callback, EVENT_CALLBACK_TYPE callbackmask /* = FMOD::Studio::EVENT_CALLBACK_TYPE::ALL*/)
{
    return EventInstance::FMOD_Studio_EventInstance_SetCallback(this->rawPtr, callback, callbackmask);
}

RESULT EventInstance::getUserData(IntPtr& userdata)
{
    return EventInstance::FMOD_Studio_EventInstance_GetUserData(this->rawPtr, userdata);
}

RESULT EventInstance::setUserData(IntPtr userdata)
{
    return EventInstance::FMOD_Studio_EventInstance_SetUserData(this->rawPtr, userdata);
}

bool EventInstance::FMOD_Studio_EventInstance_IsValid(IntPtr _event)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_GetDescription(IntPtr _event, IntPtr& description)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_GetVolume(IntPtr _event, float& volume, float& finalvolume)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_SetVolume(IntPtr _event, float volume)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_GetPitch(IntPtr _event, float& pitch, float& finalpitch)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_SetPitch(IntPtr _event, float pitch)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_Get3DAttributes(IntPtr _event, _3D_ATTRIBUTES& attributes)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_Set3DAttributes(IntPtr _event, _3D_ATTRIBUTES& attributes)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_GetListenerMask(IntPtr _event, uint32_t& mask)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_SetListenerMask(IntPtr _event, uint32_t mask)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_GetProperty(IntPtr _event, EVENT_PROPERTY index, float& value)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_SetProperty(IntPtr _event, EVENT_PROPERTY index, float value)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_GetReverbLevel(IntPtr _event, int32_t index, float& level)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_SetReverbLevel(IntPtr _event, int32_t index, float level)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_GetPaused(IntPtr _event, bool& paused)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_SetPaused(IntPtr _event, bool paused)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_Start(IntPtr _event)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_Stop(IntPtr _event, STOP_MODE mode)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_GetTimelinePosition(IntPtr _event, int32_t& position)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_SetTimelinePosition(IntPtr _event, int32_t position)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_GetPlaybackState(IntPtr _event, PLAYBACK_STATE& state)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_GetChannelGroup(IntPtr _event, IntPtr& group)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_Release(IntPtr _event)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_IsVirtual(IntPtr _event, bool& virtualstate)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_GetParameter(IntPtr _event, System::ArrayPtr<uint8_t> name, IntPtr& parameter)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_GetParameterByIndex(IntPtr _event, int32_t index, IntPtr& parameter)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_GetParameterCount(IntPtr _event, int32_t& count)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_GetParameterValue(IntPtr _event, System::ArrayPtr<uint8_t> name, float& value, float& finalvalue)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_SetParameterValue(IntPtr _event, System::ArrayPtr<uint8_t> name, float value)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_GetParameterValueByIndex(IntPtr _event, int32_t index, float& value, float& finalvalue)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_SetParameterValueByIndex(IntPtr _event, int32_t index, float value)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_SetParameterValuesByIndices(IntPtr _event, System::ArrayPtr<int32_t> indices, System::ArrayPtr<float> values, int32_t count)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_TriggerCue(IntPtr _event)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_SetCallback(IntPtr _event, EVENT_CALLBACK callback, EVENT_CALLBACK_TYPE callbackmask)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_GetUserData(IntPtr _event, IntPtr& userdata)
{
}

RESULT EventInstance::FMOD_Studio_EventInstance_SetUserData(IntPtr _event, IntPtr userdata)
{
}

EventInstance::EventInstance(IntPtr raw) : HandleBase(raw)
{
}

bool EventInstance::isValidInternal()
{
    return EventInstance::FMOD_Studio_EventInstance_IsValid(this->rawPtr);
}

} // namespace Studio
} // namespace FMOD
