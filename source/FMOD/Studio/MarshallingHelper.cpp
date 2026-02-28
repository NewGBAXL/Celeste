#include "MarshallingHelper.h"

#include <system/text/encoding.h>
#include <system/runtime/interop_services/marshal.h>
#include <system/array.h>

#include "FMOD/Studio/MarshallingHelper.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(737189104u, ::FMOD::Studio::MarshallingHelper, ThisTypeBaseTypesInfo);

int32_t MarshallingHelper::stringLengthUtf8(IntPtr nativeUtf8)
{
    int32_t num = 0;
    while (System::Runtime::InteropServices::Marshal::ReadByte(nativeUtf8, num) != 0)
    {
        num++;
    }
    return num;
}

System::String MarshallingHelper::stringFromNativeUtf8(IntPtr nativeUtf8)
{
    int32_t num = MarshallingHelper::stringLengthUtf8(nativeUtf8);
    if (num == 0)
    {
        return System::String::Empty;
    }
    System::ArrayPtr<uint8_t> array = System::MakeArray<uint8_t>(num, 0);
    System::Runtime::InteropServices::Marshal::Copy(nativeUtf8, array, 0, array->get_Length());
    return System::Text::Encoding::get_UTF8()->GetString(array, 0, num);
}

} // namespace Studio
} // namespace FMOD
