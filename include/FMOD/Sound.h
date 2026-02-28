#pragma once

#include <system/enum_helpers.h>

#include "FMOD/HandleBase.h"

namespace FMOD
{
enum class MODE : uint32_t;
enum class OPENSTATE;
enum class RESULT;
enum class SOUND_FORMAT;
enum class SOUND_TYPE;
class SoundGroup;
class System;
class TAG;
enum class TIMEUNIT : uint32_t;
class VECTOR;
} // namespace FMOD
namespace System
{
class String;
namespace Text
{
class StringBuilder;
} // namespace Text
} // namespace System

namespace FMOD {

// Token: 0x02000042 RID: 66
class Sound : public HandleBase
{
    typedef Sound ThisType;
    typedef HandleBase BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RESULT release();
    RESULT getSystemObject(System::SharedPtr<System>& system);
    RESULT lock(uint32_t offset, uint32_t length, IntPtr& ptr1, IntPtr& ptr2, uint32_t& len1, uint32_t& len2);
    RESULT unlock(IntPtr ptr1, IntPtr ptr2, uint32_t len1, uint32_t len2);
    RESULT setDefaults(float frequency, int32_t priority);
    RESULT getDefaults(float& frequency, int32_t& priority);
    RESULT set3DMinMaxDistance(float min, float max);
    RESULT get3DMinMaxDistance(float& min, float& max);
    RESULT set3DConeSettings(float insideconeangle, float outsideconeangle, float outsidevolume);
    RESULT get3DConeSettings(float& insideconeangle, float& outsideconeangle, float& outsidevolume);
    RESULT set3DCustomRolloff(VECTOR& points, int32_t numpoints);
    RESULT get3DCustomRolloff(IntPtr& points, int32_t& numpoints);
    RESULT getSubSound(int32_t index, System::SharedPtr<Sound>& subsound);
    RESULT getSubSoundParent(System::SharedPtr<Sound>& parentsound);
    RESULT getName(System::SharedPtr<System::Text::StringBuilder> name, int32_t namelen);
    RESULT getLength(uint32_t& length, TIMEUNIT lengthtype);
    RESULT getFormat(SOUND_TYPE& type, SOUND_FORMAT& format, int32_t& channels, int32_t& bits);
    RESULT getNumSubSounds(int32_t& numsubsounds);
    RESULT getNumTags(int32_t& numtags, int32_t& numtagsupdated);
    RESULT getTag(System::String name, int32_t index, TAG& tag);
    RESULT getOpenState(OPENSTATE& openstate, uint32_t& percentbuffered, bool& starving, bool& diskbusy);
    RESULT readData(IntPtr buffer, uint32_t length, uint32_t& read);
    RESULT seekData(uint32_t pcm);
    RESULT setSoundGroup(System::SharedPtr<SoundGroup> soundgroup);
    RESULT getSoundGroup(System::SharedPtr<SoundGroup>& soundgroup);
    RESULT getNumSyncPoints(int32_t& numsyncpoints);
    RESULT getSyncPoint(int32_t index, IntPtr& point);
    RESULT getSyncPointInfo(IntPtr point, System::SharedPtr<System::Text::StringBuilder> name, int32_t namelen, uint32_t& offset, TIMEUNIT offsettype);
    RESULT addSyncPoint(uint32_t offset, TIMEUNIT offsettype, System::String name, IntPtr& point);
    RESULT deleteSyncPoint(IntPtr point);
    RESULT setMode(MODE mode);
    RESULT getMode(MODE& mode);
    RESULT setLoopCount(int32_t loopcount);
    RESULT getLoopCount(int32_t& loopcount);
    RESULT setLoopPoints(uint32_t loopstart, TIMEUNIT loopstarttype, uint32_t loopend, TIMEUNIT loopendtype);
    RESULT getLoopPoints(uint32_t& loopstart, TIMEUNIT loopstarttype, uint32_t& loopend, TIMEUNIT loopendtype);
    RESULT getMusicNumChannels(int32_t& numchannels);
    RESULT setMusicChannelVolume(int32_t channel, float volume);
    RESULT getMusicChannelVolume(int32_t channel, float& volume);
    RESULT setMusicSpeed(float speed);
    RESULT getMusicSpeed(float& speed);
    RESULT setUserData(IntPtr userdata);
    RESULT getUserData(IntPtr& userdata);
    
    Sound(IntPtr raw);
    
private:

    static RESULT FMOD_Sound_Release(IntPtr sound);
    static RESULT FMOD_Sound_GetSystemObject(IntPtr sound, IntPtr& system);
    static RESULT FMOD_Sound_Lock(IntPtr sound, uint32_t offset, uint32_t length, IntPtr& ptr1, IntPtr& ptr2, uint32_t& len1, uint32_t& len2);
    static RESULT FMOD_Sound_Unlock(IntPtr sound, IntPtr ptr1, IntPtr ptr2, uint32_t len1, uint32_t len2);
    static RESULT FMOD_Sound_SetDefaults(IntPtr sound, float frequency, int32_t priority);
    static RESULT FMOD_Sound_GetDefaults(IntPtr sound, float& frequency, int32_t& priority);
    static RESULT FMOD_Sound_Set3DMinMaxDistance(IntPtr sound, float min, float max);
    static RESULT FMOD_Sound_Get3DMinMaxDistance(IntPtr sound, float& min, float& max);
    static RESULT FMOD_Sound_Set3DConeSettings(IntPtr sound, float insideconeangle, float outsideconeangle, float outsidevolume);
    static RESULT FMOD_Sound_Get3DConeSettings(IntPtr sound, float& insideconeangle, float& outsideconeangle, float& outsidevolume);
    static RESULT FMOD_Sound_Set3DCustomRolloff(IntPtr sound, VECTOR& points, int32_t numpoints);
    static RESULT FMOD_Sound_Get3DCustomRolloff(IntPtr sound, IntPtr& points, int32_t& numpoints);
    static RESULT FMOD_Sound_GetSubSound(IntPtr sound, int32_t index, IntPtr& subsound);
    static RESULT FMOD_Sound_GetSubSoundParent(IntPtr sound, IntPtr& parentsound);
    static RESULT FMOD_Sound_GetName(IntPtr sound, IntPtr name, int32_t namelen);
    static RESULT FMOD_Sound_GetLength(IntPtr sound, uint32_t& length, TIMEUNIT lengthtype);
    static RESULT FMOD_Sound_GetFormat(IntPtr sound, SOUND_TYPE& type, SOUND_FORMAT& format, int32_t& channels, int32_t& bits);
    static RESULT FMOD_Sound_GetNumSubSounds(IntPtr sound, int32_t& numsubsounds);
    static RESULT FMOD_Sound_GetNumTags(IntPtr sound, int32_t& numtags, int32_t& numtagsupdated);
    static RESULT FMOD_Sound_GetTag(IntPtr sound, System::String name, int32_t index, TAG& tag);
    static RESULT FMOD_Sound_GetOpenState(IntPtr sound, OPENSTATE& openstate, uint32_t& percentbuffered, bool& starving, bool& diskbusy);
    static RESULT FMOD_Sound_ReadData(IntPtr sound, IntPtr buffer, uint32_t length, uint32_t& read);
    static RESULT FMOD_Sound_SeekData(IntPtr sound, uint32_t pcm);
    static RESULT FMOD_Sound_SetSoundGroup(IntPtr sound, IntPtr soundgroup);
    static RESULT FMOD_Sound_GetSoundGroup(IntPtr sound, IntPtr& soundgroup);
    static RESULT FMOD_Sound_GetNumSyncPoints(IntPtr sound, int32_t& numsyncpoints);
    static RESULT FMOD_Sound_GetSyncPoint(IntPtr sound, int32_t index, IntPtr& point);
    static RESULT FMOD_Sound_GetSyncPointInfo(IntPtr sound, IntPtr point, IntPtr name, int32_t namelen, uint32_t& offset, TIMEUNIT offsettype);
    static RESULT FMOD_Sound_AddSyncPoint(IntPtr sound, uint32_t offset, TIMEUNIT offsettype, System::String name, IntPtr& point);
    static RESULT FMOD_Sound_DeleteSyncPoint(IntPtr sound, IntPtr point);
    static RESULT FMOD_Sound_SetMode(IntPtr sound, MODE mode);
    static RESULT FMOD_Sound_GetMode(IntPtr sound, MODE& mode);
    static RESULT FMOD_Sound_SetLoopCount(IntPtr sound, int32_t loopcount);
    static RESULT FMOD_Sound_GetLoopCount(IntPtr sound, int32_t& loopcount);
    static RESULT FMOD_Sound_SetLoopPoints(IntPtr sound, uint32_t loopstart, TIMEUNIT loopstarttype, uint32_t loopend, TIMEUNIT loopendtype);
    static RESULT FMOD_Sound_GetLoopPoints(IntPtr sound, uint32_t& loopstart, TIMEUNIT loopstarttype, uint32_t& loopend, TIMEUNIT loopendtype);
    static RESULT FMOD_Sound_GetMusicNumChannels(IntPtr sound, int32_t& numchannels);
    static RESULT FMOD_Sound_SetMusicChannelVolume(IntPtr sound, int32_t channel, float volume);
    static RESULT FMOD_Sound_GetMusicChannelVolume(IntPtr sound, int32_t channel, float& volume);
    static RESULT FMOD_Sound_SetMusicSpeed(IntPtr sound, float speed);
    static RESULT FMOD_Sound_GetMusicSpeed(IntPtr sound, float& speed);
    static RESULT FMOD_Sound_SetUserData(IntPtr sound, IntPtr userdata);
    static RESULT FMOD_Sound_GetUserData(IntPtr sound, IntPtr& userdata);
    
};

} // namespace FMOD


