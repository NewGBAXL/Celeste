#pragma once

#include <system/array.h>
#include <cstdint>

namespace Celeste {

// Token: 0x02000381 RID: 897
class RunLengthEncoding
{
    typedef RunLengthEncoding ThisType;
    
public:

    static System::ArrayPtr<uint8_t> Encode(System::String str);
    static System::String Decode(System::ArrayPtr<uint8_t> bytes);
    
public:
    RunLengthEncoding() = delete;
};

} // namespace Celeste


