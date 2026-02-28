#include "FMOD/Studio/VCA.h"

#include <system/text/encoding.h>
#include <system/guid.h>

#include "FMOD/RESULT.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(1148658178u, ::FMOD::Studio::VCA, ThisTypeBaseTypesInfo);

RESULT VCA::getID(System::Guid& id)
{
    return VCA::FMOD_Studio_VCA_GetID(this->rawPtr, id);
}

RESULT VCA::getPath(System::String& path)
{
    path.reset();
    System::ArrayPtr<uint8_t> array = System::MakeArray<uint8_t>(256, 0);
    int32_t num = 0;
    RESULT result = VCA::FMOD_Studio_VCA_GetPath(this->rawPtr, array, array->get_Length(), num);
    if (result == FMOD::RESULT::ERR_TRUNCATED)
    {
        array = System::MakeArray<uint8_t>(num, 0);
        result = VCA::FMOD_Studio_VCA_GetPath(this->rawPtr, array, array->get_Length(), num);
    }
    if (result == FMOD::RESULT::OK)
    {
        path = System::Text::Encoding::get_UTF8()->GetString(array, 0, num - 1);
    }
    return result;
}

RESULT VCA::getVolume(float& volume, float& finalvolume)
{
    return VCA::FMOD_Studio_VCA_GetVolume(this->rawPtr, volume, finalvolume);
}

RESULT VCA::setVolume(float volume)
{
    return VCA::FMOD_Studio_VCA_SetVolume(this->rawPtr, volume);
}

bool VCA::FMOD_Studio_VCA_IsValid(IntPtr vca)
{
}

RESULT VCA::FMOD_Studio_VCA_GetID(IntPtr vca, System::Guid& id)
{
}

RESULT VCA::FMOD_Studio_VCA_GetPath(IntPtr vca, System::ArrayPtr<uint8_t> path, int32_t size, int32_t& retrieved)
{
}

RESULT VCA::FMOD_Studio_VCA_GetVolume(IntPtr vca, float& volume, float& finalvolume)
{
}

RESULT VCA::FMOD_Studio_VCA_SetVolume(IntPtr vca, float value)
{
}

VCA::VCA(IntPtr raw) : HandleBase(raw)
{
}

bool VCA::isValidInternal()
{
    return VCA::FMOD_Studio_VCA_IsValid(this->rawPtr);
}

} // namespace Studio
} // namespace FMOD
