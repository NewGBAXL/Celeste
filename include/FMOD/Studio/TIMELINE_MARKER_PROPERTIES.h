#pragma once

#include <system/object.h>
#include <cstdint>

namespace FMOD {

namespace Studio {

// Token: 0x020000B9 RID: 185
class TIMELINE_MARKER_PROPERTIES : public System::Object, public System::Details::BoxableObjectBase
{
    typedef TIMELINE_MARKER_PROPERTIES ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    IntPtr name;
    int32_t position;
    
    TIMELINE_MARKER_PROPERTIES();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Studio
} // namespace FMOD


