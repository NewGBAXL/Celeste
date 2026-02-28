#pragma once

#include <system/object.h>
#include <cstdint>

namespace System
{
class String;
} // namespace System

namespace FMOD {

namespace Studio {

// Token: 0x020000E6 RID: 230
class MarshallingHelper : public System::Object
{
    typedef MarshallingHelper ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static int32_t stringLengthUtf8(IntPtr nativeUtf8);
    static System::String stringFromNativeUtf8(IntPtr nativeUtf8);
    
};

} // namespace Studio
} // namespace FMOD


