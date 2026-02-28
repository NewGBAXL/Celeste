#pragma once

#include <system/object.h>

namespace Celeste
{
class Platform;
class Solid;
} // namespace Celeste

namespace Celeste {

// Token: 0x02000376 RID: 886
class CollisionData : public System::Object, public System::Details::BoxableObjectBase
{
    typedef CollisionData ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 Direction;
    Microsoft::Xna::Framework::Vector2 Moved;
    Microsoft::Xna::Framework::Vector2 TargetPosition;
    System::SharedPtr<Platform> Hit;
    System::SharedPtr<Solid> Pusher;
    static CollisionData Empty;
    
    CollisionData();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


