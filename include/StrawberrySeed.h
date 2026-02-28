#pragma once

#include "Platform.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class BloomPoint;
class Follower;
class Level;
class Player;
class Strawberry;
class VertexLight;
} // namespace Celeste
namespace Monocle
{
class Entity;
class ParticleSystem;
class ParticleType;
class Scene;
class Shaker;
class SineWave;
class Sprite;
class Tween;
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

// Token: 0x02000332 RID: 818
class StrawberrySeed : public Monocle::Entity
{
    typedef StrawberrySeed ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_Collected();
    
    static System::SharedPtr<Monocle::ParticleType> P_Burst;
    System::SharedPtr<Celeste::Strawberry> Strawberry;
    
    void _anonymous_method_0(System::SharedPtr<StrawberrySeed> self, System::SharedPtr<Platform> p);
    void _anonymous_method_1(System::SharedPtr<StrawberrySeed> self, float v);
    
    StrawberrySeed(System::SharedPtr<Celeste::Strawberry> strawberry, Microsoft::Xna::Framework::Vector2 position, int32_t index, bool ghost);
    
    void _anonymous_method_2(System::SharedPtr<StrawberrySeed> self, System::String s);
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void OnAllCollected();
    void StartSpinAnimation(Microsoft::Xna::Framework::Vector2 averagePos, Microsoft::Xna::Framework::Vector2 centerPos, float angleOffset, float time);
    void StartCombineAnimation(Microsoft::Xna::Framework::Vector2 centerPos, float time, System::SharedPtr<Monocle::ParticleSystem> particleSystem);
    
protected:

    virtual ~StrawberrySeed();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float LoseDelay;
    static const float LoseGraceTime;
    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Follower> follower;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    System::SharedPtr<Platform> attached;
    System::SharedPtr<Monocle::SineWave> sine;
    System::SharedPtr<Monocle::Tween> lightTween;
    System::SharedPtr<VertexLight> light;
    System::SharedPtr<BloomPoint> bloom;
    System::SharedPtr<Monocle::Shaker> shaker;
    int32_t index;
    Microsoft::Xna::Framework::Vector2 start;
    System::SharedPtr<Player> player;
    System::SharedPtr<Level> level;
    float canLoseTimer;
    float loseTimer;
    bool finished;
    bool losing;
    bool ghost;
    
    void OnPlayer(System::SharedPtr<Player> player);
    void OnGainLeader();
    void OnLoseLeader();
    System::SharedPtr<System::Collections::IEnumerator> ReturnRoutine();
    
};

} // namespace Celeste


