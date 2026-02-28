#pragma once

#include <system/array.h>
#include <cstdint>

#include "FMOD/Studio/HandleBase_.h"

namespace FMOD
{
enum class RESULT;
namespace Studio
{
class Bus;
class EventDescription;
enum class LOADING_STATE;
class VCA;
} // namespace Studio
} // namespace FMOD
namespace System
{
class Guid;
} // namespace System

namespace FMOD {

namespace Studio {

// Token: 0x020000E4 RID: 228
class Bank : public HandleBase
{
    typedef Bank ThisType;
    typedef HandleBase BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RESULT getID(System::Guid& id);
    RESULT getPath(System::String& path);
    RESULT unload();
    RESULT loadSampleData();
    RESULT unloadSampleData();
    RESULT getLoadingState(LOADING_STATE& state);
    RESULT getSampleLoadingState(LOADING_STATE& state);
    RESULT getStringCount(int32_t& count);
    RESULT getStringInfo(int32_t index, System::Guid& id, System::String& path);
    RESULT getEventCount(int32_t& count);
    RESULT getEventList(System::ArrayPtr<System::SharedPtr<EventDescription>>& array);
    RESULT getBusCount(int32_t& count);
    RESULT getBusList(System::ArrayPtr<System::SharedPtr<Bus>>& array);
    RESULT getVCACount(int32_t& count);
    RESULT getVCAList(System::ArrayPtr<System::SharedPtr<VCA>>& array);
    RESULT getUserData(IntPtr& userdata);
    RESULT setUserData(IntPtr userdata);
    
    Bank(IntPtr raw);
    
protected:

    bool isValidInternal() override;
    
private:

    static bool FMOD_Studio_Bank_IsValid(IntPtr bank);
    static RESULT FMOD_Studio_Bank_GetID(IntPtr bank, System::Guid& id);
    static RESULT FMOD_Studio_Bank_GetPath(IntPtr bank, System::ArrayPtr<uint8_t> path, int32_t size, int32_t& retrieved);
    static RESULT FMOD_Studio_Bank_Unload(IntPtr bank);
    static RESULT FMOD_Studio_Bank_LoadSampleData(IntPtr bank);
    static RESULT FMOD_Studio_Bank_UnloadSampleData(IntPtr bank);
    static RESULT FMOD_Studio_Bank_GetLoadingState(IntPtr bank, LOADING_STATE& state);
    static RESULT FMOD_Studio_Bank_GetSampleLoadingState(IntPtr bank, LOADING_STATE& state);
    static RESULT FMOD_Studio_Bank_GetStringCount(IntPtr bank, int32_t& count);
    static RESULT FMOD_Studio_Bank_GetStringInfo(IntPtr bank, int32_t index, System::Guid& id, System::ArrayPtr<uint8_t> path, int32_t size, int32_t& retrieved);
    static RESULT FMOD_Studio_Bank_GetEventCount(IntPtr bank, int32_t& count);
    static RESULT FMOD_Studio_Bank_GetEventList(IntPtr bank, System::ArrayPtr<IntPtr> array, int32_t capacity, int32_t& count);
    static RESULT FMOD_Studio_Bank_GetBusCount(IntPtr bank, int32_t& count);
    static RESULT FMOD_Studio_Bank_GetBusList(IntPtr bank, System::ArrayPtr<IntPtr> array, int32_t capacity, int32_t& count);
    static RESULT FMOD_Studio_Bank_GetVCACount(IntPtr bank, int32_t& count);
    static RESULT FMOD_Studio_Bank_GetVCAList(IntPtr bank, System::ArrayPtr<IntPtr> array, int32_t capacity, int32_t& count);
    static RESULT FMOD_Studio_Bank_GetUserData(IntPtr studiosystem, IntPtr& userdata);
    static RESULT FMOD_Studio_Bank_SetUserData(IntPtr studiosystem, IntPtr userdata);
    
};

} // namespace Studio
} // namespace FMOD


