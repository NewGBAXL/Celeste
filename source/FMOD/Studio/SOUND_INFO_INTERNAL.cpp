#include "FMOD/Studio/SOUND_INFO_INTERNAL.h"

#include <system/type_info.h>
#include <system/runtime/interop_services/marshal.h>
#include <system/object_ext.h>

#include "FMOD/Studio/SOUND_INFO.h"
#include "FMOD/Studio/MarshallingHelper.h"
#include "FMOD/MODE.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(683060076u, ::FMOD::Studio::SOUND_INFO_INTERNAL, ThisTypeBaseTypesInfo);

void SOUND_INFO_INTERNAL::assign(System::SharedPtr<SOUND_INFO>& publicInfo)
{
    publicInfo = System::MakeObject<SOUND_INFO>();
    publicInfo->mode = (*this).mode;
    publicInfo->exinfo = (*this).exinfo;
    publicInfo->exinfo.inclusionlist = System::Runtime::InteropServices::Marshal::AllocHGlobal(System::Runtime::InteropServices::Marshal::SizeOf(System::ObjectExt::GetType<int32_t>()));
    System::Runtime::InteropServices::Marshal::WriteInt32(publicInfo->exinfo.inclusionlist, (*this).subsoundindex);
    publicInfo->exinfo.inclusionlistnum = 1;
    publicInfo->subsoundindex = (*this).subsoundindex;
    if ((*this).name_or_data != IntPtrZero)
    {
        int32_t num;
        int32_t num2;
        if (((*this).mode & (FMOD::MODE::OPENMEMORY | FMOD::MODE::OPENMEMORY_POINT)) != FMOD::MODE::DEFAULT)
        {
            publicInfo->mode = ((publicInfo->mode & ~FMOD::MODE::OPENMEMORY_POINT) | FMOD::MODE::OPENMEMORY);
            num = (int32_t)(*this).exinfo.fileoffset;
            publicInfo->exinfo.fileoffset = 0U;
            num2 = (int32_t)(*this).exinfo.length;
        }
        else
        {
            num = 0;
            num2 = MarshallingHelper::stringLengthUtf8((*this).name_or_data) + 1;
        }
        publicInfo->name_or_data = System::MakeArray<uint8_t>(num2, 0);
        System::Runtime::InteropServices::Marshal::Copy(IntPtr(static_cast<int64_t>((*this).name_or_data) + (int64_t)num), publicInfo->name_or_data, 0, num2);
        return;
    }
    publicInfo->name_or_data.reset();
}

SOUND_INFO_INTERNAL::SOUND_INFO_INTERNAL() : name_or_data(IntPtrZero), mode(((FMOD::MODE)0)), subsoundindex(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SOUND_INFO_INTERNAL::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::Studio::SOUND_INFO_INTERNAL::name_or_data", this->name_or_data);
    result.Add("FMOD::Studio::SOUND_INFO_INTERNAL::mode", this->mode);
    result.Add("FMOD::Studio::SOUND_INFO_INTERNAL::exinfo", this->exinfo);
}
#endif

} // namespace Studio
} // namespace FMOD
