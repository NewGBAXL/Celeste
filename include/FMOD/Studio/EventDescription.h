#pragma once

#include <system/multicast_delegate.h>
#include <system/enum_helpers.h>
#include <system/array.h>
#include <cstdint>

#include "FMOD/Studio/HandleBase_.h"
#include "FMOD/Studio/EVENT_CALLBACK_TYPE.h"

namespace FMOD
{
enum class RESULT;
namespace Studio
{
using EVENT_CALLBACK = System::MulticastDelegate<FMOD::RESULT(FMOD::Studio::EVENT_CALLBACK_TYPE, IntPtr, IntPtr)>;
class EventInstance;
enum class LOADING_STATE;
class PARAMETER_DESCRIPTION;
class PARAMETER_DESCRIPTION_INTERNAL;
class USER_PROPERTY;
class USER_PROPERTY_INTERNAL;
} // namespace Studio
} // namespace FMOD
namespace System
{
class Guid;
} // namespace System

namespace FMOD {

namespace Studio {

// Token: 0x020000DF RID: 223
class EventDescription : public HandleBase
{
    typedef EventDescription ThisType;
    typedef HandleBase BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RESULT getID(System::Guid& id);
    RESULT getPath(System::String& path);
    RESULT getParameterCount(int32_t& count);
    RESULT getParameterByIndex(int32_t index, PARAMETER_DESCRIPTION& parameter);
    RESULT getParameter(System::String name, PARAMETER_DESCRIPTION& parameter);
    RESULT getUserPropertyCount(int32_t& count);
    RESULT getUserPropertyByIndex(int32_t index, USER_PROPERTY& property);
    RESULT getUserProperty(System::String name, USER_PROPERTY& property);
    RESULT getLength(int32_t& length);
    RESULT getMinimumDistance(float& distance);
    RESULT getMaximumDistance(float& distance);
    RESULT getSoundSize(float& size);
    RESULT isSnapshot(bool& snapshot);
    RESULT isOneshot(bool& oneshot);
    RESULT isStream(bool& isStream);
    RESULT is3D(bool& is3D);
    RESULT hasCue(bool& cue);
    RESULT createInstance(System::SharedPtr<EventInstance>& instance);
    RESULT getInstanceCount(int32_t& count);
    RESULT getInstanceList(System::ArrayPtr<System::SharedPtr<EventInstance>>& array);
    RESULT loadSampleData();
    RESULT unloadSampleData();
    RESULT getSampleLoadingState(LOADING_STATE& state);
    RESULT releaseAllInstances();
    RESULT setCallback(EVENT_CALLBACK callback, EVENT_CALLBACK_TYPE callbackmask = FMOD::Studio::EVENT_CALLBACK_TYPE::ALL);
    RESULT getUserData(IntPtr& userdata);
    RESULT setUserData(IntPtr userdata);
    
    EventDescription(IntPtr raw);
    
protected:

    bool isValidInternal() override;
    
private:

    static bool FMOD_Studio_EventDescription_IsValid(IntPtr eventdescription);
    static RESULT FMOD_Studio_EventDescription_GetID(IntPtr eventdescription, System::Guid& id);
    static RESULT FMOD_Studio_EventDescription_GetPath(IntPtr eventdescription, System::ArrayPtr<uint8_t> path, int32_t size, int32_t& retrieved);
    static RESULT FMOD_Studio_EventDescription_GetParameterCount(IntPtr eventdescription, int32_t& count);
    static RESULT FMOD_Studio_EventDescription_GetParameterByIndex(IntPtr eventdescription, int32_t index, PARAMETER_DESCRIPTION_INTERNAL& parameter);
    static RESULT FMOD_Studio_EventDescription_GetParameter(IntPtr eventdescription, System::ArrayPtr<uint8_t> name, PARAMETER_DESCRIPTION_INTERNAL& parameter);
    static RESULT FMOD_Studio_EventDescription_GetUserPropertyCount(IntPtr eventdescription, int32_t& count);
    static RESULT FMOD_Studio_EventDescription_GetUserPropertyByIndex(IntPtr eventdescription, int32_t index, USER_PROPERTY_INTERNAL& property);
    static RESULT FMOD_Studio_EventDescription_GetUserProperty(IntPtr eventdescription, System::ArrayPtr<uint8_t> name, USER_PROPERTY_INTERNAL& property);
    static RESULT FMOD_Studio_EventDescription_GetLength(IntPtr eventdescription, int32_t& length);
    static RESULT FMOD_Studio_EventDescription_GetMinimumDistance(IntPtr eventdescription, float& distance);
    static RESULT FMOD_Studio_EventDescription_GetMaximumDistance(IntPtr eventdescription, float& distance);
    static RESULT FMOD_Studio_EventDescription_GetSoundSize(IntPtr eventdescription, float& size);
    static RESULT FMOD_Studio_EventDescription_IsSnapshot(IntPtr eventdescription, bool& snapshot);
    static RESULT FMOD_Studio_EventDescription_IsOneshot(IntPtr eventdescription, bool& oneshot);
    static RESULT FMOD_Studio_EventDescription_IsStream(IntPtr eventdescription, bool& isStream);
    static RESULT FMOD_Studio_EventDescription_Is3D(IntPtr eventdescription, bool& is3D);
    static RESULT FMOD_Studio_EventDescription_HasCue(IntPtr eventdescription, bool& cue);
    static RESULT FMOD_Studio_EventDescription_CreateInstance(IntPtr eventdescription, IntPtr& instance);
    static RESULT FMOD_Studio_EventDescription_GetInstanceCount(IntPtr eventdescription, int32_t& count);
    static RESULT FMOD_Studio_EventDescription_GetInstanceList(IntPtr eventdescription, System::ArrayPtr<IntPtr> array, int32_t capacity, int32_t& count);
    static RESULT FMOD_Studio_EventDescription_LoadSampleData(IntPtr eventdescription);
    static RESULT FMOD_Studio_EventDescription_UnloadSampleData(IntPtr eventdescription);
    static RESULT FMOD_Studio_EventDescription_GetSampleLoadingState(IntPtr eventdescription, LOADING_STATE& state);
    static RESULT FMOD_Studio_EventDescription_ReleaseAllInstances(IntPtr eventdescription);
    static RESULT FMOD_Studio_EventDescription_SetCallback(IntPtr eventdescription, EVENT_CALLBACK callback, EVENT_CALLBACK_TYPE callbackmask);
    static RESULT FMOD_Studio_EventDescription_GetUserData(IntPtr eventdescription, IntPtr& userdata);
    static RESULT FMOD_Studio_EventDescription_SetUserData(IntPtr eventdescription, IntPtr userdata);
    
};

} // namespace Studio
} // namespace FMOD


