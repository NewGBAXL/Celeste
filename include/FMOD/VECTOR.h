#pragma once

#include <system/object.h>

namespace FMOD {

// Token: 0x02000007 RID: 7
class VECTOR : public System::Object, public System::Details::BoxableObjectBase
{
    typedef VECTOR ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float x;
    float y;
    float z;
    
    VECTOR();
    
};

} // namespace FMOD


