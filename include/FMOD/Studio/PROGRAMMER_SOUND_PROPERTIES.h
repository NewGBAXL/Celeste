#pragma once

#include <system/string.h>
#include <cstdint>

namespace FMOD {

namespace Studio {

// Token: 0x020000B8 RID: 184
class PROGRAMMER_SOUND_PROPERTIES : public System::Object, public System::Details::BoxableObjectBase
{
    typedef PROGRAMMER_SOUND_PROPERTIES ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String name;
    IntPtr sound;
    int32_t subsoundIndex;
    
    PROGRAMMER_SOUND_PROPERTIES();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Studio
} // namespace FMOD


