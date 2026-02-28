#include "FMOD/Studio/SOUND_INFO.h"

#include <system/text/encoding.h>
#include <system/runtime/interop_services/marshal.h>

#include "FMOD/MODE.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(1322276976u, ::FMOD::Studio::SOUND_INFO, ThisTypeBaseTypesInfo);

System::String SOUND_INFO::get_name()
{
    if ((this->mode & (FMOD::MODE::OPENMEMORY | FMOD::MODE::OPENMEMORY_POINT)) != FMOD::MODE::DEFAULT || this->name_or_data == nullptr)
    {
        return nullptr;
    }
    int32_t num = System::Array<uint8_t>::IndexOf(this->name_or_data, 0);
    if (num > 0)
    {
        return System::Text::Encoding::get_UTF8()->GetString(this->name_or_data, 0, num);
    }
    return nullptr;
}

SOUND_INFO::SOUND_INFO() : mode(((FMOD::MODE)0)), subsoundindex(0)
{
}

SOUND_INFO::~SOUND_INFO()
{
    if (this->exinfo.inclusionlist != IntPtrZero)
    {
        System::Runtime::InteropServices::Marshal::FreeHGlobal(this->exinfo.inclusionlist);
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SOUND_INFO::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::Studio::SOUND_INFO::name_or_data", this->name_or_data);
    result.Add("FMOD::Studio::SOUND_INFO::mode", this->mode);
    result.Add("FMOD::Studio::SOUND_INFO::exinfo", this->exinfo);
}
#endif

} // namespace Studio
} // namespace FMOD
