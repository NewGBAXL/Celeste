#include "FMOD/Studio/Bus.h"

#include <system/text/encoding.h>
#include <system/guid.h>

#include "FMOD/Studio/STOP_MODE.h"
#include "FMOD/RESULT.h"
#include "FMOD/ChannelGroup.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(986708078u, ::FMOD::Studio::Bus, ThisTypeBaseTypesInfo);

RESULT Bus::getID(System::Guid& id)
{
    return Bus::FMOD_Studio_Bus_GetID(this->rawPtr, id);
}

RESULT Bus::getPath(System::String& path)
{
    path.reset();
    System::ArrayPtr<uint8_t> array = System::MakeArray<uint8_t>(256, 0);
    int32_t num = 0;
    RESULT result = Bus::FMOD_Studio_Bus_GetPath(this->rawPtr, array, array->get_Length(), num);
    if (result == FMOD::RESULT::ERR_TRUNCATED)
    {
        array = System::MakeArray<uint8_t>(num, 0);
        result = Bus::FMOD_Studio_Bus_GetPath(this->rawPtr, array, array->get_Length(), num);
    }
    if (result == FMOD::RESULT::OK)
    {
        path = System::Text::Encoding::get_UTF8()->GetString(array, 0, num - 1);
    }
    return result;
}

RESULT Bus::getVolume(float& volume, float& finalvolume)
{
    return Bus::FMOD_Studio_Bus_GetVolume(this->rawPtr, volume, finalvolume);
}

RESULT Bus::setVolume(float volume)
{
    return Bus::FMOD_Studio_Bus_SetVolume(this->rawPtr, volume);
}

RESULT Bus::getPaused(bool& paused)
{
    return Bus::FMOD_Studio_Bus_GetPaused(this->rawPtr, paused);
}

RESULT Bus::setPaused(bool paused)
{
    return Bus::FMOD_Studio_Bus_SetPaused(this->rawPtr, paused);
}

RESULT Bus::getMute(bool& mute)
{
    return Bus::FMOD_Studio_Bus_GetMute(this->rawPtr, mute);
}

RESULT Bus::setMute(bool mute)
{
    return Bus::FMOD_Studio_Bus_SetMute(this->rawPtr, mute);
}

RESULT Bus::stopAllEvents(STOP_MODE mode)
{
    return Bus::FMOD_Studio_Bus_StopAllEvents(this->rawPtr, mode);
}

RESULT Bus::lockChannelGroup()
{
    return Bus::FMOD_Studio_Bus_LockChannelGroup(this->rawPtr);
}

RESULT Bus::unlockChannelGroup()
{
    return Bus::FMOD_Studio_Bus_UnlockChannelGroup(this->rawPtr);
}

RESULT Bus::getChannelGroup(System::SharedPtr<ChannelGroup>& group)
{
    group.reset();
    IntPtr raw = 0;
    RESULT result = Bus::FMOD_Studio_Bus_GetChannelGroup(this->rawPtr, raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    group = System::MakeObject<ChannelGroup>(raw);
    return result;
}

bool Bus::FMOD_Studio_Bus_IsValid(IntPtr bus)
{
}

RESULT Bus::FMOD_Studio_Bus_GetID(IntPtr bus, System::Guid& id)
{
}

RESULT Bus::FMOD_Studio_Bus_GetPath(IntPtr bus, System::ArrayPtr<uint8_t> path, int32_t size, int32_t& retrieved)
{
}

RESULT Bus::FMOD_Studio_Bus_GetVolume(IntPtr bus, float& volume, float& finalvolume)
{
}

RESULT Bus::FMOD_Studio_Bus_SetVolume(IntPtr bus, float volume)
{
}

RESULT Bus::FMOD_Studio_Bus_GetPaused(IntPtr bus, bool& paused)
{
}

RESULT Bus::FMOD_Studio_Bus_SetPaused(IntPtr bus, bool paused)
{
}

RESULT Bus::FMOD_Studio_Bus_GetMute(IntPtr bus, bool& mute)
{
}

RESULT Bus::FMOD_Studio_Bus_SetMute(IntPtr bus, bool mute)
{
}

RESULT Bus::FMOD_Studio_Bus_StopAllEvents(IntPtr bus, STOP_MODE mode)
{
}

RESULT Bus::FMOD_Studio_Bus_LockChannelGroup(IntPtr bus)
{
}

RESULT Bus::FMOD_Studio_Bus_UnlockChannelGroup(IntPtr bus)
{
}

RESULT Bus::FMOD_Studio_Bus_GetChannelGroup(IntPtr bus, IntPtr& group)
{
}

Bus::Bus(IntPtr raw) : HandleBase(raw)
{
}

bool Bus::isValidInternal()
{
    return Bus::FMOD_Studio_Bus_IsValid(this->rawPtr);
}

} // namespace Studio
} // namespace FMOD
