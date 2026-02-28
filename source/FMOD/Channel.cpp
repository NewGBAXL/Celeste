#include "FMOD/Channel.h"

#include <system/object.h>

#include "FMOD/TIMEUNIT.h"
#include "FMOD/Sound.h"
#include "FMOD/RESULT.h"
#include "FMOD/HandleBase.h"
#include "FMOD/ChannelGroup.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(1759430727u, ::FMOD::Channel, ThisTypeBaseTypesInfo);

RESULT Channel::setFrequency(float frequency)
{
    return Channel::FMOD_Channel_SetFrequency(FMOD::HandleBase::getRaw(), frequency);
}

RESULT Channel::getFrequency(float& frequency)
{
    return Channel::FMOD_Channel_GetFrequency(FMOD::HandleBase::getRaw(), frequency);
}

RESULT Channel::setPriority(int32_t priority)
{
    return Channel::FMOD_Channel_SetPriority(FMOD::HandleBase::getRaw(), priority);
}

RESULT Channel::getPriority(int32_t& priority)
{
    return Channel::FMOD_Channel_GetPriority(FMOD::HandleBase::getRaw(), priority);
}

RESULT Channel::setPosition(uint32_t position, TIMEUNIT postype)
{
    return Channel::FMOD_Channel_SetPosition(FMOD::HandleBase::getRaw(), position, postype);
}

RESULT Channel::getPosition(uint32_t& position, TIMEUNIT postype)
{
    return Channel::FMOD_Channel_GetPosition(FMOD::HandleBase::getRaw(), position, postype);
}

RESULT Channel::setChannelGroup(System::SharedPtr<ChannelGroup> channelgroup)
{
    return Channel::FMOD_Channel_SetChannelGroup(FMOD::HandleBase::getRaw(), channelgroup->getRaw());
}

RESULT Channel::getChannelGroup(System::SharedPtr<ChannelGroup>& channelgroup)
{
    channelgroup.reset();
    IntPtr raw;
    RESULT result = Channel::FMOD_Channel_GetChannelGroup(FMOD::HandleBase::getRaw(), raw);
    channelgroup = System::MakeObject<ChannelGroup>(raw);
    return result;
}

RESULT Channel::setLoopCount(int32_t loopcount)
{
    return Channel::FMOD_Channel_SetLoopCount(FMOD::HandleBase::getRaw(), loopcount);
}

RESULT Channel::getLoopCount(int32_t& loopcount)
{
    return Channel::FMOD_Channel_GetLoopCount(FMOD::HandleBase::getRaw(), loopcount);
}

RESULT Channel::setLoopPoints(uint32_t loopstart, TIMEUNIT loopstarttype, uint32_t loopend, TIMEUNIT loopendtype)
{
    return Channel::FMOD_Channel_SetLoopPoints(FMOD::HandleBase::getRaw(), loopstart, loopstarttype, loopend, loopendtype);
}

RESULT Channel::getLoopPoints(uint32_t& loopstart, TIMEUNIT loopstarttype, uint32_t& loopend, TIMEUNIT loopendtype)
{
    return Channel::FMOD_Channel_GetLoopPoints(FMOD::HandleBase::getRaw(), loopstart, loopstarttype, loopend, loopendtype);
}

RESULT Channel::isVirtual(bool& isvirtual)
{
    return Channel::FMOD_Channel_IsVirtual(FMOD::HandleBase::getRaw(), isvirtual);
}

RESULT Channel::getCurrentSound(System::SharedPtr<Sound>& sound)
{
    sound.reset();
    IntPtr raw;
    RESULT result = Channel::FMOD_Channel_GetCurrentSound(FMOD::HandleBase::getRaw(), raw);
    sound = System::MakeObject<Sound>(raw);
    return result;
}

RESULT Channel::getIndex(int32_t& index)
{
    return Channel::FMOD_Channel_GetIndex(FMOD::HandleBase::getRaw(), index);
}

RESULT Channel::FMOD_Channel_SetFrequency(IntPtr channel, float frequency)
{
}

RESULT Channel::FMOD_Channel_GetFrequency(IntPtr channel, float& frequency)
{
}

RESULT Channel::FMOD_Channel_SetPriority(IntPtr channel, int32_t priority)
{
}

RESULT Channel::FMOD_Channel_GetPriority(IntPtr channel, int32_t& priority)
{
}

RESULT Channel::FMOD_Channel_SetChannelGroup(IntPtr channel, IntPtr channelgroup)
{
}

RESULT Channel::FMOD_Channel_GetChannelGroup(IntPtr channel, IntPtr& channelgroup)
{
}

RESULT Channel::FMOD_Channel_IsVirtual(IntPtr channel, bool& isvirtual)
{
}

RESULT Channel::FMOD_Channel_GetCurrentSound(IntPtr channel, IntPtr& sound)
{
}

RESULT Channel::FMOD_Channel_GetIndex(IntPtr channel, int32_t& index)
{
}

RESULT Channel::FMOD_Channel_SetPosition(IntPtr channel, uint32_t position, TIMEUNIT postype)
{
}

RESULT Channel::FMOD_Channel_GetPosition(IntPtr channel, uint32_t& position, TIMEUNIT postype)
{
}

RESULT Channel::FMOD_Channel_SetMode(IntPtr channel, MODE mode)
{
}

RESULT Channel::FMOD_Channel_GetMode(IntPtr channel, MODE& mode)
{
}

RESULT Channel::FMOD_Channel_SetLoopCount(IntPtr channel, int32_t loopcount)
{
}

RESULT Channel::FMOD_Channel_GetLoopCount(IntPtr channel, int32_t& loopcount)
{
}

RESULT Channel::FMOD_Channel_SetLoopPoints(IntPtr channel, uint32_t loopstart, TIMEUNIT loopstarttype, uint32_t loopend, TIMEUNIT loopendtype)
{
}

RESULT Channel::FMOD_Channel_GetLoopPoints(IntPtr channel, uint32_t& loopstart, TIMEUNIT loopstarttype, uint32_t& loopend, TIMEUNIT loopendtype)
{
}

RESULT Channel::FMOD_Channel_SetUserData(IntPtr channel, IntPtr userdata)
{
}

RESULT Channel::FMOD_Channel_GetUserData(IntPtr channel, IntPtr& userdata)
{
}

Channel::Channel(IntPtr raw) : ChannelControl(raw)
{
}

} // namespace FMOD
