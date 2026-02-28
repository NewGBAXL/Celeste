#pragma once

#include "Actor.h"

namespace Celeste
{
class CollisionData;
class EntityData;
enum class Facings;
class Player;
} // namespace Celeste
namespace Monocle
{
class Scene;
class Shaker;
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

// Token: 0x02000205 RID: 517
class PlayerSeeker : public Actor
{
    typedef PlayerSeeker ThisType;
    typedef Actor BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 get_CameraTarget();
    
    void _anonymous_method_0(System::SharedPtr<PlayerSeeker> self, System::String a);
    
    PlayerSeeker(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~PlayerSeeker();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Facings facing;
    System::SharedPtr<Monocle::Sprite> sprite;
    Microsoft::Xna::Framework::Vector2 speed;
    bool enabled;
    float dashTimer;
    Microsoft::Xna::Framework::Vector2 dashDirection;
    float trailTimerA;
    float trailTimerB;
    System::SharedPtr<Monocle::Shaker> shaker;
    
    System::SharedPtr<System::Collections::IEnumerator> IntroSequence();
    void BreakOutParticles();
    void OnPlayer(System::SharedPtr<Player> player);
    void End();
    void CreateTrail();
    void OnCollide(CollisionData data);
    void Dash(Microsoft::Xna::Framework::Vector2 dir);
    
};

} // namespace Celeste


