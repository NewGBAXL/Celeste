#include "FMOD/SoundGroup.h"

#include <system/text/string_builder.h>
#include <system/runtime/interop_services/marshal.h>

#include "FMOD/System_.h"
#include "FMOD/StringMarshalHelper.h"
#include "FMOD/SOUNDGROUP_BEHAVIOR.h"
#include "FMOD/Sound.h"
#include "FMOD/RESULT.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(3950322156u, ::FMOD::SoundGroup, ThisTypeBaseTypesInfo);

RESULT SoundGroup::release()
{
    RESULT result = SoundGroup::FMOD_SoundGroup_Release(FMOD::HandleBase::getRaw());
    if (result == FMOD::RESULT::OK)
    {
        this->rawPtr = IntPtrZero;
    }
    return result;
}

RESULT SoundGroup::getSystemObject(System::SharedPtr<System>& system)
{
    system.reset();
    IntPtr raw;
    RESULT result = SoundGroup::FMOD_SoundGroup_GetSystemObject(this->rawPtr, raw);
    system = System::MakeObject<System>(raw);
    return result;
}

RESULT SoundGroup::setMaxAudible(int32_t maxaudible)
{
    return SoundGroup::FMOD_SoundGroup_SetMaxAudible(this->rawPtr, maxaudible);
}

RESULT SoundGroup::getMaxAudible(int32_t& maxaudible)
{
    return SoundGroup::FMOD_SoundGroup_GetMaxAudible(this->rawPtr, maxaudible);
}

RESULT SoundGroup::setMaxAudibleBehavior(SOUNDGROUP_BEHAVIOR behavior)
{
    return SoundGroup::FMOD_SoundGroup_SetMaxAudibleBehavior(this->rawPtr, behavior);
}

RESULT SoundGroup::getMaxAudibleBehavior(SOUNDGROUP_BEHAVIOR& behavior)
{
    return SoundGroup::FMOD_SoundGroup_GetMaxAudibleBehavior(this->rawPtr, behavior);
}

RESULT SoundGroup::setMuteFadeSpeed(float speed)
{
    return SoundGroup::FMOD_SoundGroup_SetMuteFadeSpeed(this->rawPtr, speed);
}

RESULT SoundGroup::getMuteFadeSpeed(float& speed)
{
    return SoundGroup::FMOD_SoundGroup_GetMuteFadeSpeed(this->rawPtr, speed);
}

RESULT SoundGroup::setVolume(float volume)
{
    return SoundGroup::FMOD_SoundGroup_SetVolume(this->rawPtr, volume);
}

RESULT SoundGroup::getVolume(float& volume)
{
    return SoundGroup::FMOD_SoundGroup_GetVolume(this->rawPtr, volume);
}

RESULT SoundGroup::stop()
{
    return SoundGroup::FMOD_SoundGroup_Stop(this->rawPtr);
}

RESULT SoundGroup::getName(System::SharedPtr<System::Text::StringBuilder> name, int32_t namelen)
{
    IntPtr intPtr = System::Runtime::InteropServices::Marshal::AllocHGlobal(name->get_Capacity());
    RESULT result = SoundGroup::FMOD_SoundGroup_GetName(this->rawPtr, intPtr, namelen);
    StringMarshalHelper::NativeToBuilder(name, intPtr);
    System::Runtime::InteropServices::Marshal::FreeHGlobal(intPtr);
    return result;
}

RESULT SoundGroup::getNumSounds(int32_t& numsounds)
{
    return SoundGroup::FMOD_SoundGroup_GetNumSounds(this->rawPtr, numsounds);
}

RESULT SoundGroup::getSound(int32_t index, System::SharedPtr<Sound>& sound)
{
    sound.reset();
    IntPtr raw;
    RESULT result = SoundGroup::FMOD_SoundGroup_GetSound(this->rawPtr, index, raw);
    sound = System::MakeObject<Sound>(raw);
    return result;
}

RESULT SoundGroup::getNumPlaying(int32_t& numplaying)
{
    return SoundGroup::FMOD_SoundGroup_GetNumPlaying(this->rawPtr, numplaying);
}

RESULT SoundGroup::setUserData(IntPtr userdata)
{
    return SoundGroup::FMOD_SoundGroup_SetUserData(this->rawPtr, userdata);
}

RESULT SoundGroup::getUserData(IntPtr& userdata)
{
    return SoundGroup::FMOD_SoundGroup_GetUserData(this->rawPtr, userdata);
}

RESULT SoundGroup::FMOD_SoundGroup_Release(IntPtr soundgroup)
{
}

RESULT SoundGroup::FMOD_SoundGroup_GetSystemObject(IntPtr soundgroup, IntPtr& system)
{
}

RESULT SoundGroup::FMOD_SoundGroup_SetMaxAudible(IntPtr soundgroup, int32_t maxaudible)
{
}

RESULT SoundGroup::FMOD_SoundGroup_GetMaxAudible(IntPtr soundgroup, int32_t& maxaudible)
{
}

RESULT SoundGroup::FMOD_SoundGroup_SetMaxAudibleBehavior(IntPtr soundgroup, SOUNDGROUP_BEHAVIOR behavior)
{
}

RESULT SoundGroup::FMOD_SoundGroup_GetMaxAudibleBehavior(IntPtr soundgroup, SOUNDGROUP_BEHAVIOR& behavior)
{
}

RESULT SoundGroup::FMOD_SoundGroup_SetMuteFadeSpeed(IntPtr soundgroup, float speed)
{
}

RESULT SoundGroup::FMOD_SoundGroup_GetMuteFadeSpeed(IntPtr soundgroup, float& speed)
{
}

RESULT SoundGroup::FMOD_SoundGroup_SetVolume(IntPtr soundgroup, float volume)
{
}

RESULT SoundGroup::FMOD_SoundGroup_GetVolume(IntPtr soundgroup, float& volume)
{
}

RESULT SoundGroup::FMOD_SoundGroup_Stop(IntPtr soundgroup)
{
}

RESULT SoundGroup::FMOD_SoundGroup_GetName(IntPtr soundgroup, IntPtr name, int32_t namelen)
{
}

RESULT SoundGroup::FMOD_SoundGroup_GetNumSounds(IntPtr soundgroup, int32_t& numsounds)
{
}

RESULT SoundGroup::FMOD_SoundGroup_GetSound(IntPtr soundgroup, int32_t index, IntPtr& sound)
{
}

RESULT SoundGroup::FMOD_SoundGroup_GetNumPlaying(IntPtr soundgroup, int32_t& numplaying)
{
}

RESULT SoundGroup::FMOD_SoundGroup_SetUserData(IntPtr soundgroup, IntPtr userdata)
{
}

RESULT SoundGroup::FMOD_SoundGroup_GetUserData(IntPtr soundgroup, IntPtr& userdata)
{
}

SoundGroup::SoundGroup(IntPtr raw) : HandleBase(raw)
{
}

} // namespace FMOD
