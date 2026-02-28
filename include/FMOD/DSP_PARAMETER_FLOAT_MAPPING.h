#pragma once

#include <system/object.h>

#include "FMOD/DSP_PARAMETER_FLOAT_MAPPING_PIECEWISE_LINEAR.h"

namespace FMOD
{
enum class DSP_PARAMETER_FLOAT_MAPPING_TYPE;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000078 RID: 120
class DSP_PARAMETER_FLOAT_MAPPING : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_PARAMETER_FLOAT_MAPPING ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    DSP_PARAMETER_FLOAT_MAPPING_TYPE type;
    DSP_PARAMETER_FLOAT_MAPPING_PIECEWISE_LINEAR piecewiselinearmapping;
    
    DSP_PARAMETER_FLOAT_MAPPING();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace FMOD


