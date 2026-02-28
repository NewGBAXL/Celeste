#include "StringMarshalHelper.h"

#include <system/text/string_builder.h>
#include <system/text/encoding.h>
#include <system/runtime/interop_services/marshal.h>
#include <system/array.h>
#include <cstdint>

namespace FMOD {

RTTI_INFO_IMPL_HASH(1384762047u, ::FMOD::StringMarshalHelper, ThisTypeBaseTypesInfo);

void StringMarshalHelper::NativeToBuilder(System::SharedPtr<System::Text::StringBuilder> builder, IntPtr nativeMem)
{
    System::ArrayPtr<uint8_t> array = System::MakeArray<uint8_t>(builder->get_Capacity(), 0);
    System::Runtime::InteropServices::Marshal::Copy(nativeMem, array, 0, builder->get_Capacity());
    int32_t num = System::Array<uint8_t>::IndexOf(array, 0);
    if (num > 0)
    {
        System::String string = System::Text::Encoding::get_UTF8()->GetString(array, 0, num);
        builder->Append(string);
    }
}

} // namespace FMOD
