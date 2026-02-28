#pragma once

#include "Monocle/Entity.h"
#include "CollisionData.h"
#include "Collision.h"
#include "Actor.h"

namespace Celeste
{
class EntityData;
class Holdable;
class HoldableCollider;
class JumpThru;
class Player;
class Solid;
class SoundSource;
class VertexLight;
} // namespace Celeste
namespace Monocle
{
class Camera;
class Circle;
class Hitbox;
class ParticleType;
class Scene;
class Shaker;
class SineWave;
class Sprite;
class StateMachine;
class Wiggler;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class HashSet;
template <typename> class List;
} // namespace Generic
class IEnumerator;
} // namespace Collections
class Random;
} // namespace System

namespace Celeste {

// Token: 0x020002C0 RID: 704
class Seeker : public Actor
{
    typedef Seeker ThisType;
    typedef Actor BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class PatrolPoint : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef PatrolPoint ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 Point;
        float Distance;
        
        PatrolPoint();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class RecoverBlast : public Monocle::Entity
    {
        typedef RecoverBlast ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        void _anonymous_method_3(System::SharedPtr<Seeker::RecoverBlast> self, System::String a);
        void Added(System::SharedPtr<Monocle::Scene> scene) override;
        static void Spawn(Microsoft::Xna::Framework::Vector2 position);
        
    protected:
    
        virtual ~RecoverBlast();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<Monocle::Sprite> sprite;
        
    };
    
    
public:

    bool get_Attacking();
    bool get_Spotted();
    bool get_Regenerating();
    
    static System::SharedPtr<Monocle::ParticleType> P_Attack;
    static System::SharedPtr<Monocle::ParticleType> P_HitWall;
    static System::SharedPtr<Monocle::ParticleType> P_Stomp;
    static System::SharedPtr<Monocle::ParticleType> P_Regen;
    static System::SharedPtr<Monocle::ParticleType> P_BreakOut;
    static Microsoft::Xna::Framework::Color TrailColor;
    System::SharedPtr<VertexLight> Light;
    Microsoft::Xna::Framework::Vector2 Speed;
    
    void _anonymous_method_0(System::SharedPtr<Seeker> self, System::String f);
    void _anonymous_method_1(System::SharedPtr<Seeker> self, System::String last, System::String next);
    void _anonymous_method_2(System::SharedPtr<Seeker> self, CollisionData d);
    
    Seeker(Microsoft::Xna::Framework::Vector2 position, System::ArrayPtr<Microsoft::Xna::Framework::Vector2> patrolPoints);
    Seeker(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    bool IsRiding(System::SharedPtr<JumpThru> jumpThru) override;
    bool IsRiding(System::SharedPtr<Solid> solid) override;
    void HitSpring();
    void Update() override;
    void Render() override;
    void DebugRender(System::SharedPtr<Monocle::Camera> camera) override;
    
protected:

    virtual ~Seeker();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 get_FollowTarget();
    
    static const int32_t StIdle;
    static const int32_t StPatrol;
    static const int32_t StSpotted;
    static const int32_t StAttack;
    static const int32_t StStunned;
    static const int32_t StSkidding;
    static const int32_t StRegenerate;
    static const int32_t StReturned;
    static const int32_t size;
    static const int32_t bounceWidth;
    static const int32_t bounceHeight;
    static const float Accel;
    static const float WallCollideStunThreshold;
    static const float StunXSpeed;
    static const float BounceSpeed;
    static const float SightDistSq;
    static const float ExplodeRadius;
    System::SharedPtr<Monocle::Hitbox> physicsHitbox;
    System::SharedPtr<Monocle::Hitbox> breakWallsHitbox;
    System::SharedPtr<Monocle::Hitbox> attackHitbox;
    System::SharedPtr<Monocle::Hitbox> bounceHitbox;
    System::SharedPtr<Monocle::Circle> pushRadius;
    System::SharedPtr<Monocle::Circle> breakWallsRadius;
    System::SharedPtr<Monocle::StateMachine> State;
    Microsoft::Xna::Framework::Vector2 lastSpottedAt;
    Microsoft::Xna::Framework::Vector2 lastPathTo;
    bool spotted;
    bool canSeePlayer;
    Collision onCollideH;
    Collision onCollideV;
    System::SharedPtr<System::Random> random;
    Microsoft::Xna::Framework::Vector2 lastPosition;
    System::SharedPtr<Monocle::Shaker> shaker;
    System::SharedPtr<Monocle::Wiggler> scaleWiggler;
    bool lastPathFound;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> path;
    int32_t pathIndex;
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> patrolPoints;
    System::SharedPtr<Monocle::SineWave> idleSineX;
    System::SharedPtr<Monocle::SineWave> idleSineY;
    bool dead;
    System::SharedPtr<SoundSource> boopedSfx;
    System::SharedPtr<SoundSource> aggroSfx;
    System::SharedPtr<SoundSource> reviveSfx;
    System::SharedPtr<Monocle::Sprite> sprite;
    int32_t facing;
    int32_t spriteFacing;
    System::String nextSprite;
    System::SharedPtr<HoldableCollider> theo;
    System::SharedPtr<System::Collections::Generic::HashSet<System::String>> flipAnimations;
    static const float FarDistSq;
    static const float IdleAccel;
    static const float IdleSpeed;
    static const float PatrolSpeed;
    static const int32_t PatrolChoices;
    static const float PatrolWaitTime;
    static System::ArrayPtr<Seeker::PatrolPoint> patrolChoices;
    float patrolWaitTimer;
    static const float SpottedTargetSpeed;
    static const float SpottedFarSpeed;
    static const float SpottedMaxYDist;
    static const float AttackMinXDist;
    static const float SpottedLosePlayerTime;
    static const float SpottedMinAttackTime;
    float spottedLosePlayerTimer;
    float spottedTurnDelay;
    static const float AttackWindUpSpeed;
    static const float AttackWindUpTime;
    static const float AttackStartSpeed;
    static const float AttackTargetSpeed;
    static const float AttackAccel;
    static const float DirectionDotThreshold;
    static const int32_t AttackTargetUpShift;
    static const float AttackMaxRotateRadians;
    float attackSpeed;
    bool attackWindUp;
    static const float StunnedAccel;
    static const float StunTime;
    static const float SkiddingAccel;
    static const float StrongSkiddingAccel;
    static const float StrongSkiddingTime;
    bool strongSkid;
    
    void OnAttackPlayer(System::SharedPtr<Player> player);
    void OnBouncePlayer(System::SharedPtr<Player> player);
    void GotBouncedOn(System::SharedPtr<Monocle::Entity> entity);
    bool CanSeePlayer(System::SharedPtr<Player> player);
    void TurnFacing(float dir, System::String gotoSprite = nullptr);
    void SnapFacing(float dir);
    void OnHoldable(System::SharedPtr<Holdable> holdable);
    void SlammedIntoWall(CollisionData data);
    void OnCollideH(CollisionData data);
    void OnCollideV(CollisionData data);
    void CreateTrail();
    int32_t IdleUpdate();
    System::SharedPtr<System::Collections::IEnumerator> IdleCoroutine();
    Microsoft::Xna::Framework::Vector2 GetPathSpeed(float magnitude);
    float GetSpeedMagnitude(float baseMagnitude);
    void PatrolBegin();
    int32_t PatrolUpdate();
    int32_t ChoosePatrolTarget();
    void SpottedBegin();
    int32_t SpottedUpdate();
    System::SharedPtr<System::Collections::IEnumerator> SpottedCoroutine();
    bool CanAttack();
    void AttackBegin();
    int32_t AttackUpdate();
    System::SharedPtr<System::Collections::IEnumerator> AttackCoroutine();
    int32_t StunnedUpdate();
    System::SharedPtr<System::Collections::IEnumerator> StunnedCoroutine();
    void SkiddingBegin();
    int32_t SkiddingUpdate();
    System::SharedPtr<System::Collections::IEnumerator> SkiddingCoroutine();
    void SkiddingEnd();
    void RegenerateBegin();
    void RegenerateEnd();
    int32_t RegenerateUpdate();
    System::SharedPtr<System::Collections::IEnumerator> RegenerateCoroutine();
    System::SharedPtr<System::Collections::IEnumerator> ReturnedCoroutine();
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


