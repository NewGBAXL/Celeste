#include "RunLengthEncoding.h"

#include <system/text/string_builder.h>
#include <system/collections/list.h>
#include <cstdint>

namespace Celeste {

System::ArrayPtr<uint8_t> RunLengthEncoding::Encode(System::String str)
{
    System::SharedPtr<System::Collections::Generic::List<uint8_t>> list = System::MakeObject<System::Collections::Generic::List<uint8_t>>();
    for (int32_t i = 0; i < str.get_Length(); i++)
    {
        uint8_t b = 1;
        char16_t c = str[i];
        while (i + 1 < str.get_Length() && str[i + 1] == c && b < 255)
        {
            b += 1;
            i++;
        }
        list->Add(b);
        list->Add((uint8_t)c);
    }
    return list->ToArray();
}

System::String RunLengthEncoding::Decode(System::ArrayPtr<uint8_t> bytes)
{
    System::SharedPtr<System::Text::StringBuilder> stringBuilder = System::MakeObject<System::Text::StringBuilder>();
    for (int32_t i = 0; i < bytes->get_Length(); i += 2)
    {
        stringBuilder->Append((char16_t)bytes[i + 1], (int32_t)bytes[i]);
    }
    return stringBuilder->ToString();
}

} // namespace Celeste
