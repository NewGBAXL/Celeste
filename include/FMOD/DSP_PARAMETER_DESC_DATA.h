#pragma once

#include <system/object.h>
#include <cstdint>

namespace FMOD {

// Token: 0x0200007C RID: 124
class DSP_PARAMETER_DESC_DATA : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_PARAMETER_DESC_DATA ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t datatype;
    
    DSP_PARAMETER_DESC_DATA();
    
};

} // namespace FMOD


