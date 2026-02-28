#pragma once

#include "FMOD/HandleBase.h"

namespace FMOD
{
enum class RESULT;
class Sound;
enum class SOUNDGROUP_BEHAVIOR;
class System;
} // namespace FMOD
namespace System
{
namespace Text
{
class StringBuilder;
} // namespace Text
} // namespace System

namespace FMOD {

// Token: 0x02000046 RID: 70
class SoundGroup : public HandleBase
{
    typedef SoundGroup ThisType;
    typedef HandleBase BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RESULT release();
    RESULT getSystemObject(System::SharedPtr<System>& system);
    RESULT setMaxAudible(int32_t maxaudible);
    RESULT getMaxAudible(int32_t& maxaudible);
    RESULT setMaxAudibleBehavior(SOUNDGROUP_BEHAVIOR behavior);
    RESULT getMaxAudibleBehavior(SOUNDGROUP_BEHAVIOR& behavior);
    RESULT setMuteFadeSpeed(float speed);
    RESULT getMuteFadeSpeed(float& speed);
    RESULT setVolume(float volume);
    RESULT getVolume(float& volume);
    RESULT stop();
    RESULT getName(System::SharedPtr<System::Text::StringBuilder> name, int32_t namelen);
    RESULT getNumSounds(int32_t& numsounds);
    RESULT getSound(int32_t index, System::SharedPtr<Sound>& sound);
    RESULT getNumPlaying(int32_t& numplaying);
    RESULT setUserData(IntPtr userdata);
    RESULT getUserData(IntPtr& userdata);
    
    SoundGroup(IntPtr raw);
    
private:

    static RESULT FMOD_SoundGroup_Release(IntPtr soundgroup);
    static RESULT FMOD_SoundGroup_GetSystemObject(IntPtr soundgroup, IntPtr& system);
    static RESULT FMOD_SoundGroup_SetMaxAudible(IntPtr soundgroup, int32_t maxaudible);
    static RESULT FMOD_SoundGroup_GetMaxAudible(IntPtr soundgroup, int32_t& maxaudible);
    static RESULT FMOD_SoundGroup_SetMaxAudibleBehavior(IntPtr soundgroup, SOUNDGROUP_BEHAVIOR behavior);
    static RESULT FMOD_SoundGroup_GetMaxAudibleBehavior(IntPtr soundgroup, SOUNDGROUP_BEHAVIOR& behavior);
    static RESULT FMOD_SoundGroup_SetMuteFadeSpeed(IntPtr soundgroup, float speed);
    static RESULT FMOD_SoundGroup_GetMuteFadeSpeed(IntPtr soundgroup, float& speed);
    static RESULT FMOD_SoundGroup_SetVolume(IntPtr soundgroup, float volume);
    static RESULT FMOD_SoundGroup_GetVolume(IntPtr soundgroup, float& volume);
    static RESULT FMOD_SoundGroup_Stop(IntPtr soundgroup);
    static RESULT FMOD_SoundGroup_GetName(IntPtr soundgroup, IntPtr name, int32_t namelen);
    static RESULT FMOD_SoundGroup_GetNumSounds(IntPtr soundgroup, int32_t& numsounds);
    static RESULT FMOD_SoundGroup_GetSound(IntPtr soundgroup, int32_t index, IntPtr& sound);
    static RESULT FMOD_SoundGroup_GetNumPlaying(IntPtr soundgroup, int32_t& numplaying);
    static RESULT FMOD_SoundGroup_SetUserData(IntPtr soundgroup, IntPtr userdata);
    static RESULT FMOD_SoundGroup_GetUserData(IntPtr soundgroup, IntPtr& userdata);
    
};

} // namespace FMOD


