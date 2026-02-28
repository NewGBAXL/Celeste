#pragma once

#include <system/object.h>

#include "FMOD/VECTOR.h"

namespace FMOD {

// Token: 0x02000008 RID: 8
class _3D_ATTRIBUTES : public System::Object, public System::Details::BoxableObjectBase
{
    typedef _3D_ATTRIBUTES ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    _3D_ATTRIBUTES();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    VECTOR position;
    VECTOR velocity;
    VECTOR forward;
    VECTOR up;
    
};

} // namespace FMOD


