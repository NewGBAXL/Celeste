#pragma once

#include <system/object.h>

#include "FMOD/Studio/BUFFER_INFO.h"

namespace FMOD {

namespace Studio {

// Token: 0x020000BE RID: 190
class BUFFER_USAGE : public System::Object, public System::Details::BoxableObjectBase
{
    typedef BUFFER_USAGE ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    BUFFER_INFO studiocommandqueue;
    BUFFER_INFO studiohandle;
    
    BUFFER_USAGE();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Studio
} // namespace FMOD


