#pragma once

#include <system/object.h>

#include "FMOD/VECTOR.h"

namespace FMOD {

namespace Studio {

// Token: 0x020000B7 RID: 183
class _3D_ATTRIBUTES : public System::Object, public System::Details::BoxableObjectBase
{
    typedef _3D_ATTRIBUTES ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    VECTOR position;
    VECTOR velocity;
    VECTOR forward;
    VECTOR up;
    
    _3D_ATTRIBUTES();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Studio
} // namespace FMOD


