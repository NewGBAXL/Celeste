#pragma once

#include <system/shared_ptr.h>

#include "CollisionData.h"
#include "Collision.h"
#include "Actor.h"

namespace Celeste
{
class BirdTutorialGui;
class EntityData;
class Holdable;
class HoldableCollider;
class Level;
class Seeker;
class Solid;
class Spring;
} // namespace Celeste
namespace Monocle
{
class Entity;
class ParticleType;
class Scene;
class Sprite;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200035A RID: 858
class TheoCrystal : public Actor
{
    typedef TheoCrystal ThisType;
    typedef Actor BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Impact;
    Microsoft::Xna::Framework::Vector2 Speed;
    bool OnPedestal;
    System::SharedPtr<Holdable> Hold;
    
    TheoCrystal(Microsoft::Xna::Framework::Vector2 position);
    TheoCrystal(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    System::SharedPtr<System::Collections::IEnumerator> Shatter();
    void ExplodeLaunch(Microsoft::Xna::Framework::Vector2 from);
    void Swat(System::SharedPtr<HoldableCollider> hc, int32_t dir);
    bool Dangerous(System::SharedPtr<HoldableCollider> holdableCollider);
    void HitSeeker(System::SharedPtr<Seeker> seeker);
    void HitSpinner(System::SharedPtr<Monocle::Entity> spinner);
    bool HitSpring(System::SharedPtr<Spring> spring);
    bool IsRiding(System::SharedPtr<Solid> solid) override;
    void Die();
    
protected:

    void OnSquish(CollisionData data) override;
    
    virtual ~TheoCrystal();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> sprite;
    bool dead;
    System::SharedPtr<Celeste::Level> Level;
    Collision onCollideH;
    Collision onCollideV;
    float noGravityTimer;
    Microsoft::Xna::Framework::Vector2 prevLiftSpeed;
    Microsoft::Xna::Framework::Vector2 previousPosition;
    System::SharedPtr<HoldableCollider> hitSeeker;
    float swatTimer;
    bool shattering;
    float hardVerticalHitSoundCooldown;
    System::SharedPtr<BirdTutorialGui> tutorialGui;
    float tutorialTimer;
    
    void OnCollideH(CollisionData data);
    void OnCollideV(CollisionData data);
    void ImpactParticles(Microsoft::Xna::Framework::Vector2 dir);
    void OnPickup();
    void OnRelease(Microsoft::Xna::Framework::Vector2 force);
    
};

} // namespace Celeste


