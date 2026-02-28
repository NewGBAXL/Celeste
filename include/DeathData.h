#pragma once

#include <system/object.h>
#include <cstdint>

namespace Celeste {

// Token: 0x02000316 RID: 790
class DeathData : public System::Object
{
    typedef DeathData ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 Position;
    int32_t Amount;
    
    DeathData(Microsoft::Xna::Framework::Vector2 position);
    DeathData(System::SharedPtr<DeathData> old, Microsoft::Xna::Framework::Vector2 add);
    
    bool CombinesWith(Microsoft::Xna::Framework::Vector2 position);
    void Render();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


