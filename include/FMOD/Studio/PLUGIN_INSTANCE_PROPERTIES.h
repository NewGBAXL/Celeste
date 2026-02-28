#pragma once

#include <system/object.h>

namespace FMOD {

namespace Studio {

// Token: 0x020000D4 RID: 212
class PLUGIN_INSTANCE_PROPERTIES : public System::Object, public System::Details::BoxableObjectBase
{
    typedef PLUGIN_INSTANCE_PROPERTIES ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    IntPtr name;
    IntPtr dsp;
    
    PLUGIN_INSTANCE_PROPERTIES();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Studio
} // namespace FMOD


