#pragma once

#include <system/object.h>

namespace FMOD {

// Token: 0x02000080 RID: 128
class DSP_PARAMETER_OVERALLGAIN : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_PARAMETER_OVERALLGAIN ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float linear_gain;
    float linear_gain_additive;
    
    DSP_PARAMETER_OVERALLGAIN();
    
};

} // namespace FMOD


