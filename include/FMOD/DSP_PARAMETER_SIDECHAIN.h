#pragma once

#include <system/object.h>
#include <cstdint>

namespace FMOD {

// Token: 0x02000083 RID: 131
class DSP_PARAMETER_SIDECHAIN : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_PARAMETER_SIDECHAIN ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t sidechainenable;
    
    DSP_PARAMETER_SIDECHAIN();
    
};

} // namespace FMOD


