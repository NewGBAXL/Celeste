#pragma once

#include <system/string.h>

namespace Celeste {

// Token: 0x02000370 RID: 880
class DecalData : public System::Object
{
    typedef DecalData ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String Texture;
    Microsoft::Xna::Framework::Vector2 Position;
    Microsoft::Xna::Framework::Vector2 Scale;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


