#include "FMOD/StringWrapper.h"

#include <system/text/encoding.h>
#include <system/runtime/interop_services/marshal.h>
#include <system/array.h>
#include <cstdint>

namespace FMOD {

RTTI_INFO_IMPL_HASH(3469987526u, ::FMOD::StringWrapper, ThisTypeBaseTypesInfo);

System::String StringWrapper::to_String(StringWrapper fstring)
{
    if (fstring.nativeUtf8Ptr == IntPtrZero)
    {
        return u"";
    }
    int32_t num = 0;
    while (System::Runtime::InteropServices::Marshal::ReadByte(fstring.nativeUtf8Ptr, num) != 0)
    {
        num++;
    }
    if (num > 0)
    {
        System::ArrayPtr<uint8_t> array = System::MakeArray<uint8_t>(num, 0);
        System::Runtime::InteropServices::Marshal::Copy(fstring.nativeUtf8Ptr, array, 0, num);
        return System::Text::Encoding::get_UTF8()->GetString(array, 0, num);
    }
    return u"";
}

StringWrapper::StringWrapper() : nativeUtf8Ptr(IntPtrZero)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void StringWrapper::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::StringWrapper::nativeUtf8Ptr", this->nativeUtf8Ptr);
}
#endif

} // namespace FMOD
