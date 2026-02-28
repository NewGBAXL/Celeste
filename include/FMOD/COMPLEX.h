#pragma once

#include <system/object.h>

namespace FMOD {

// Token: 0x0200004E RID: 78
class COMPLEX : public System::Object, public System::Details::BoxableObjectBase
{
    typedef COMPLEX ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float real;
    float imag;
    
    COMPLEX();
    
};

} // namespace FMOD


