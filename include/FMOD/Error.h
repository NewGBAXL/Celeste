#pragma once

#include <system/object.h>

namespace FMOD
{
enum class RESULT;
} // namespace FMOD
namespace System
{
class String;
} // namespace System

namespace FMOD {

// Token: 0x020000B3 RID: 179
class Error : public System::Object
{
    typedef Error ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::String String(RESULT errcode);
    
};

} // namespace FMOD


