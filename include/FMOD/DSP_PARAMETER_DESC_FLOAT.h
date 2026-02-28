#pragma once

#include <system/object.h>

#include "FMOD/DSP_PARAMETER_FLOAT_MAPPING.h"

namespace FMOD {

// Token: 0x02000079 RID: 121
class DSP_PARAMETER_DESC_FLOAT : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_PARAMETER_DESC_FLOAT ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float min;
    float max;
    float defaultval;
    DSP_PARAMETER_FLOAT_MAPPING mapping;
    
    DSP_PARAMETER_DESC_FLOAT();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace FMOD


