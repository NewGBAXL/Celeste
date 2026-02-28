#pragma once

#include <system/object.h>

#include "FMOD/_3D_ATTRIBUTES_.h"

namespace FMOD {

// Token: 0x02000081 RID: 129
class DSP_PARAMETER_3DATTRIBUTES : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_PARAMETER_3DATTRIBUTES ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    _3D_ATTRIBUTES relative;
    _3D_ATTRIBUTES absolute;
    
    DSP_PARAMETER_3DATTRIBUTES();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace FMOD


