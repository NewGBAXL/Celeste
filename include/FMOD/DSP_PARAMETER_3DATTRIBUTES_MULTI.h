#pragma once

#include <system/array.h>
#include <cstdint>

#include "FMOD/_3D_ATTRIBUTES_.h"

namespace FMOD {

// Token: 0x02000082 RID: 130
class DSP_PARAMETER_3DATTRIBUTES_MULTI : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_PARAMETER_3DATTRIBUTES_MULTI ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t numlisteners;
    System::ArrayPtr<_3D_ATTRIBUTES> relative;
    System::ArrayPtr<float> weight;
    _3D_ATTRIBUTES absolute;
    
    DSP_PARAMETER_3DATTRIBUTES_MULTI();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace FMOD


