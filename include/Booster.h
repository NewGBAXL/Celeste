#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class BloomPoint;
class DashListener;
class EntityData;
class Player;
class SoundSource;
class VertexLight;
} // namespace Celeste
namespace Monocle
{
class Coroutine;
class Entity;
class ParticleType;
class Scene;
class Sprite;
class Wiggler;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020002AF RID: 687
class Booster : public Monocle::Entity
{
    typedef Booster ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_BoostingPlayer();
    
    static System::SharedPtr<Monocle::ParticleType> P_Burst;
    static System::SharedPtr<Monocle::ParticleType> P_BurstRed;
    static System::SharedPtr<Monocle::ParticleType> P_Appear;
    static System::SharedPtr<Monocle::ParticleType> P_RedAppear;
    static Microsoft::Xna::Framework::Vector2 playerOffset;
    bool Ch9HubBooster;
    bool Ch9HubTransition;
    
    void _anonymous_method_0(System::SharedPtr<Booster> self, float f);
    
    Booster(Microsoft::Xna::Framework::Vector2 position, bool red);
    Booster(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Appear();
    void _anonymous_method_1(System::SharedPtr<Booster> self);
    void PlayerBoosted(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 direction);
    void OnPlayerDashed(Microsoft::Xna::Framework::Vector2 direction);
    void PlayerReleased();
    void PlayerDied();
    void Respawn();
    void Update() override;
    void Render() override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~Booster();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_BoostingPlayer;
    
    void set_BoostingPlayer(bool value);
    
    static const float RespawnTime;
    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Entity> outline;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    System::SharedPtr<BloomPoint> bloom;
    System::SharedPtr<VertexLight> light;
    System::SharedPtr<Monocle::Coroutine> dashRoutine;
    System::SharedPtr<DashListener> dashListener;
    System::SharedPtr<Monocle::ParticleType> particleType;
    float respawnTimer;
    float cannotUseTimer;
    bool red;
    System::SharedPtr<SoundSource> loopingSfx;
    
    void AppearParticles();
    void OnPlayer(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> BoostRoutine(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 dir);
    
};

} // namespace Celeste


