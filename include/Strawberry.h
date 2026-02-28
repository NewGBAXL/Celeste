#pragma once

#include <system/object.h>

#include "Monocle/Tween.h"
#include "Monocle/Entity.h"
#include "EntityID.h"

namespace Celeste
{
class BloomPoint;
class EntityData;
class Follower;
class Player;
class StrawberrySeed;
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
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
class IEnumerator;
} // namespace Collections
class String;
} // namespace System

namespace Celeste {

// Token: 0x02000355 RID: 853
class Strawberry : public Monocle::Entity
{
    typedef Strawberry ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_Winged();
    bool get_Golden();
    bool get_Moon();
    
    static System::SharedPtr<Monocle::ParticleType> P_Glow;
    static System::SharedPtr<Monocle::ParticleType> P_GhostGlow;
    static System::SharedPtr<Monocle::ParticleType> P_GoldGlow;
    static System::SharedPtr<Monocle::ParticleType> P_MoonGlow;
    static System::SharedPtr<Monocle::ParticleType> P_WingsBurst;
    EntityID ID;
    System::SharedPtr<Celeste::Follower> Follower;
    bool ReturnHomeWhenLost;
    bool WaitingOnSeeds;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<StrawberrySeed>>> Seeds;
    
    Strawberry(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, EntityID gid);
    
    void _anonymous_method_0(System::SharedPtr<Strawberry> self, float v);
    void _anonymous_method_1(System::SharedPtr<Strawberry> self, float v);
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void OnPlayer(System::SharedPtr<Player> player);
    void OnCollect();
    void _anonymous_method_2(System::SharedPtr<Strawberry> self, System::SharedPtr<Monocle::Tween> t);
    void _anonymous_method_3(System::SharedPtr<Strawberry> self, System::SharedPtr<Monocle::Tween> t);
    void _anonymous_method_5(System::SharedPtr<Strawberry> self, System::SharedPtr<Monocle::Tween> f);
    void _anonymous_method_4(System::SharedPtr<Strawberry> self);
    void CollectedSeeds();
    
protected:

    virtual ~Strawberry();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_Winged;
    
    void set_Winged(bool value);
    
    bool pr_Golden;
    
    void set_Golden(bool value);
    
    bool pr_Moon;
    
    void set_Moon(bool value);
    System::String get_gotSeedFlag();
    bool get_IsFirstStrawberry();
    
    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    System::SharedPtr<Monocle::Wiggler> rotateWiggler;
    System::SharedPtr<BloomPoint> bloom;
    System::SharedPtr<VertexLight> light;
    System::SharedPtr<Monocle::Tween> lightTween;
    float wobble;
    Microsoft::Xna::Framework::Vector2 start;
    float collectTimer;
    bool collected;
    bool isGhostBerry;
    bool flyingAway;
    float flapSpeed;
    
    void OnDash(Microsoft::Xna::Framework::Vector2 dir);
    void OnAnimate(System::String id);
    System::SharedPtr<System::Collections::IEnumerator> FlyAwayRoutine();
    System::SharedPtr<System::Collections::IEnumerator> CollectRoutine(int32_t collectIndex);
    void OnLoseLeader();
    
};

} // namespace Celeste


