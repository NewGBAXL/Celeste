#include "FMOD/Sound.h"

#include <system/text/string_builder.h>
#include <system/string.h>
#include <system/runtime/interop_services/marshal.h>

#include "FMOD/VECTOR.h"
#include "FMOD/TIMEUNIT.h"
#include "FMOD/TAG.h"
#include "FMOD/System_.h"
#include "FMOD/StringMarshalHelper.h"
#include "FMOD/SoundGroup.h"
#include "FMOD/SOUND_TYPE.h"
#include "FMOD/SOUND_FORMAT.h"
#include "FMOD/RESULT.h"
#include "FMOD/OPENSTATE.h"
#include "FMOD/MODE.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(3530558035u, ::FMOD::Sound, ThisTypeBaseTypesInfo);

RESULT Sound::release()
{
    RESULT result = Sound::FMOD_Sound_Release(this->rawPtr);
    if (result == FMOD::RESULT::OK)
    {
        this->rawPtr = IntPtrZero;
    }
    return result;
}

RESULT Sound::getSystemObject(System::SharedPtr<System>& system)
{
    system.reset();
    IntPtr raw;
    RESULT result = Sound::FMOD_Sound_GetSystemObject(this->rawPtr, raw);
    system = System::MakeObject<System>(raw);
    return result;
}

RESULT Sound::lock(uint32_t offset, uint32_t length, IntPtr& ptr1, IntPtr& ptr2, uint32_t& len1, uint32_t& len2)
{
    return Sound::FMOD_Sound_Lock(this->rawPtr, offset, length, ptr1, ptr2, len1, len2);
}

RESULT Sound::unlock(IntPtr ptr1, IntPtr ptr2, uint32_t len1, uint32_t len2)
{
    return Sound::FMOD_Sound_Unlock(this->rawPtr, ptr1, ptr2, len1, len2);
}

RESULT Sound::setDefaults(float frequency, int32_t priority)
{
    return Sound::FMOD_Sound_SetDefaults(this->rawPtr, frequency, priority);
}

RESULT Sound::getDefaults(float& frequency, int32_t& priority)
{
    return Sound::FMOD_Sound_GetDefaults(this->rawPtr, frequency, priority);
}

RESULT Sound::set3DMinMaxDistance(float min, float max)
{
    return Sound::FMOD_Sound_Set3DMinMaxDistance(this->rawPtr, min, max);
}

RESULT Sound::get3DMinMaxDistance(float& min, float& max)
{
    return Sound::FMOD_Sound_Get3DMinMaxDistance(this->rawPtr, min, max);
}

RESULT Sound::set3DConeSettings(float insideconeangle, float outsideconeangle, float outsidevolume)
{
    return Sound::FMOD_Sound_Set3DConeSettings(this->rawPtr, insideconeangle, outsideconeangle, outsidevolume);
}

RESULT Sound::get3DConeSettings(float& insideconeangle, float& outsideconeangle, float& outsidevolume)
{
    return Sound::FMOD_Sound_Get3DConeSettings(this->rawPtr, insideconeangle, outsideconeangle, outsidevolume);
}

RESULT Sound::set3DCustomRolloff(VECTOR& points, int32_t numpoints)
{
    return Sound::FMOD_Sound_Set3DCustomRolloff(this->rawPtr, System::Ref(points), numpoints);
}

RESULT Sound::get3DCustomRolloff(IntPtr& points, int32_t& numpoints)
{
    return Sound::FMOD_Sound_Get3DCustomRolloff(this->rawPtr, points, numpoints);
}

RESULT Sound::getSubSound(int32_t index, System::SharedPtr<Sound>& subsound)
{
    subsound.reset();
    IntPtr raw;
    RESULT result = Sound::FMOD_Sound_GetSubSound(this->rawPtr, index, raw);
    subsound = System::MakeObject<Sound>(raw);
    return result;
}

RESULT Sound::getSubSoundParent(System::SharedPtr<Sound>& parentsound)
{
    parentsound.reset();
    IntPtr raw;
    RESULT result = Sound::FMOD_Sound_GetSubSoundParent(this->rawPtr, raw);
    parentsound = System::MakeObject<Sound>(raw);
    return result;
}

RESULT Sound::getName(System::SharedPtr<System::Text::StringBuilder> name, int32_t namelen)
{
    IntPtr intPtr = System::Runtime::InteropServices::Marshal::AllocHGlobal(name->get_Capacity());
    RESULT result = Sound::FMOD_Sound_GetName(this->rawPtr, intPtr, namelen);
    StringMarshalHelper::NativeToBuilder(name, intPtr);
    System::Runtime::InteropServices::Marshal::FreeHGlobal(intPtr);
    return result;
}

RESULT Sound::getLength(uint32_t& length, TIMEUNIT lengthtype)
{
    return Sound::FMOD_Sound_GetLength(this->rawPtr, length, lengthtype);
}

RESULT Sound::getFormat(SOUND_TYPE& type, SOUND_FORMAT& format, int32_t& channels, int32_t& bits)
{
    return Sound::FMOD_Sound_GetFormat(this->rawPtr, type, format, channels, bits);
}

RESULT Sound::getNumSubSounds(int32_t& numsubsounds)
{
    return Sound::FMOD_Sound_GetNumSubSounds(this->rawPtr, numsubsounds);
}

RESULT Sound::getNumTags(int32_t& numtags, int32_t& numtagsupdated)
{
    return Sound::FMOD_Sound_GetNumTags(this->rawPtr, numtags, numtagsupdated);
}

RESULT Sound::getTag(System::String name, int32_t index, TAG& tag)
{
    return Sound::FMOD_Sound_GetTag(this->rawPtr, name, index, tag);
}

RESULT Sound::getOpenState(OPENSTATE& openstate, uint32_t& percentbuffered, bool& starving, bool& diskbusy)
{
    return Sound::FMOD_Sound_GetOpenState(this->rawPtr, openstate, percentbuffered, starving, diskbusy);
}

RESULT Sound::readData(IntPtr buffer, uint32_t length, uint32_t& read)
{
    return Sound::FMOD_Sound_ReadData(this->rawPtr, buffer, length, read);
}

RESULT Sound::seekData(uint32_t pcm)
{
    return Sound::FMOD_Sound_SeekData(this->rawPtr, pcm);
}

RESULT Sound::setSoundGroup(System::SharedPtr<SoundGroup> soundgroup)
{
    return Sound::FMOD_Sound_SetSoundGroup(this->rawPtr, soundgroup->getRaw());
}

RESULT Sound::getSoundGroup(System::SharedPtr<SoundGroup>& soundgroup)
{
    soundgroup.reset();
    IntPtr raw;
    RESULT result = Sound::FMOD_Sound_GetSoundGroup(this->rawPtr, raw);
    soundgroup = System::MakeObject<SoundGroup>(raw);
    return result;
}

RESULT Sound::getNumSyncPoints(int32_t& numsyncpoints)
{
    return Sound::FMOD_Sound_GetNumSyncPoints(this->rawPtr, numsyncpoints);
}

RESULT Sound::getSyncPoint(int32_t index, IntPtr& point)
{
    return Sound::FMOD_Sound_GetSyncPoint(this->rawPtr, index, point);
}

RESULT Sound::getSyncPointInfo(IntPtr point, System::SharedPtr<System::Text::StringBuilder> name, int32_t namelen, uint32_t& offset, TIMEUNIT offsettype)
{
    IntPtr intPtr = System::Runtime::InteropServices::Marshal::AllocHGlobal(name->get_Capacity());
    RESULT result = Sound::FMOD_Sound_GetSyncPointInfo(this->rawPtr, point, intPtr, namelen, offset, offsettype);
    StringMarshalHelper::NativeToBuilder(name, intPtr);
    System::Runtime::InteropServices::Marshal::FreeHGlobal(intPtr);
    return result;
}

RESULT Sound::addSyncPoint(uint32_t offset, TIMEUNIT offsettype, System::String name, IntPtr& point)
{
    return Sound::FMOD_Sound_AddSyncPoint(this->rawPtr, offset, offsettype, name, point);
}

RESULT Sound::deleteSyncPoint(IntPtr point)
{
    return Sound::FMOD_Sound_DeleteSyncPoint(this->rawPtr, point);
}

RESULT Sound::setMode(MODE mode)
{
    return Sound::FMOD_Sound_SetMode(this->rawPtr, mode);
}

RESULT Sound::getMode(MODE& mode)
{
    return Sound::FMOD_Sound_GetMode(this->rawPtr, mode);
}

RESULT Sound::setLoopCount(int32_t loopcount)
{
    return Sound::FMOD_Sound_SetLoopCount(this->rawPtr, loopcount);
}

RESULT Sound::getLoopCount(int32_t& loopcount)
{
    return Sound::FMOD_Sound_GetLoopCount(this->rawPtr, loopcount);
}

RESULT Sound::setLoopPoints(uint32_t loopstart, TIMEUNIT loopstarttype, uint32_t loopend, TIMEUNIT loopendtype)
{
    return Sound::FMOD_Sound_SetLoopPoints(this->rawPtr, loopstart, loopstarttype, loopend, loopendtype);
}

RESULT Sound::getLoopPoints(uint32_t& loopstart, TIMEUNIT loopstarttype, uint32_t& loopend, TIMEUNIT loopendtype)
{
    return Sound::FMOD_Sound_GetLoopPoints(this->rawPtr, loopstart, loopstarttype, loopend, loopendtype);
}

RESULT Sound::getMusicNumChannels(int32_t& numchannels)
{
    return Sound::FMOD_Sound_GetMusicNumChannels(this->rawPtr, numchannels);
}

RESULT Sound::setMusicChannelVolume(int32_t channel, float volume)
{
    return Sound::FMOD_Sound_SetMusicChannelVolume(this->rawPtr, channel, volume);
}

RESULT Sound::getMusicChannelVolume(int32_t channel, float& volume)
{
    return Sound::FMOD_Sound_GetMusicChannelVolume(this->rawPtr, channel, volume);
}

RESULT Sound::setMusicSpeed(float speed)
{
    return Sound::FMOD_Sound_SetMusicSpeed(this->rawPtr, speed);
}

RESULT Sound::getMusicSpeed(float& speed)
{
    return Sound::FMOD_Sound_GetMusicSpeed(this->rawPtr, speed);
}

RESULT Sound::setUserData(IntPtr userdata)
{
    return Sound::FMOD_Sound_SetUserData(this->rawPtr, userdata);
}

RESULT Sound::getUserData(IntPtr& userdata)
{
    return Sound::FMOD_Sound_GetUserData(this->rawPtr, userdata);
}

RESULT Sound::FMOD_Sound_Release(IntPtr sound)
{
}

RESULT Sound::FMOD_Sound_GetSystemObject(IntPtr sound, IntPtr& system)
{
}

RESULT Sound::FMOD_Sound_Lock(IntPtr sound, uint32_t offset, uint32_t length, IntPtr& ptr1, IntPtr& ptr2, uint32_t& len1, uint32_t& len2)
{
}

RESULT Sound::FMOD_Sound_Unlock(IntPtr sound, IntPtr ptr1, IntPtr ptr2, uint32_t len1, uint32_t len2)
{
}

RESULT Sound::FMOD_Sound_SetDefaults(IntPtr sound, float frequency, int32_t priority)
{
}

RESULT Sound::FMOD_Sound_GetDefaults(IntPtr sound, float& frequency, int32_t& priority)
{
}

RESULT Sound::FMOD_Sound_Set3DMinMaxDistance(IntPtr sound, float min, float max)
{
}

RESULT Sound::FMOD_Sound_Get3DMinMaxDistance(IntPtr sound, float& min, float& max)
{
}

RESULT Sound::FMOD_Sound_Set3DConeSettings(IntPtr sound, float insideconeangle, float outsideconeangle, float outsidevolume)
{
}

RESULT Sound::FMOD_Sound_Get3DConeSettings(IntPtr sound, float& insideconeangle, float& outsideconeangle, float& outsidevolume)
{
}

RESULT Sound::FMOD_Sound_Set3DCustomRolloff(IntPtr sound, VECTOR& points, int32_t numpoints)
{
}

RESULT Sound::FMOD_Sound_Get3DCustomRolloff(IntPtr sound, IntPtr& points, int32_t& numpoints)
{
}

RESULT Sound::FMOD_Sound_GetSubSound(IntPtr sound, int32_t index, IntPtr& subsound)
{
}

RESULT Sound::FMOD_Sound_GetSubSoundParent(IntPtr sound, IntPtr& parentsound)
{
}

RESULT Sound::FMOD_Sound_GetName(IntPtr sound, IntPtr name, int32_t namelen)
{
}

RESULT Sound::FMOD_Sound_GetLength(IntPtr sound, uint32_t& length, TIMEUNIT lengthtype)
{
}

RESULT Sound::FMOD_Sound_GetFormat(IntPtr sound, SOUND_TYPE& type, SOUND_FORMAT& format, int32_t& channels, int32_t& bits)
{
}

RESULT Sound::FMOD_Sound_GetNumSubSounds(IntPtr sound, int32_t& numsubsounds)
{
}

RESULT Sound::FMOD_Sound_GetNumTags(IntPtr sound, int32_t& numtags, int32_t& numtagsupdated)
{
}

RESULT Sound::FMOD_Sound_GetTag(IntPtr sound, System::String name, int32_t index, TAG& tag)
{
}

RESULT Sound::FMOD_Sound_GetOpenState(IntPtr sound, OPENSTATE& openstate, uint32_t& percentbuffered, bool& starving, bool& diskbusy)
{
}

RESULT Sound::FMOD_Sound_ReadData(IntPtr sound, IntPtr buffer, uint32_t length, uint32_t& read)
{
}

RESULT Sound::FMOD_Sound_SeekData(IntPtr sound, uint32_t pcm)
{
}

RESULT Sound::FMOD_Sound_SetSoundGroup(IntPtr sound, IntPtr soundgroup)
{
}

RESULT Sound::FMOD_Sound_GetSoundGroup(IntPtr sound, IntPtr& soundgroup)
{
}

RESULT Sound::FMOD_Sound_GetNumSyncPoints(IntPtr sound, int32_t& numsyncpoints)
{
}

RESULT Sound::FMOD_Sound_GetSyncPoint(IntPtr sound, int32_t index, IntPtr& point)
{
}

RESULT Sound::FMOD_Sound_GetSyncPointInfo(IntPtr sound, IntPtr point, IntPtr name, int32_t namelen, uint32_t& offset, TIMEUNIT offsettype)
{
}

RESULT Sound::FMOD_Sound_AddSyncPoint(IntPtr sound, uint32_t offset, TIMEUNIT offsettype, System::String name, IntPtr& point)
{
}

RESULT Sound::FMOD_Sound_DeleteSyncPoint(IntPtr sound, IntPtr point)
{
}

RESULT Sound::FMOD_Sound_SetMode(IntPtr sound, MODE mode)
{
}

RESULT Sound::FMOD_Sound_GetMode(IntPtr sound, MODE& mode)
{
}

RESULT Sound::FMOD_Sound_SetLoopCount(IntPtr sound, int32_t loopcount)
{
}

RESULT Sound::FMOD_Sound_GetLoopCount(IntPtr sound, int32_t& loopcount)
{
}

RESULT Sound::FMOD_Sound_SetLoopPoints(IntPtr sound, uint32_t loopstart, TIMEUNIT loopstarttype, uint32_t loopend, TIMEUNIT loopendtype)
{
}

RESULT Sound::FMOD_Sound_GetLoopPoints(IntPtr sound, uint32_t& loopstart, TIMEUNIT loopstarttype, uint32_t& loopend, TIMEUNIT loopendtype)
{
}

RESULT Sound::FMOD_Sound_GetMusicNumChannels(IntPtr sound, int32_t& numchannels)
{
}

RESULT Sound::FMOD_Sound_SetMusicChannelVolume(IntPtr sound, int32_t channel, float volume)
{
}

RESULT Sound::FMOD_Sound_GetMusicChannelVolume(IntPtr sound, int32_t channel, float& volume)
{
}

RESULT Sound::FMOD_Sound_SetMusicSpeed(IntPtr sound, float speed)
{
}

RESULT Sound::FMOD_Sound_GetMusicSpeed(IntPtr sound, float& speed)
{
}

RESULT Sound::FMOD_Sound_SetUserData(IntPtr sound, IntPtr userdata)
{
}

RESULT Sound::FMOD_Sound_GetUserData(IntPtr sound, IntPtr& userdata)
{
}

Sound::Sound(IntPtr raw) : HandleBase(raw)
{
}

} // namespace FMOD
