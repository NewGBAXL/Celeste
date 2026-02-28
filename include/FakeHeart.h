#pragma once

#include <system/string.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class BloomPoint;
class EntityData;
class Holdable;
class HoldableCollider;
class Player;
class VertexLight;
} // namespace Celeste
namespace Monocle
{
class Entity;
class ParticleType;
class Scene;
class Sprite;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001AB RID: 427
class FakeHeart : public Monocle::Entity
{
    typedef FakeHeart ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Monocle::Wiggler> ScaleWiggler;
    
    FakeHeart(Microsoft::Xna::Framework::Vector2 position);
    FakeHeart(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void _anonymous_method_0(System::SharedPtr<FakeHeart> self, System::String anim);
    void _anonymous_method_1(System::SharedPtr<FakeHeart> self, float f);
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void OnHoldable(System::SharedPtr<Holdable> h);
    void OnPlayer(System::SharedPtr<Player> player);
    
protected:

    virtual ~FakeHeart();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float RespawnTime;
    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::ParticleType> shineParticle;
    System::SharedPtr<Monocle::Wiggler> moveWiggler;
    Microsoft::Xna::Framework::Vector2 moveWiggleDir;
    System::SharedPtr<BloomPoint> bloom;
    System::SharedPtr<VertexLight> light;
    System::SharedPtr<HoldableCollider> crystalCollider;
    float timer;
    float bounceSfxDelay;
    float respawnTimer;
    
    void Collect(System::SharedPtr<Player> player, float angle);
    
};

} // namespace Celeste


