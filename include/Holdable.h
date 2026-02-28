#pragma once

#include <system/shared_ptr.h>
#include <system/func.h>
#include <system/action.h>
#include <cstdint>

#include "Spring.h"
#include "Seeker.h"
#include "Monocle/Entity.h"
#include "Monocle/Component.h"
#include "HoldableCollider.h"

namespace Celeste
{
class HoldableCollider;
class Player;
class Seeker;
} // namespace Celeste
namespace Monocle
{
class Camera;
class Collider;
class Component;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000378 RID: 888
class Holdable : public Monocle::Component
{
    typedef Holdable ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Player> get_Holder();
    bool get_IsHeld();
    bool get_ShouldHaveGravity();
    
    System::SharedPtr<Monocle::Collider> PickupCollider;
    System::Action<> OnPickup;
    System::Action<Microsoft::Xna::Framework::Vector2> OnCarry;
    System::Action<Microsoft::Xna::Framework::Vector2> OnRelease;
    System::Func<System::SharedPtr<HoldableCollider>, bool> DangerousCheck;
    System::Action<System::SharedPtr<Seeker>> OnHitSeeker;
    System::Action<System::SharedPtr<HoldableCollider>, int32_t> OnSwat;
    System::Func<System::SharedPtr<Spring>, bool> OnHitSpring;
    System::Action<System::SharedPtr<Monocle::Entity>> OnHitSpinner;
    System::Func<Microsoft::Xna::Framework::Vector2> SpeedGetter;
    bool SlowRun;
    bool SlowFall;
    
    Holdable(float cannotHoldDelay = 0.1f);
    
    bool Check(System::SharedPtr<Player> player);
    void Added(System::SharedPtr<Monocle::Entity> entity) override;
    void EntityRemoved(System::SharedPtr<Monocle::Scene> scene) override;
    bool Pickup(System::SharedPtr<Player> player);
    void Carry(Microsoft::Xna::Framework::Vector2 position);
    void Release(Microsoft::Xna::Framework::Vector2 force);
    void Update() override;
    void CheckAgainstColliders();
    void DebugRender(System::SharedPtr<Monocle::Camera> camera) override;
    bool Dangerous(System::SharedPtr<HoldableCollider> hc);
    void HitSeeker(System::SharedPtr<Seeker> seeker);
    void Swat(System::SharedPtr<HoldableCollider> hc, int32_t dir);
    bool HitSpring(System::SharedPtr<Spring> spring);
    void HitSpinner(System::SharedPtr<Monocle::Entity> spinner);
    Microsoft::Xna::Framework::Vector2 GetSpeed();
    
protected:

    virtual ~Holdable();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> pr_Holder;
    
    void set_Holder(System::SharedPtr<Player> value);
    
    float cannotHoldDelay;
    Microsoft::Xna::Framework::Vector2 startPos;
    float gravityTimer;
    float cannotHoldTimer;
    int32_t idleDepth;
    
};

} // namespace Celeste


