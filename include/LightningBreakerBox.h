#pragma once

#include <system/string.h>
#include <cstdint>

#include "Solid.h"

namespace Celeste
{
enum class DashCollisionResults;
class EntityData;
class Player;
class SoundSource;
} // namespace Celeste
namespace Monocle
{
class Coroutine;
class ParticleType;
class Scene;
class Shaker;
class SineWave;
class Sprite;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200014F RID: 335
class LightningBreakerBox : public Solid
{
    typedef LightningBreakerBox ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Smash;
    static System::SharedPtr<Monocle::ParticleType> P_Sparks;
    
    void _anonymous_method_0(System::SharedPtr<LightningBreakerBox> self, System::String anim);
    
    LightningBreakerBox(Microsoft::Xna::Framework::Vector2 position, bool flipX);
    LightningBreakerBox(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 levelOffset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    DashCollisionResults Dashed(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 dir);
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~LightningBreakerBox();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::SineWave> sine;
    Microsoft::Xna::Framework::Vector2 start;
    float sink;
    int32_t health;
    bool flag;
    float shakeCounter;
    System::String music;
    int32_t musicProgress;
    bool musicStoreInSession;
    Microsoft::Xna::Framework::Vector2 bounceDir;
    System::SharedPtr<Monocle::Wiggler> bounce;
    System::SharedPtr<Monocle::Shaker> shaker;
    bool makeSparks;
    bool smashParticles;
    System::SharedPtr<Monocle::Coroutine> pulseRoutine;
    System::SharedPtr<SoundSource> firstHitSfx;
    bool spikesLeft;
    bool spikesRight;
    bool spikesUp;
    bool spikesDown;
    
    void SmashParticles(Microsoft::Xna::Framework::Vector2 dir);
    void Pulse();
    void Break();
    
};

} // namespace Celeste


