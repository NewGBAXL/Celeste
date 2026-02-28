#pragma once

#include <system/string.h>
#include <cstdint>

namespace FMOD {

// Token: 0x02000003 RID: 3
class VERSION : public System::Object
{
    typedef VERSION ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const int32_t number;
    static const System::String dll;
    
};

} // namespace FMOD


