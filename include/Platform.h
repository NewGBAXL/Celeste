#pragma once

#include <system/shared_ptr.h>
#include <system/action.h>

#include "Monocle/Entity.h"
#include "DashCollision.h"

namespace Celeste
{
enum class DashCollisionResults;
class Level;
class Player;
class StaticMover;
} // namespace Celeste
namespace Monocle
{
class Entity;
class Hitbox;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200037C RID: 892
class Platform : public Monocle::Entity
{
    typedef Platform ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 get_Shake();
    System::SharedPtr<Monocle::Hitbox> get_Hitbox();
    Microsoft::Xna::Framework::Vector2 get_ExactPosition();
    
    Microsoft::Xna::Framework::Vector2 LiftSpeed;
    bool Safe;
    bool BlockWaterfalls;
    int32_t SurfaceSoundIndex;
    int32_t SurfaceSoundPriority;
    DashCollision OnDashCollide;
    System::Action<Microsoft::Xna::Framework::Vector2> OnCollide;
    
    Platform(Microsoft::Xna::Framework::Vector2 position, bool safe);
    
    void ClearRemainder();
    void Update() override;
    void StartShaking(float time = 0.f);
    void StopShaking();
    virtual void OnShake(Microsoft::Xna::Framework::Vector2 amount);
    void ShakeStaticMovers(Microsoft::Xna::Framework::Vector2 amount);
    void MoveStaticMovers(Microsoft::Xna::Framework::Vector2 amount);
    void DestroyStaticMovers();
    void DisableStaticMovers();
    void EnableStaticMovers();
    virtual void OnStaticMoverTrigger(System::SharedPtr<StaticMover> sm);
    virtual int32_t GetLandSoundIndex(System::SharedPtr<Monocle::Entity> entity);
    virtual int32_t GetWallSoundIndex(System::SharedPtr<Player> player, int32_t side);
    virtual int32_t GetStepSoundIndex(System::SharedPtr<Monocle::Entity> entity);
    void MoveH(float moveH);
    void MoveH(float moveH, float liftSpeedH);
    void MoveV(float moveV);
    void MoveV(float moveV, float liftSpeedV);
    void MoveToX(float x);
    void MoveToX(float x, float liftSpeedX);
    void MoveToY(float y);
    void MoveToY(float y, float liftSpeedY);
    void MoveTo(Microsoft::Xna::Framework::Vector2 position);
    void MoveTo(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 liftSpeed);
    void MoveTowardsX(float x, float amount);
    void MoveTowardsY(float y, float amount);
    virtual void MoveHExact(int32_t move) = 0;
    virtual void MoveVExact(int32_t move) = 0;
    void MoveToNaive(Microsoft::Xna::Framework::Vector2 position);
    void MoveToXNaive(float x);
    void MoveToYNaive(float y);
    void MoveHNaive(float moveH);
    void MoveVNaive(float moveV);
    bool MoveHCollideSolids(float moveH, bool thruDashBlocks, System::Action<Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Vector2, System::SharedPtr<Platform>> onCollide = nullptr);
    bool MoveVCollideSolids(float moveV, bool thruDashBlocks, System::Action<Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Vector2, System::SharedPtr<Platform>> onCollide = nullptr);
    bool MoveHCollideSolidsAndBounds(System::SharedPtr<Level> level, float moveH, bool thruDashBlocks, System::Action<Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Vector2, System::SharedPtr<Platform>> onCollide = nullptr);
    bool MoveVCollideSolidsAndBounds(System::SharedPtr<Level> level, float moveV, bool thruDashBlocks, System::Action<Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Vector2, System::SharedPtr<Platform>> onCollide = nullptr, bool checkBottom = true);
    bool MoveHExactCollideSolids(int32_t moveH, bool thruDashBlocks, System::Action<Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Vector2, System::SharedPtr<Platform>> onCollide = nullptr);
    bool MoveVExactCollideSolids(int32_t moveV, bool thruDashBlocks, System::Action<Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Vector2, System::SharedPtr<Platform>> onCollide = nullptr);
    
protected:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<StaticMover>>> staticMovers;
    
    virtual ~Platform();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 movementCounter;
    Microsoft::Xna::Framework::Vector2 shakeAmount;
    bool shaking;
    float shakeTimer;
    
};

} // namespace Celeste


