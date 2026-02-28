#include "FMOD/ChannelGroup.h"

#include <system/text/string_builder.h>
#include <system/runtime/interop_services/marshal.h>
#include <system/object.h>

#include "FMOD/StringMarshalHelper.h"
#include "FMOD/RESULT.h"
#include "FMOD/HandleBase.h"
#include "FMOD/DSPConnection.h"
#include "FMOD/Channel.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(2225034488u, ::FMOD::ChannelGroup, ThisTypeBaseTypesInfo);

RESULT ChannelGroup::release()
{
    RESULT result = ChannelGroup::FMOD_ChannelGroup_Release(FMOD::HandleBase::getRaw());
    if (result == FMOD::RESULT::OK)
    {
        this->rawPtr = IntPtrZero;
    }
    return result;
}

RESULT ChannelGroup::addGroup(System::SharedPtr<ChannelGroup> group, bool propagatedspclock, System::SharedPtr<DSPConnection>& connection)
{
    connection.reset();
    IntPtr raw;
    RESULT result = ChannelGroup::FMOD_ChannelGroup_AddGroup(FMOD::HandleBase::getRaw(), group->getRaw(), propagatedspclock, raw);
    connection = System::MakeObject<DSPConnection>(raw);
    return result;
}

RESULT ChannelGroup::getNumGroups(int32_t& numgroups)
{
    return ChannelGroup::FMOD_ChannelGroup_GetNumGroups(FMOD::HandleBase::getRaw(), numgroups);
}

RESULT ChannelGroup::getGroup(int32_t index, System::SharedPtr<ChannelGroup>& group)
{
    group.reset();
    IntPtr raw;
    RESULT result = ChannelGroup::FMOD_ChannelGroup_GetGroup(FMOD::HandleBase::getRaw(), index, raw);
    group = System::MakeObject<ChannelGroup>(raw);
    return result;
}

RESULT ChannelGroup::getParentGroup(System::SharedPtr<ChannelGroup>& group)
{
    group.reset();
    IntPtr raw;
    RESULT result = ChannelGroup::FMOD_ChannelGroup_GetParentGroup(FMOD::HandleBase::getRaw(), raw);
    group = System::MakeObject<ChannelGroup>(raw);
    return result;
}

RESULT ChannelGroup::getName(System::SharedPtr<System::Text::StringBuilder> name, int32_t namelen)
{
    IntPtr intPtr = System::Runtime::InteropServices::Marshal::AllocHGlobal(name->get_Capacity());
    RESULT result = ChannelGroup::FMOD_ChannelGroup_GetName(FMOD::HandleBase::getRaw(), intPtr, namelen);
    StringMarshalHelper::NativeToBuilder(name, intPtr);
    System::Runtime::InteropServices::Marshal::FreeHGlobal(intPtr);
    return result;
}

RESULT ChannelGroup::getNumChannels(int32_t& numchannels)
{
    return ChannelGroup::FMOD_ChannelGroup_GetNumChannels(FMOD::HandleBase::getRaw(), numchannels);
}

RESULT ChannelGroup::getChannel(int32_t index, System::SharedPtr<Channel>& channel)
{
    channel.reset();
    IntPtr raw;
    RESULT result = ChannelGroup::FMOD_ChannelGroup_GetChannel(FMOD::HandleBase::getRaw(), index, raw);
    channel = System::MakeObject<Channel>(raw);
    return result;
}

RESULT ChannelGroup::FMOD_ChannelGroup_Release(IntPtr channelgroup)
{
}

RESULT ChannelGroup::FMOD_ChannelGroup_AddGroup(IntPtr channelgroup, IntPtr group, bool propagatedspclock, IntPtr& connection)
{
}

RESULT ChannelGroup::FMOD_ChannelGroup_GetNumGroups(IntPtr channelgroup, int32_t& numgroups)
{
}

RESULT ChannelGroup::FMOD_ChannelGroup_GetGroup(IntPtr channelgroup, int32_t index, IntPtr& group)
{
}

RESULT ChannelGroup::FMOD_ChannelGroup_GetParentGroup(IntPtr channelgroup, IntPtr& group)
{
}

RESULT ChannelGroup::FMOD_ChannelGroup_GetName(IntPtr channelgroup, IntPtr name, int32_t namelen)
{
}

RESULT ChannelGroup::FMOD_ChannelGroup_GetNumChannels(IntPtr channelgroup, int32_t& numchannels)
{
}

RESULT ChannelGroup::FMOD_ChannelGroup_GetChannel(IntPtr channelgroup, int32_t index, IntPtr& channel)
{
}

ChannelGroup::ChannelGroup(IntPtr raw) : ChannelControl(raw)
{
}

} // namespace FMOD
