#pragma once

#include <system/object.h>

namespace FMOD {

// Token: 0x0200007B RID: 123
class DSP_PARAMETER_DESC_BOOL : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_PARAMETER_DESC_BOOL ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool defaultval;
    IntPtr valuenames;
    
    DSP_PARAMETER_DESC_BOOL();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace FMOD


