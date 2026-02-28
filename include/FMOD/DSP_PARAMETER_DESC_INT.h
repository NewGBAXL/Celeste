#pragma once

#include <system/object.h>
#include <cstdint>

namespace FMOD {

// Token: 0x0200007A RID: 122
class DSP_PARAMETER_DESC_INT : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_PARAMETER_DESC_INT ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t min;
    int32_t max;
    int32_t defaultval;
    bool goestoinf;
    IntPtr valuenames;
    
    DSP_PARAMETER_DESC_INT();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace FMOD


