#pragma once

#include <system/object.h>
#include <cstdint>

namespace FMOD {

// Token: 0x02000077 RID: 119
class DSP_PARAMETER_FLOAT_MAPPING_PIECEWISE_LINEAR : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_PARAMETER_FLOAT_MAPPING_PIECEWISE_LINEAR ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t numpoints;
    IntPtr pointparamvalues;
    IntPtr pointpositions;
    
    DSP_PARAMETER_FLOAT_MAPPING_PIECEWISE_LINEAR();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace FMOD


