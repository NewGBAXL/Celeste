#pragma once

#include <system/object.h>

namespace System
{
namespace Text
{
class StringBuilder;
} // namespace Text
} // namespace System

namespace FMOD {

// Token: 0x0200004B RID: 75
class StringMarshalHelper : public System::Object
{
    typedef StringMarshalHelper ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static void NativeToBuilder(System::SharedPtr<System::Text::StringBuilder> builder, IntPtr nativeMem);
    
};

} // namespace FMOD


