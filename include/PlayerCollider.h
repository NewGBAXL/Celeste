#pragma once

#include "Player.h"
#include "Monocle/Component.h"

namespace Monocle
{
class Camera;
class Collider;
class Component;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200034F RID: 847
class PlayerCollider : public Monocle::Component
{
    typedef PlayerCollider ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::Action<System::SharedPtr<Player>> OnCollide;
    System::SharedPtr<Monocle::Collider> Collider;
    System::SharedPtr<Monocle::Collider> FeatherCollider;
    
    PlayerCollider(System::Action<System::SharedPtr<Player>> onCollide, System::SharedPtr<Monocle::Collider> collider = nullptr, System::SharedPtr<Monocle::Collider> featherCollider = nullptr);
    
    bool Check(System::SharedPtr<Player> player);
    void DebugRender(System::SharedPtr<Monocle::Camera> camera) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


