#pragma once

#include <system/object.h>

namespace FMOD
{
enum class RESULT;
class System;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200003D RID: 61
class Factory : public System::Object
{
    typedef Factory ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static RESULT System_Create(System::SharedPtr<System>& system);
    
private:

    static RESULT FMOD_System_Create(IntPtr& system);
    
};

} // namespace FMOD


