#pragma once

#include "FMOD/ChannelControl.h"

namespace FMOD
{
class Channel;
class DSPConnection;
enum class RESULT;
} // namespace FMOD
namespace System
{
namespace Text
{
class StringBuilder;
} // namespace Text
} // namespace System

namespace FMOD {

// Token: 0x02000045 RID: 69
class ChannelGroup : public ChannelControl
{
    typedef ChannelGroup ThisType;
    typedef ChannelControl BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RESULT release();
    RESULT addGroup(System::SharedPtr<ChannelGroup> group, bool propagatedspclock, System::SharedPtr<DSPConnection>& connection);
    RESULT getNumGroups(int32_t& numgroups);
    RESULT getGroup(int32_t index, System::SharedPtr<ChannelGroup>& group);
    RESULT getParentGroup(System::SharedPtr<ChannelGroup>& group);
    RESULT getName(System::SharedPtr<System::Text::StringBuilder> name, int32_t namelen);
    RESULT getNumChannels(int32_t& numchannels);
    RESULT getChannel(int32_t index, System::SharedPtr<Channel>& channel);
    
    ChannelGroup(IntPtr raw);
    
private:

    static RESULT FMOD_ChannelGroup_Release(IntPtr channelgroup);
    static RESULT FMOD_ChannelGroup_AddGroup(IntPtr channelgroup, IntPtr group, bool propagatedspclock, IntPtr& connection);
    static RESULT FMOD_ChannelGroup_GetNumGroups(IntPtr channelgroup, int32_t& numgroups);
    static RESULT FMOD_ChannelGroup_GetGroup(IntPtr channelgroup, int32_t index, IntPtr& group);
    static RESULT FMOD_ChannelGroup_GetParentGroup(IntPtr channelgroup, IntPtr& group);
    static RESULT FMOD_ChannelGroup_GetName(IntPtr channelgroup, IntPtr name, int32_t namelen);
    static RESULT FMOD_ChannelGroup_GetNumChannels(IntPtr channelgroup, int32_t& numchannels);
    static RESULT FMOD_ChannelGroup_GetChannel(IntPtr channelgroup, int32_t index, IntPtr& channel);
    
};

} // namespace FMOD


