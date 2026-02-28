#include "Actor.h"

#include <system/setters_wrap.h>
#include <system/midpoint_rounding.h>
#include <system/math.h>

#include "Solid.h"
#include "Platform.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "JumpThru.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1430466380u, ::Celeste::Actor, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Vector2 Actor::get_ExactPosition()
{
    return this->Position + this->movementCounter;
}

Microsoft::Xna::Framework::Vector2 Actor::get_PositionRemainder()
{
    return this->movementCounter;
}

Microsoft::Xna::Framework::Vector2 Actor::get_LiftSpeed()
{
    if (this->currentLiftSpeed == Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        return this->lastLiftSpeed;
    }
    return this->currentLiftSpeed;
}

void Actor::set_LiftSpeed(Microsoft::Xna::Framework::Vector2 value)
{
    this->currentLiftSpeed = value;
    if (value != Microsoft::Xna::Framework::Vector2::get_Zero() && this->LiftSpeedGraceTime > 0.f)
    {
        this->lastLiftSpeed = value;
        this->liftSpeedTimer = this->LiftSpeedGraceTime;
    }
}

Actor::Actor(Microsoft::Xna::Framework::Vector2 position) : Entity(position), TreatNaive(false)
    , IgnoreJumpThrus(false), AllowPushing(true), LiftSpeedGraceTime(0.16f), liftSpeedTimer(0)
{
    this->SquishCallback = System::Delegate<void(CollisionData)>(&Actor::OnSquish, this);
}

void Actor::OnSquish(CollisionData data)
{
    if (!this->TrySquishWiggle(data, 3, 3))
    {
        Monocle::Entity::RemoveSelf();
    }
}

bool Actor::TrySquishWiggle(CollisionData data, int32_t wiggleX /* = 3*/, int32_t wiggleY /* = 3*/)
{
    data.Pusher->Collidable = true;
    for (int32_t i = 0; i <= wiggleX; i++)
    {
        for (int32_t j = 0; j <= wiggleY; j++)
        {
            if (i != 0 || j != 0)
            {
                for (int32_t k = 1; k >= -1; k -= 2)
                {
                    for (int32_t l = 1; l >= -1; l -= 2)
                    {
                        Microsoft::Xna::Framework::Vector2 value((float)(i * k), (float)(j * l));
                        if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + value))
                        {
                            this->Position += value;
                            data.Pusher->Collidable = false;
                            return true;
                        }
                    }
                }
            }
        }
    }
    for (int32_t m = 0; m <= wiggleX; m++)
    {
        for (int32_t n = 0; n <= wiggleY; n++)
        {
            if (m != 0 || n != 0)
            {
                for (int32_t num = 1; num >= -1; num -= 2)
                {
                    for (int32_t num2 = 1; num2 >= -1; num2 -= 2)
                    {
                        Microsoft::Xna::Framework::Vector2 value2((float)(m * num), (float)(n * num2));
                        if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(data.TargetPosition + value2))
                        {
                            this->Position = data.TargetPosition + value2;
                            data.Pusher->Collidable = false;
                            return true;
                        }
                    }
                }
            }
        }
    }
    data.Pusher->Collidable = false;
    return false;
}

bool Actor::IsRiding(System::SharedPtr<JumpThru> jumpThru)
{
    return !this->IgnoreJumpThrus && Monocle::Entity::CollideCheckOutside(jumpThru, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY());
}

bool Actor::IsRiding(System::SharedPtr<Solid> solid)
{
    return Monocle::Entity::CollideCheck(solid, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY());
}

bool Actor::OnGround(int32_t downCheck /* = 1*/)
{
    return Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)downCheck) || (!this->IgnoreJumpThrus && Monocle::Entity::CollideCheckOutside<System::SharedPtr<JumpThru> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)downCheck));
}

bool Actor::OnGround(Microsoft::Xna::Framework::Vector2 at, int32_t downCheck /* = 1*/)
{
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    this->Position = at;
    bool result = this->OnGround(downCheck);
    this->Position = position;
    return result;
}

void Actor::ZeroRemainderX()
{
    this->movementCounter.X = 0.f;
}

void Actor::ZeroRemainderY()
{
    this->movementCounter.Y = 0.f;
}

void Actor::Update()
{
    Monocle::Entity::Update();
    this->set_LiftSpeed(Microsoft::Xna::Framework::Vector2::get_Zero());
    if (this->liftSpeedTimer > 0.f)
    {
        this->liftSpeedTimer -= Engine::get_DeltaTime();
        if (this->liftSpeedTimer <= 0.f)
        {
            this->lastLiftSpeed = Microsoft::Xna::Framework::Vector2::get_Zero();
        }
    }
}

void Actor::ResetLiftSpeed()
{
    this->currentLiftSpeed = (this->lastLiftSpeed = Microsoft::Xna::Framework::Vector2::get_Zero());
    this->liftSpeedTimer = 0.f;
}

bool Actor::MoveH(float moveH, Collision onCollide /* = nullptr*/, System::SharedPtr<Solid> pusher /* = nullptr*/)
{
    this->movementCounter.X = this->movementCounter.X + moveH;
    int32_t num = (int32_t)System::Math::Round((double)this->movementCounter.X, System::MidpointRounding::ToEven);
    if (num != 0)
    {
        this->movementCounter.X = this->movementCounter.X - (float)num;
        return this->MoveHExact(num, onCollide, pusher);
    }
    return false;
}

bool Actor::MoveV(float moveV, Collision onCollide /* = nullptr*/, System::SharedPtr<Solid> pusher /* = nullptr*/)
{
    this->movementCounter.Y = this->movementCounter.Y + moveV;
    int32_t num = (int32_t)System::Math::Round((double)this->movementCounter.Y, System::MidpointRounding::ToEven);
    if (num != 0)
    {
        this->movementCounter.Y = this->movementCounter.Y - (float)num;
        return this->MoveVExact(num, onCollide, pusher);
    }
    return false;
}

bool Actor::MoveHExact(int32_t moveH, Collision onCollide /* = nullptr*/, System::SharedPtr<Solid> pusher /* = nullptr*/)
{
    Microsoft::Xna::Framework::Vector2 targetPosition = this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)moveH;
    int32_t num = System::Math::Sign(moveH);
    int32_t num2 = 0;
    while (moveH != 0)
    {
        System::SharedPtr<Solid> solid = Monocle::Entity::CollideFirst<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)num);
        if (solid != nullptr)
        {
            this->movementCounter.X = 0.f;
            if (onCollide != nullptr)
            {
                onCollide([&]{ auto tmp_0 = CollisionData(); tmp_0.Direction = Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)num; tmp_0.Moved = Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)num2; tmp_0.TargetPosition = targetPosition; tmp_0.Hit = solid; tmp_0.Pusher = pusher; return tmp_0; }());
            }
            return true;
        }
        num2 += num;
        moveH -= num;
        System::setter_add_wrap(static_cast<Entity*>(this), &Entity::get_X, &Entity::set_X, (float)num);
    }
    return false;
}

bool Actor::MoveVExact(int32_t moveV, Collision onCollide /* = nullptr*/, System::SharedPtr<Solid> pusher /* = nullptr*/)
{
    Microsoft::Xna::Framework::Vector2 targetPosition = this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)moveV;
    int32_t num = System::Math::Sign(moveV);
    int32_t num2 = 0;
    while (moveV != 0)
    {
        System::SharedPtr<Platform> platform = Monocle::Entity::CollideFirst<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)num);
        if (platform != nullptr)
        {
            this->movementCounter.Y = 0.f;
            if (onCollide != nullptr)
            {
                onCollide([&]{ auto tmp_1 = CollisionData(); tmp_1.Direction = Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)num; tmp_1.Moved = Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)num2; tmp_1.TargetPosition = targetPosition; tmp_1.Hit = platform; tmp_1.Pusher = pusher; return tmp_1; }());
            }
            return true;
        }
        if (moveV > 0 && !this->IgnoreJumpThrus)
        {
            platform = Monocle::Entity::CollideFirstOutside<System::SharedPtr<JumpThru> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)num);
            if (platform != nullptr)
            {
                this->movementCounter.Y = 0.f;
                if (onCollide != nullptr)
                {
                    onCollide([&]{ auto tmp_2 = CollisionData(); tmp_2.Direction = Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)num; tmp_2.Moved = Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)num2; tmp_2.TargetPosition = targetPosition; tmp_2.Hit = platform; tmp_2.Pusher = pusher; return tmp_2; }());
                }
                return true;
            }
        }
        num2 += num;
        moveV -= num;
        System::setter_add_wrap(static_cast<Entity*>(this), &Entity::get_Y, &Entity::set_Y, (float)num);
    }
    return false;
}

void Actor::MoveTowardsX(float targetX, float maxAmount, Collision onCollide /* = nullptr*/)
{
    float toX = Calc::Approach(this->get_ExactPosition().X, targetX, maxAmount);
    this->MoveToX(toX, onCollide);
}

void Actor::MoveTowardsY(float targetY, float maxAmount, Collision onCollide /* = nullptr*/)
{
    float toY = Calc::Approach(this->get_ExactPosition().Y, targetY, maxAmount);
    this->MoveToY(toY, onCollide);
}

void Actor::MoveToX(float toX, Collision onCollide /* = nullptr*/)
{
    this->MoveH(toX - this->get_ExactPosition().X, onCollide, nullptr);
}

void Actor::MoveToY(float toY, Collision onCollide /* = nullptr*/)
{
    this->MoveV(toY - this->get_ExactPosition().Y, onCollide, nullptr);
}

void Actor::NaiveMove(Microsoft::Xna::Framework::Vector2 amount)
{
    this->movementCounter += amount;
    int32_t num = (int32_t)System::Math::Round((double)this->movementCounter.X);
    int32_t num2 = (int32_t)System::Math::Round((double)this->movementCounter.Y);
    this->Position += Microsoft::Xna::Framework::Vector2((float)num, (float)num2);
    this->movementCounter -= Microsoft::Xna::Framework::Vector2((float)num, (float)num2);
}

Actor::~Actor()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Actor::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Actor::SquishCallback", this->SquishCallback);
    result.Add("Celeste::Actor::movementCounter", this->movementCounter);
    result.Add("Celeste::Actor::currentLiftSpeed", this->currentLiftSpeed);
    result.Add("Celeste::Actor::lastLiftSpeed", this->lastLiftSpeed);
}
#endif

} // namespace Celeste
