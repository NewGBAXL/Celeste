#include "FMOD/Studio/CommandReplay.h"

#include <system/text/encoding.h>
#include <system/guid.h>
#include <system/default.h>

#include "FMOD/Studio/System.h"
#include "FMOD/Studio/PLAYBACK_STATE.h"
#include "FMOD/Studio/LOAD_BANK_FLAGS.h"
#include "FMOD/Studio/COMMAND_INFO_INTERNAL.h"
#include "FMOD/Studio/COMMAND_INFO.h"
#include "FMOD/StringWrapper.h"
#include "FMOD/RESULT.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(1215231616u, ::FMOD::Studio::CommandReplay, ThisTypeBaseTypesInfo);

RESULT CommandReplay::getSystem(System::SharedPtr<System>& system)
{
    system.reset();
    IntPtr raw = 0;
    RESULT result = CommandReplay::FMOD_Studio_CommandReplay_GetSystem(this->rawPtr, raw);
    if (result == FMOD::RESULT::OK)
    {
        system = System::MakeObject<System>(raw);
    }
    return result;
}

RESULT CommandReplay::getLength(float& totalTime)
{
    return CommandReplay::FMOD_Studio_CommandReplay_GetLength(this->rawPtr, totalTime);
}

RESULT CommandReplay::getCommandCount(int32_t& count)
{
    return CommandReplay::FMOD_Studio_CommandReplay_GetCommandCount(this->rawPtr, count);
}

RESULT CommandReplay::getCommandInfo(int32_t commandIndex, COMMAND_INFO& info)
{
    COMMAND_INFO_INTERNAL command_INFO_INTERNAL = System::Default<COMMAND_INFO_INTERNAL>();
    RESULT result = CommandReplay::FMOD_Studio_CommandReplay_GetCommandInfo(this->rawPtr, commandIndex, command_INFO_INTERNAL);
    if (result != FMOD::RESULT::OK)
    {
        info = System::Default<COMMAND_INFO>();
        return result;
    }
    info = command_INFO_INTERNAL.createPublic();
    return result;
}

RESULT CommandReplay::getCommandString(int32_t commandIndex, System::String& description)
{
    description.reset();
    System::ArrayPtr<uint8_t> array = System::MakeArray<uint8_t>(8, 0);
    RESULT result;
    for (; ; )
    {
        result = CommandReplay::FMOD_Studio_CommandReplay_GetCommandString(this->rawPtr, commandIndex, array, array->get_Length());
        if (result != FMOD::RESULT::ERR_TRUNCATED)
        {
            break;
        }
        array = System::MakeArray<uint8_t>(2 * array->get_Length(), 0);
    }
    if (result == FMOD::RESULT::OK)
    {
        int32_t num = 0;
        while (array[num] != 0)
        {
            num++;
        }
        description = System::Text::Encoding::get_UTF8()->GetString(array, 0, num);
    }
    return result;
}

RESULT CommandReplay::getCommandAtTime(float time, int32_t& commandIndex)
{
    return CommandReplay::FMOD_Studio_CommandReplay_GetCommandAtTime(this->rawPtr, time, commandIndex);
}

RESULT CommandReplay::setBankPath(System::String bankPath)
{
    return CommandReplay::FMOD_Studio_CommandReplay_SetBankPath(this->rawPtr, System::Text::Encoding::get_UTF8()->GetBytes(bankPath + u"\u0000"));
}

RESULT CommandReplay::start()
{
    return CommandReplay::FMOD_Studio_CommandReplay_Start(this->rawPtr);
}

RESULT CommandReplay::stop()
{
    return CommandReplay::FMOD_Studio_CommandReplay_Stop(this->rawPtr);
}

RESULT CommandReplay::seekToTime(float time)
{
    return CommandReplay::FMOD_Studio_CommandReplay_SeekToTime(this->rawPtr, time);
}

RESULT CommandReplay::seekToCommand(int32_t commandIndex)
{
    return CommandReplay::FMOD_Studio_CommandReplay_SeekToCommand(this->rawPtr, commandIndex);
}

RESULT CommandReplay::getPaused(bool& paused)
{
    return CommandReplay::FMOD_Studio_CommandReplay_GetPaused(this->rawPtr, paused);
}

RESULT CommandReplay::setPaused(bool paused)
{
    return CommandReplay::FMOD_Studio_CommandReplay_SetPaused(this->rawPtr, paused);
}

RESULT CommandReplay::getPlaybackState(PLAYBACK_STATE& state)
{
    return CommandReplay::FMOD_Studio_CommandReplay_GetPlaybackState(this->rawPtr, state);
}

RESULT CommandReplay::getCurrentCommand(int32_t& commandIndex, float& currentTime)
{
    return CommandReplay::FMOD_Studio_CommandReplay_GetCurrentCommand(this->rawPtr, commandIndex, currentTime);
}

RESULT CommandReplay::release()
{
    return CommandReplay::FMOD_Studio_CommandReplay_Release(this->rawPtr);
}

RESULT CommandReplay::setFrameCallback(COMMANDREPLAY_FRAME_CALLBACK callback)
{
    return CommandReplay::FMOD_Studio_CommandReplay_SetFrameCallback(this->rawPtr, callback);
}

RESULT CommandReplay::setLoadBankCallback(COMMANDREPLAY_LOAD_BANK_CALLBACK callback)
{
    return CommandReplay::FMOD_Studio_CommandReplay_SetLoadBankCallback(this->rawPtr, callback);
}

RESULT CommandReplay::setCreateInstanceCallback(COMMANDREPLAY_CREATE_INSTANCE_CALLBACK callback)
{
    return CommandReplay::FMOD_Studio_CommandReplay_SetCreateInstanceCallback(this->rawPtr, callback);
}

RESULT CommandReplay::getUserData(IntPtr& userdata)
{
    return CommandReplay::FMOD_Studio_CommandReplay_GetUserData(this->rawPtr, userdata);
}

RESULT CommandReplay::setUserData(IntPtr userdata)
{
    return CommandReplay::FMOD_Studio_CommandReplay_SetUserData(this->rawPtr, userdata);
}

bool CommandReplay::FMOD_Studio_CommandReplay_IsValid(IntPtr replay)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_GetSystem(IntPtr replay, IntPtr& system)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_GetLength(IntPtr replay, float& totalTime)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_GetCommandCount(IntPtr replay, int32_t& count)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_GetCommandInfo(IntPtr replay, int32_t commandIndex, COMMAND_INFO_INTERNAL& info)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_GetCommandString(IntPtr replay, int32_t commandIndex, System::ArrayPtr<uint8_t> description, int32_t capacity)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_GetCommandAtTime(IntPtr replay, float time, int32_t& commandIndex)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_SetBankPath(IntPtr replay, System::ArrayPtr<uint8_t> bankPath)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_Start(IntPtr replay)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_Stop(IntPtr replay)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_SeekToTime(IntPtr replay, float time)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_SeekToCommand(IntPtr replay, int32_t commandIndex)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_GetPaused(IntPtr replay, bool& paused)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_SetPaused(IntPtr replay, bool paused)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_GetPlaybackState(IntPtr replay, PLAYBACK_STATE& state)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_GetCurrentCommand(IntPtr replay, int32_t& commandIndex, float& currentTime)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_Release(IntPtr replay)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_SetFrameCallback(IntPtr replay, COMMANDREPLAY_FRAME_CALLBACK callback)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_SetLoadBankCallback(IntPtr replay, COMMANDREPLAY_LOAD_BANK_CALLBACK callback)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_SetCreateInstanceCallback(IntPtr replay, COMMANDREPLAY_CREATE_INSTANCE_CALLBACK callback)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_GetUserData(IntPtr replay, IntPtr& userdata)
{
}

RESULT CommandReplay::FMOD_Studio_CommandReplay_SetUserData(IntPtr replay, IntPtr userdata)
{
}

CommandReplay::CommandReplay(IntPtr raw) : HandleBase(raw)
{
}

bool CommandReplay::isValidInternal()
{
    return CommandReplay::FMOD_Studio_CommandReplay_IsValid(this->rawPtr);
}

} // namespace Studio
} // namespace FMOD
