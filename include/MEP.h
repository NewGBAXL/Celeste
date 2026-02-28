#pragma once

#include <system/string.h>

namespace Celeste {

// Token: 0x0200025B RID: 603
class MEP : public System::Object
{
    typedef MEP ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String Key;
    float Value;
    
    MEP();
    MEP(System::String key, float value);
    
};

} // namespace Celeste


