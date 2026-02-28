#pragma once

#include <system/object.h>
#include <system/multicast_delegate.h>
#include <cstdint>

#include "Monocle/Entity.h"
#include "CollisionData.h"

namespace Celeste
{
using Collision = System::MulticastDelegate<void(Celeste::CollisionData)>;
class JumpThru;
class Solid;
} // namespace Celeste
namespace Monocle
{
class Entity;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000377 RID: 887
class Actor : public Monocle::Entity
{
    typedef Actor ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 get_ExactPosition();
    Microsoft::Xna::Framework::Vector2 get_PositionRemainder();
    Microsoft::Xna::Framework::Vector2 get_LiftSpeed();
    void set_LiftSpeed(Microsoft::Xna::Framework::Vector2 value);
    
    Collision SquishCallback;
    bool TreatNaive;
    bool IgnoreJumpThrus;
    bool AllowPushing;
    float LiftSpeedGraceTime;
    
    Actor(Microsoft::Xna::Framework::Vector2 position);
    
    virtual bool IsRiding(System::SharedPtr<JumpThru> jumpThru);
    virtual bool IsRiding(System::SharedPtr<Solid> solid);
    bool OnGround(int32_t downCheck = 1);
    bool OnGround(Microsoft::Xna::Framework::Vector2 at, int32_t downCheck = 1);
    void ZeroRemainderX();
    void ZeroRemainderY();
    void Update() override;
    void ResetLiftSpeed();
    bool MoveH(float moveH, Collision onCollide = nullptr, System::SharedPtr<Solid> pusher = nullptr);
    bool MoveV(float moveV, Collision onCollide = nullptr, System::SharedPtr<Solid> pusher = nullptr);
    bool MoveHExact(int32_t moveH, Collision onCollide = nullptr, System::SharedPtr<Solid> pusher = nullptr);
    bool MoveVExact(int32_t moveV, Collision onCollide = nullptr, System::SharedPtr<Solid> pusher = nullptr);
    void MoveTowardsX(float targetX, float maxAmount, Collision onCollide = nullptr);
    void MoveTowardsY(float targetY, float maxAmount, Collision onCollide = nullptr);
    void MoveToX(float toX, Collision onCollide = nullptr);
    void MoveToY(float toY, Collision onCollide = nullptr);
    void NaiveMove(Microsoft::Xna::Framework::Vector2 amount);
    
protected:

    virtual void OnSquish(CollisionData data);
    bool TrySquishWiggle(CollisionData data, int32_t wiggleX = 3, int32_t wiggleY = 3);
    
    virtual ~Actor();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 movementCounter;
    Microsoft::Xna::Framework::Vector2 currentLiftSpeed;
    Microsoft::Xna::Framework::Vector2 lastLiftSpeed;
    float liftSpeedTimer;
    
};

} // namespace Celeste


