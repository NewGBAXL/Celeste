#pragma once

#include <system/multicast_delegate.h>
#include <system/enum_helpers.h>
#include <system/array.h>
#include <cstdint>

#include "FMOD/Studio/HandleBase_.h"

namespace System
{
class Guid;
} // namespace System
namespace FMOD
{
enum class RESULT;
class StringWrapper;
namespace Studio
{
class COMMAND_INFO;
class COMMAND_INFO_INTERNAL;
using COMMANDREPLAY_CREATE_INSTANCE_CALLBACK = System::MulticastDelegate<FMOD::RESULT(IntPtr, IntPtr, IntPtr, IntPtr&, IntPtr)>;
using COMMANDREPLAY_FRAME_CALLBACK = System::MulticastDelegate<FMOD::RESULT(IntPtr, int32_t, float, IntPtr)>;
enum class LOAD_BANK_FLAGS : uint32_t;
using COMMANDREPLAY_LOAD_BANK_CALLBACK = System::MulticastDelegate<FMOD::RESULT(IntPtr, System::Guid&, FMOD::StringWrapper, FMOD::Studio::LOAD_BANK_FLAGS, IntPtr&, IntPtr)>;
enum class PLAYBACK_STATE;
class System;
} // namespace Studio
} // namespace FMOD

namespace FMOD {

namespace Studio {

// Token: 0x020000E5 RID: 229
class CommandReplay : public HandleBase
{
    typedef CommandReplay ThisType;
    typedef HandleBase BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RESULT getSystem(System::SharedPtr<System>& system);
    RESULT getLength(float& totalTime);
    RESULT getCommandCount(int32_t& count);
    RESULT getCommandInfo(int32_t commandIndex, COMMAND_INFO& info);
    RESULT getCommandString(int32_t commandIndex, System::String& description);
    RESULT getCommandAtTime(float time, int32_t& commandIndex);
    RESULT setBankPath(System::String bankPath);
    RESULT start();
    RESULT stop();
    RESULT seekToTime(float time);
    RESULT seekToCommand(int32_t commandIndex);
    RESULT getPaused(bool& paused);
    RESULT setPaused(bool paused);
    RESULT getPlaybackState(PLAYBACK_STATE& state);
    RESULT getCurrentCommand(int32_t& commandIndex, float& currentTime);
    RESULT release();
    RESULT setFrameCallback(COMMANDREPLAY_FRAME_CALLBACK callback);
    RESULT setLoadBankCallback(COMMANDREPLAY_LOAD_BANK_CALLBACK callback);
    RESULT setCreateInstanceCallback(COMMANDREPLAY_CREATE_INSTANCE_CALLBACK callback);
    RESULT getUserData(IntPtr& userdata);
    RESULT setUserData(IntPtr userdata);
    
    CommandReplay(IntPtr raw);
    
protected:

    bool isValidInternal() override;
    
private:

    static bool FMOD_Studio_CommandReplay_IsValid(IntPtr replay);
    static RESULT FMOD_Studio_CommandReplay_GetSystem(IntPtr replay, IntPtr& system);
    static RESULT FMOD_Studio_CommandReplay_GetLength(IntPtr replay, float& totalTime);
    static RESULT FMOD_Studio_CommandReplay_GetCommandCount(IntPtr replay, int32_t& count);
    static RESULT FMOD_Studio_CommandReplay_GetCommandInfo(IntPtr replay, int32_t commandIndex, COMMAND_INFO_INTERNAL& info);
    static RESULT FMOD_Studio_CommandReplay_GetCommandString(IntPtr replay, int32_t commandIndex, System::ArrayPtr<uint8_t> description, int32_t capacity);
    static RESULT FMOD_Studio_CommandReplay_GetCommandAtTime(IntPtr replay, float time, int32_t& commandIndex);
    static RESULT FMOD_Studio_CommandReplay_SetBankPath(IntPtr replay, System::ArrayPtr<uint8_t> bankPath);
    static RESULT FMOD_Studio_CommandReplay_Start(IntPtr replay);
    static RESULT FMOD_Studio_CommandReplay_Stop(IntPtr replay);
    static RESULT FMOD_Studio_CommandReplay_SeekToTime(IntPtr replay, float time);
    static RESULT FMOD_Studio_CommandReplay_SeekToCommand(IntPtr replay, int32_t commandIndex);
    static RESULT FMOD_Studio_CommandReplay_GetPaused(IntPtr replay, bool& paused);
    static RESULT FMOD_Studio_CommandReplay_SetPaused(IntPtr replay, bool paused);
    static RESULT FMOD_Studio_CommandReplay_GetPlaybackState(IntPtr replay, PLAYBACK_STATE& state);
    static RESULT FMOD_Studio_CommandReplay_GetCurrentCommand(IntPtr replay, int32_t& commandIndex, float& currentTime);
    static RESULT FMOD_Studio_CommandReplay_Release(IntPtr replay);
    static RESULT FMOD_Studio_CommandReplay_SetFrameCallback(IntPtr replay, COMMANDREPLAY_FRAME_CALLBACK callback);
    static RESULT FMOD_Studio_CommandReplay_SetLoadBankCallback(IntPtr replay, COMMANDREPLAY_LOAD_BANK_CALLBACK callback);
    static RESULT FMOD_Studio_CommandReplay_SetCreateInstanceCallback(IntPtr replay, COMMANDREPLAY_CREATE_INSTANCE_CALLBACK callback);
    static RESULT FMOD_Studio_CommandReplay_GetUserData(IntPtr replay, IntPtr& userdata);
    static RESULT FMOD_Studio_CommandReplay_SetUserData(IntPtr replay, IntPtr userdata);
    
};

} // namespace Studio
} // namespace FMOD


