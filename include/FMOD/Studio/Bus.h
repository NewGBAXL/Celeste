#pragma once

#include <system/array.h>
#include <cstdint>

#include "FMOD/Studio/HandleBase_.h"

namespace FMOD
{
class ChannelGroup;
enum class RESULT;
namespace Studio
{
enum class STOP_MODE;
} // namespace Studio
} // namespace FMOD
namespace System
{
class Guid;
} // namespace System

namespace FMOD {

namespace Studio {

// Token: 0x020000E2 RID: 226
class Bus : public HandleBase
{
    typedef Bus ThisType;
    typedef HandleBase BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RESULT getID(System::Guid& id);
    RESULT getPath(System::String& path);
    RESULT getVolume(float& volume, float& finalvolume);
    RESULT setVolume(float volume);
    RESULT getPaused(bool& paused);
    RESULT setPaused(bool paused);
    RESULT getMute(bool& mute);
    RESULT setMute(bool mute);
    RESULT stopAllEvents(STOP_MODE mode);
    RESULT lockChannelGroup();
    RESULT unlockChannelGroup();
    RESULT getChannelGroup(System::SharedPtr<ChannelGroup>& group);
    
    Bus(IntPtr raw);
    
protected:

    bool isValidInternal() override;
    
private:

    static bool FMOD_Studio_Bus_IsValid(IntPtr bus);
    static RESULT FMOD_Studio_Bus_GetID(IntPtr bus, System::Guid& id);
    static RESULT FMOD_Studio_Bus_GetPath(IntPtr bus, System::ArrayPtr<uint8_t> path, int32_t size, int32_t& retrieved);
    static RESULT FMOD_Studio_Bus_GetVolume(IntPtr bus, float& volume, float& finalvolume);
    static RESULT FMOD_Studio_Bus_SetVolume(IntPtr bus, float volume);
    static RESULT FMOD_Studio_Bus_GetPaused(IntPtr bus, bool& paused);
    static RESULT FMOD_Studio_Bus_SetPaused(IntPtr bus, bool paused);
    static RESULT FMOD_Studio_Bus_GetMute(IntPtr bus, bool& mute);
    static RESULT FMOD_Studio_Bus_SetMute(IntPtr bus, bool mute);
    static RESULT FMOD_Studio_Bus_StopAllEvents(IntPtr bus, STOP_MODE mode);
    static RESULT FMOD_Studio_Bus_LockChannelGroup(IntPtr bus);
    static RESULT FMOD_Studio_Bus_UnlockChannelGroup(IntPtr bus);
    static RESULT FMOD_Studio_Bus_GetChannelGroup(IntPtr bus, IntPtr& group);
    
};

} // namespace Studio
} // namespace FMOD


