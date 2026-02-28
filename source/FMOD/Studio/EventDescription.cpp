#include "FMOD/Studio/EventDescription.h"

#include <system/text/encoding.h>
#include <system/guid.h>
#include <system/default.h>

#include "FMOD/Studio/USER_PROPERTY_INTERNAL.h"
#include "FMOD/Studio/USER_PROPERTY.h"
#include "FMOD/Studio/PARAMETER_DESCRIPTION_INTERNAL.h"
#include "FMOD/Studio/PARAMETER_DESCRIPTION.h"
#include "FMOD/Studio/LOADING_STATE.h"
#include "FMOD/Studio/EventInstance.h"
#include "FMOD/RESULT.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(956449716u, ::FMOD::Studio::EventDescription, ThisTypeBaseTypesInfo);

RESULT EventDescription::getID(System::Guid& id)
{
    return EventDescription::FMOD_Studio_EventDescription_GetID(this->rawPtr, id);
}

RESULT EventDescription::getPath(System::String& path)
{
    path.reset();
    System::ArrayPtr<uint8_t> array = System::MakeArray<uint8_t>(256, 0);
    int32_t num = 0;
    RESULT result = EventDescription::FMOD_Studio_EventDescription_GetPath(this->rawPtr, array, array->get_Length(), num);
    if (result == FMOD::RESULT::ERR_TRUNCATED)
    {
        array = System::MakeArray<uint8_t>(num, 0);
        result = EventDescription::FMOD_Studio_EventDescription_GetPath(this->rawPtr, array, array->get_Length(), num);
    }
    if (result == FMOD::RESULT::OK)
    {
        path = System::Text::Encoding::get_UTF8()->GetString(array, 0, num - 1);
    }
    return result;
}

RESULT EventDescription::getParameterCount(int32_t& count)
{
    return EventDescription::FMOD_Studio_EventDescription_GetParameterCount(this->rawPtr, count);
}

RESULT EventDescription::getParameterByIndex(int32_t index, PARAMETER_DESCRIPTION& parameter)
{
    parameter = System::Default<PARAMETER_DESCRIPTION>();
    PARAMETER_DESCRIPTION_INTERNAL parameter_DESCRIPTION_INTERNAL;
    RESULT result = EventDescription::FMOD_Studio_EventDescription_GetParameterByIndex(this->rawPtr, index, parameter_DESCRIPTION_INTERNAL);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    parameter_DESCRIPTION_INTERNAL.assign(parameter);
    return result;
}

RESULT EventDescription::getParameter(System::String name, PARAMETER_DESCRIPTION& parameter)
{
    parameter = System::Default<PARAMETER_DESCRIPTION>();
    PARAMETER_DESCRIPTION_INTERNAL parameter_DESCRIPTION_INTERNAL;
    RESULT result = EventDescription::FMOD_Studio_EventDescription_GetParameter(this->rawPtr, System::Text::Encoding::get_UTF8()->GetBytes(name + u"\u0000"), parameter_DESCRIPTION_INTERNAL);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    parameter_DESCRIPTION_INTERNAL.assign(parameter);
    return result;
}

RESULT EventDescription::getUserPropertyCount(int32_t& count)
{
    return EventDescription::FMOD_Studio_EventDescription_GetUserPropertyCount(this->rawPtr, count);
}

RESULT EventDescription::getUserPropertyByIndex(int32_t index, USER_PROPERTY& property)
{
    USER_PROPERTY_INTERNAL user_PROPERTY_INTERNAL;
    RESULT result = EventDescription::FMOD_Studio_EventDescription_GetUserPropertyByIndex(this->rawPtr, index, user_PROPERTY_INTERNAL);
    if (result != FMOD::RESULT::OK)
    {
        property = System::Default<USER_PROPERTY>();
        return result;
    }
    property = user_PROPERTY_INTERNAL.createPublic();
    return FMOD::RESULT::OK;
}

RESULT EventDescription::getUserProperty(System::String name, USER_PROPERTY& property)
{
    USER_PROPERTY_INTERNAL user_PROPERTY_INTERNAL;
    RESULT result = EventDescription::FMOD_Studio_EventDescription_GetUserProperty(this->rawPtr, System::Text::Encoding::get_UTF8()->GetBytes(name + u"\u0000"), user_PROPERTY_INTERNAL);
    if (result != FMOD::RESULT::OK)
    {
        property = System::Default<USER_PROPERTY>();
        return result;
    }
    property = user_PROPERTY_INTERNAL.createPublic();
    return FMOD::RESULT::OK;
}

RESULT EventDescription::getLength(int32_t& length)
{
    return EventDescription::FMOD_Studio_EventDescription_GetLength(this->rawPtr, length);
}

RESULT EventDescription::getMinimumDistance(float& distance)
{
    return EventDescription::FMOD_Studio_EventDescription_GetMinimumDistance(this->rawPtr, distance);
}

RESULT EventDescription::getMaximumDistance(float& distance)
{
    return EventDescription::FMOD_Studio_EventDescription_GetMaximumDistance(this->rawPtr, distance);
}

RESULT EventDescription::getSoundSize(float& size)
{
    return EventDescription::FMOD_Studio_EventDescription_GetSoundSize(this->rawPtr, size);
}

RESULT EventDescription::isSnapshot(bool& snapshot)
{
    return EventDescription::FMOD_Studio_EventDescription_IsSnapshot(this->rawPtr, snapshot);
}

RESULT EventDescription::isOneshot(bool& oneshot)
{
    return EventDescription::FMOD_Studio_EventDescription_IsOneshot(this->rawPtr, oneshot);
}

RESULT EventDescription::isStream(bool& isStream)
{
    return EventDescription::FMOD_Studio_EventDescription_IsStream(this->rawPtr, isStream);
}

RESULT EventDescription::is3D(bool& is3D)
{
    return EventDescription::FMOD_Studio_EventDescription_Is3D(this->rawPtr, is3D);
}

RESULT EventDescription::hasCue(bool& cue)
{
    return EventDescription::FMOD_Studio_EventDescription_HasCue(this->rawPtr, cue);
}

RESULT EventDescription::createInstance(System::SharedPtr<EventInstance>& instance)
{
    instance.reset();
    IntPtr raw = 0;
    RESULT result = EventDescription::FMOD_Studio_EventDescription_CreateInstance(this->rawPtr, raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    instance = System::MakeObject<EventInstance>(raw);
    return result;
}

RESULT EventDescription::getInstanceCount(int32_t& count)
{
    return EventDescription::FMOD_Studio_EventDescription_GetInstanceCount(this->rawPtr, count);
}

RESULT EventDescription::getInstanceList(System::ArrayPtr<System::SharedPtr<EventInstance>>& array)
{
    array.reset();
    int32_t num;
    RESULT result = EventDescription::FMOD_Studio_EventDescription_GetInstanceCount(this->rawPtr, num);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    if (num == 0)
    {
        array = System::MakeArray<System::SharedPtr<FMOD::Studio::EventInstance>>(0);
        return result;
    }
    System::ArrayPtr<IntPtr> array2 = System::MakeArray<IntPtr>(num, IntPtrZero);
    int32_t num2;
    result = EventDescription::FMOD_Studio_EventDescription_GetInstanceList(this->rawPtr, array2, num, num2);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    if (num2 > num)
    {
        num2 = num;
    }
    array = System::MakeArray<System::SharedPtr<FMOD::Studio::EventInstance>>(num2);
    for (int32_t i = 0; i < num2; i++)
    {
        array[i] = System::MakeObject<EventInstance>(array2[i]);
    }
    return FMOD::RESULT::OK;
}

RESULT EventDescription::loadSampleData()
{
    return EventDescription::FMOD_Studio_EventDescription_LoadSampleData(this->rawPtr);
}

RESULT EventDescription::unloadSampleData()
{
    return EventDescription::FMOD_Studio_EventDescription_UnloadSampleData(this->rawPtr);
}

RESULT EventDescription::getSampleLoadingState(LOADING_STATE& state)
{
    return EventDescription::FMOD_Studio_EventDescription_GetSampleLoadingState(this->rawPtr, state);
}

RESULT EventDescription::releaseAllInstances()
{
    return EventDescription::FMOD_Studio_EventDescription_ReleaseAllInstances(this->rawPtr);
}

RESULT EventDescription::setCallback(EVENT_CALLBACK callback, EVENT_CALLBACK_TYPE callbackmask /* = FMOD::Studio::EVENT_CALLBACK_TYPE::ALL*/)
{
    return EventDescription::FMOD_Studio_EventDescription_SetCallback(this->rawPtr, callback, callbackmask);
}

RESULT EventDescription::getUserData(IntPtr& userdata)
{
    return EventDescription::FMOD_Studio_EventDescription_GetUserData(this->rawPtr, userdata);
}

RESULT EventDescription::setUserData(IntPtr userdata)
{
    return EventDescription::FMOD_Studio_EventDescription_SetUserData(this->rawPtr, userdata);
}

bool EventDescription::FMOD_Studio_EventDescription_IsValid(IntPtr eventdescription)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_GetID(IntPtr eventdescription, System::Guid& id)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_GetPath(IntPtr eventdescription, System::ArrayPtr<uint8_t> path, int32_t size, int32_t& retrieved)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_GetParameterCount(IntPtr eventdescription, int32_t& count)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_GetParameterByIndex(IntPtr eventdescription, int32_t index, PARAMETER_DESCRIPTION_INTERNAL& parameter)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_GetParameter(IntPtr eventdescription, System::ArrayPtr<uint8_t> name, PARAMETER_DESCRIPTION_INTERNAL& parameter)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_GetUserPropertyCount(IntPtr eventdescription, int32_t& count)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_GetUserPropertyByIndex(IntPtr eventdescription, int32_t index, USER_PROPERTY_INTERNAL& property)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_GetUserProperty(IntPtr eventdescription, System::ArrayPtr<uint8_t> name, USER_PROPERTY_INTERNAL& property)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_GetLength(IntPtr eventdescription, int32_t& length)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_GetMinimumDistance(IntPtr eventdescription, float& distance)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_GetMaximumDistance(IntPtr eventdescription, float& distance)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_GetSoundSize(IntPtr eventdescription, float& size)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_IsSnapshot(IntPtr eventdescription, bool& snapshot)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_IsOneshot(IntPtr eventdescription, bool& oneshot)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_IsStream(IntPtr eventdescription, bool& isStream)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_Is3D(IntPtr eventdescription, bool& is3D)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_HasCue(IntPtr eventdescription, bool& cue)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_CreateInstance(IntPtr eventdescription, IntPtr& instance)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_GetInstanceCount(IntPtr eventdescription, int32_t& count)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_GetInstanceList(IntPtr eventdescription, System::ArrayPtr<IntPtr> array, int32_t capacity, int32_t& count)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_LoadSampleData(IntPtr eventdescription)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_UnloadSampleData(IntPtr eventdescription)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_GetSampleLoadingState(IntPtr eventdescription, LOADING_STATE& state)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_ReleaseAllInstances(IntPtr eventdescription)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_SetCallback(IntPtr eventdescription, EVENT_CALLBACK callback, EVENT_CALLBACK_TYPE callbackmask)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_GetUserData(IntPtr eventdescription, IntPtr& userdata)
{
}

RESULT EventDescription::FMOD_Studio_EventDescription_SetUserData(IntPtr eventdescription, IntPtr userdata)
{
}

EventDescription::EventDescription(IntPtr raw) : HandleBase(raw)
{
}

bool EventDescription::isValidInternal()
{
    return EventDescription::FMOD_Studio_EventDescription_IsValid(this->rawPtr);
}

} // namespace Studio
} // namespace FMOD
