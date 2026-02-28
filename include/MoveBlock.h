#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

#include "Solid.h"
#include "Monocle/SimpleCurve.h"
#include "Monocle/Entity.h"
#include "CollisionData.h"
#include "Collision.h"
#include "Actor.h"

namespace Celeste
{
class EntityData;
class Player;
class SoundSource;
class StaticMover;
} // namespace Celeste
namespace FMOD
{
namespace Studio
{
class EventInstance;
} // namespace Studio
} // namespace FMOD
namespace Monocle
{
class Image;
class MTexture;
class ParticleType;
class Scene;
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
} // namespace System

namespace Celeste {

// Token: 0x020002C9 RID: 713
class MoveBlock : public Solid
{
    typedef MoveBlock ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Directions
    {
        Left,
        Right,
        Up,
        Down
    };
    
    
private:

    enum class MovementState
    {
        Idling,
        Moving,
        Breaking
    };
    
    
private:

    class Border : public Monocle::Entity
    {
        typedef Border ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<MoveBlock> Parent;
        
        Border(System::SharedPtr<MoveBlock> parent);
        
        void Update() override;
        void Render() override;
        
    protected:
    
        virtual ~Border();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class Debris : public Actor
    {
        typedef Debris ThisType;
        typedef Actor BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        void _anonymous_method_0(System::SharedPtr<MoveBlock::Debris> self, CollisionData c);
        void _anonymous_method_1(System::SharedPtr<MoveBlock::Debris> self, CollisionData c);
        
        Debris();
        
        System::SharedPtr<MoveBlock::Debris> Init(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 center, Microsoft::Xna::Framework::Vector2 returnTo);
        void Update() override;
        void StopMoving();
        void StartShaking();
        void ReturnHome(float duration);
        
    protected:
    
        void OnSquish(CollisionData data) override;
        
        virtual ~Debris();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<Monocle::Image> sprite;
        Microsoft::Xna::Framework::Vector2 home;
        Microsoft::Xna::Framework::Vector2 speed;
        bool shaking;
        bool returning;
        float returnEase;
        float returnDuration;
        Monocle::SimpleCurve returnCurve;
        bool firstHit;
        float alpha;
        Collision onCollideH;
        Collision onCollideV;
        float spin;
        
    };
    
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Activate;
    static System::SharedPtr<Monocle::ParticleType> P_Break;
    static System::SharedPtr<Monocle::ParticleType> P_Move;
    
    MoveBlock(Microsoft::Xna::Framework::Vector2 position, int32_t width, int32_t height, MoveBlock::Directions direction, bool canSteer, bool fast);
    MoveBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void OnStaticMoverTrigger(System::SharedPtr<StaticMover> sm) override;
    void MoveHExact(int32_t move) override;
    void MoveVExact(int32_t move) override;
    void Render() override;
    
protected:

    virtual ~MoveBlock();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float Accel;
    static const float MoveSpeed;
    static const float FastMoveSpeed;
    static const float SteerSpeed;
    static const float MaxAngle;
    static const float NoSteerTime;
    static const float CrashTime;
    static const float CrashResetTime;
    static const float RegenTime;
    bool canSteer;
    bool fast;
    MoveBlock::Directions direction;
    float homeAngle;
    int32_t angleSteerSign;
    Microsoft::Xna::Framework::Vector2 startPosition;
    MoveBlock::MovementState state;
    bool leftPressed;
    bool rightPressed;
    bool topPressed;
    float speed;
    float targetSpeed;
    float angle;
    float targetAngle;
    System::SharedPtr<Player> noSquish;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> body;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> topButton;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> leftButton;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> rightButton;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> arrows;
    System::SharedPtr<MoveBlock::Border> border;
    Microsoft::Xna::Framework::Color fillColor;
    float flash;
    System::SharedPtr<SoundSource> moveSfx;
    bool triggered;
    static Microsoft::Xna::Framework::Color idleBgFill;
    static Microsoft::Xna::Framework::Color pressedBgFill;
    static Microsoft::Xna::Framework::Color breakingBgFill;
    float particleRemainder;
    
    System::SharedPtr<System::Collections::IEnumerator> Controller();
    System::SharedPtr<System::Collections::IEnumerator> SoundFollowsDebrisCenter(System::SharedPtr<FMOD::Studio::EventInstance> instance, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MoveBlock::Debris>>> debris);
    bool MoveCheck(Microsoft::Xna::Framework::Vector2 speed);
    void UpdateColors();
    void AddImage(System::SharedPtr<Monocle::MTexture> tex, Microsoft::Xna::Framework::Vector2 position, float rotation, Microsoft::Xna::Framework::Vector2 scale, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> addTo);
    void SetVisible(System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> images, bool visible);
    void ActivateParticles();
    void BreakParticles();
    void MoveParticles();
    void ScrapeParticles(Microsoft::Xna::Framework::Vector2 dir);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


