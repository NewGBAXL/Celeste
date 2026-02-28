#pragma once

#include <system/object.h>
#include <cstdint>

namespace Celeste {

// Token: 0x02000365 RID: 869
class PlayerAnimMetadata : public System::Object
{
    typedef PlayerAnimMetadata ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 HairOffset;
    int32_t Frame;
    int32_t CarryYOffset;
    bool HasHair;
    
    PlayerAnimMetadata();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


