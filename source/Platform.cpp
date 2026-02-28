#include "Platform.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/random.h>

#include "StaticMover.h"
#include "Solid.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "JumpThru.h"
#include "Input.h"
#include "DashBlock.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1778222652u, ::Celeste::Platform, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Vector2 Platform::get_Shake()
{
    return this->shakeAmount;
}

System::SharedPtr<Monocle::Hitbox> Platform::get_Hitbox()
{
    return System::AsCast<Monocle::Hitbox>(Monocle::Entity::get_Collider());
}

Microsoft::Xna::Framework::Vector2 Platform::get_ExactPosition()
{
    return this->Position + this->movementCounter;
}

Platform::Platform(Microsoft::Xna::Framework::Vector2 position, bool safe) : Entity(position), Safe(false)
    , BlockWaterfalls(true), SurfaceSoundIndex(8), SurfaceSoundPriority(0)
    , staticMovers(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<StaticMover>>>())
    , shaking(false), shakeTimer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Safe = safe;
    Monocle::Entity::set_Depth(-9000);
}

void Platform::ClearRemainder()
{
    this->movementCounter = Microsoft::Xna::Framework::Vector2::get_Zero();
}

void Platform::Update()
{
    Monocle::Entity::Update();
    this->LiftSpeed = Microsoft::Xna::Framework::Vector2::get_Zero();
    if (this->shaking)
    {
        if (Monocle::Entity::get_Scene()->OnInterval(0.04f))
        {
            Microsoft::Xna::Framework::Vector2 value = this->shakeAmount;
            this->shakeAmount = Calc::ShakeVector(Calc::Random);
            this->OnShake(this->shakeAmount - value);
        }
        if (this->shakeTimer > 0.f)
        {
            this->shakeTimer -= Engine::get_DeltaTime();
            if (this->shakeTimer <= 0.f)
            {
                this->shaking = false;
                this->StopShaking();
            }
        }
    }
}

void Platform::StartShaking(float time /* = 0.f*/)
{
    this->shaking = true;
    this->shakeTimer = time;
}

void Platform::StopShaking()
{
    this->shaking = false;
    if (this->shakeAmount != Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        this->OnShake(-this->shakeAmount);
        this->shakeAmount = Microsoft::Xna::Framework::Vector2::get_Zero();
    }
}

void Platform::OnShake(Microsoft::Xna::Framework::Vector2 amount)
{
    this->ShakeStaticMovers(amount);
}

void Platform::ShakeStaticMovers(Microsoft::Xna::Framework::Vector2 amount)
{
    auto staticMover_enumerator = (this->staticMovers)->GetEnumerator();
    while (staticMover_enumerator->MoveNext())
    {
        auto&& staticMover = staticMover_enumerator->get_Current();
        
        staticMover->Shake(amount);
    }
}

void Platform::MoveStaticMovers(Microsoft::Xna::Framework::Vector2 amount)
{
    auto staticMover_enumerator = (this->staticMovers)->GetEnumerator();
    while (staticMover_enumerator->MoveNext())
    {
        auto&& staticMover = staticMover_enumerator->get_Current();
        
        staticMover->Move(amount);
    }
}

void Platform::DestroyStaticMovers()
{
    
    {
        auto staticMover_enumerator = (this->staticMovers)->GetEnumerator();
        while (staticMover_enumerator->MoveNext())
        {
            auto&& staticMover = staticMover_enumerator->get_Current();
            
            staticMover->Destroy();
        }
    }
    this->staticMovers->Clear();
}

void Platform::DisableStaticMovers()
{
    auto staticMover_enumerator = (this->staticMovers)->GetEnumerator();
    while (staticMover_enumerator->MoveNext())
    {
        auto&& staticMover = staticMover_enumerator->get_Current();
        
        staticMover->Disable();
    }
}

void Platform::EnableStaticMovers()
{
    auto staticMover_enumerator = (this->staticMovers)->GetEnumerator();
    while (staticMover_enumerator->MoveNext())
    {
        auto&& staticMover = staticMover_enumerator->get_Current();
        
        staticMover->Enable();
    }
}

void Platform::OnStaticMoverTrigger(System::SharedPtr<StaticMover> sm)
{
}

int32_t Platform::GetLandSoundIndex(System::SharedPtr<Monocle::Entity> entity)
{
    return this->SurfaceSoundIndex;
}

int32_t Platform::GetWallSoundIndex(System::SharedPtr<Player> player, int32_t side)
{
    return this->SurfaceSoundIndex;
}

int32_t Platform::GetStepSoundIndex(System::SharedPtr<Monocle::Entity> entity)
{
    return this->SurfaceSoundIndex;
}

void Platform::MoveH(float moveH)
{
    if (Engine::get_DeltaTime() == 0.f)
    {
        this->LiftSpeed.X = 0.f;
    }
    else
    {
        this->LiftSpeed.X = moveH / Engine::get_DeltaTime();
    }
    this->movementCounter.X = this->movementCounter.X + moveH;
    int32_t num = (int32_t)System::Math::Round((double)this->movementCounter.X);
    if (num != 0)
    {
        this->movementCounter.X = this->movementCounter.X - (float)num;
        this->MoveHExact(num);
    }
}

void Platform::MoveH(float moveH, float liftSpeedH)
{
    this->LiftSpeed.X = liftSpeedH;
    this->movementCounter.X = this->movementCounter.X + moveH;
    int32_t num = (int32_t)System::Math::Round((double)this->movementCounter.X);
    if (num != 0)
    {
        this->movementCounter.X = this->movementCounter.X - (float)num;
        this->MoveHExact(num);
    }
}

void Platform::MoveV(float moveV)
{
    if (Engine::get_DeltaTime() == 0.f)
    {
        this->LiftSpeed.Y = 0.f;
    }
    else
    {
        this->LiftSpeed.Y = moveV / Engine::get_DeltaTime();
    }
    this->movementCounter.Y = this->movementCounter.Y + moveV;
    int32_t num = (int32_t)System::Math::Round((double)this->movementCounter.Y);
    if (num != 0)
    {
        this->movementCounter.Y = this->movementCounter.Y - (float)num;
        this->MoveVExact(num);
    }
}

void Platform::MoveV(float moveV, float liftSpeedV)
{
    this->LiftSpeed.Y = liftSpeedV;
    this->movementCounter.Y = this->movementCounter.Y + moveV;
    int32_t num = (int32_t)System::Math::Round((double)this->movementCounter.Y);
    if (num != 0)
    {
        this->movementCounter.Y = this->movementCounter.Y - (float)num;
        this->MoveVExact(num);
    }
}

void Platform::MoveToX(float x)
{
    this->MoveH(x - this->get_ExactPosition().X);
}

void Platform::MoveToX(float x, float liftSpeedX)
{
    this->MoveH(x - this->get_ExactPosition().X, liftSpeedX);
}

void Platform::MoveToY(float y)
{
    this->MoveV(y - this->get_ExactPosition().Y);
}

void Platform::MoveToY(float y, float liftSpeedY)
{
    this->MoveV(y - this->get_ExactPosition().Y, liftSpeedY);
}

void Platform::MoveTo(Microsoft::Xna::Framework::Vector2 position)
{
    this->MoveToX(position.X);
    this->MoveToY(position.Y);
}

void Platform::MoveTo(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 liftSpeed)
{
    this->MoveToX(position.X, liftSpeed.X);
    this->MoveToY(position.Y, liftSpeed.Y);
}

void Platform::MoveTowardsX(float x, float amount)
{
    float x2 = Calc::Approach(this->get_ExactPosition().X, x, amount);
    this->MoveToX(x2);
}

void Platform::MoveTowardsY(float y, float amount)
{
    float y2 = Calc::Approach(this->get_ExactPosition().Y, y, amount);
    this->MoveToY(y2);
}

void Platform::MoveToNaive(Microsoft::Xna::Framework::Vector2 position)
{
    this->MoveToXNaive(position.X);
    this->MoveToYNaive(position.Y);
}

void Platform::MoveToXNaive(float x)
{
    this->MoveHNaive(x - this->get_ExactPosition().X);
}

void Platform::MoveToYNaive(float y)
{
    this->MoveVNaive(y - this->get_ExactPosition().Y);
}

void Platform::MoveHNaive(float moveH)
{
    if (Engine::get_DeltaTime() == 0.f)
    {
        this->LiftSpeed.X = 0.f;
    }
    else
    {
        this->LiftSpeed.X = moveH / Engine::get_DeltaTime();
    }
    this->movementCounter.X = this->movementCounter.X + moveH;
    int32_t num = (int32_t)System::Math::Round((double)this->movementCounter.X);
    if (num != 0)
    {
        this->movementCounter.X = this->movementCounter.X - (float)num;
        System::setter_add_wrap(static_cast<Entity*>(this), &Entity::get_X, &Entity::set_X, (float)num);
        this->MoveStaticMovers(Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)num);
    }
}

void Platform::MoveVNaive(float moveV)
{
    if (Engine::get_DeltaTime() == 0.f)
    {
        this->LiftSpeed.Y = 0.f;
    }
    else
    {
        this->LiftSpeed.Y = moveV / Engine::get_DeltaTime();
    }
    this->movementCounter.Y = this->movementCounter.Y + moveV;
    int32_t num = (int32_t)System::Math::Round((double)this->movementCounter.Y);
    if (num != 0)
    {
        this->movementCounter.Y = this->movementCounter.Y - (float)num;
        System::setter_add_wrap(static_cast<Entity*>(this), &Entity::get_Y, &Entity::set_Y, (float)num);
        this->MoveStaticMovers(Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)num);
    }
}

bool Platform::MoveHCollideSolids(float moveH, bool thruDashBlocks, System::Action<Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Vector2, System::SharedPtr<Platform>> onCollide /* = nullptr*/)
{
    if (Engine::get_DeltaTime() == 0.f)
    {
        this->LiftSpeed.X = 0.f;
    }
    else
    {
        this->LiftSpeed.X = moveH / Engine::get_DeltaTime();
    }
    this->movementCounter.X = this->movementCounter.X + moveH;
    int32_t num = (int32_t)System::Math::Round((double)this->movementCounter.X);
    if (num != 0)
    {
        this->movementCounter.X = this->movementCounter.X - (float)num;
        return this->MoveHExactCollideSolids(num, thruDashBlocks, onCollide);
    }
    return false;
}

bool Platform::MoveVCollideSolids(float moveV, bool thruDashBlocks, System::Action<Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Vector2, System::SharedPtr<Platform>> onCollide /* = nullptr*/)
{
    if (Engine::get_DeltaTime() == 0.f)
    {
        this->LiftSpeed.Y = 0.f;
    }
    else
    {
        this->LiftSpeed.Y = moveV / Engine::get_DeltaTime();
    }
    this->movementCounter.Y = this->movementCounter.Y + moveV;
    int32_t num = (int32_t)System::Math::Round((double)this->movementCounter.Y);
    if (num != 0)
    {
        this->movementCounter.Y = this->movementCounter.Y - (float)num;
        return this->MoveVExactCollideSolids(num, thruDashBlocks, onCollide);
    }
    return false;
}

bool Platform::MoveHCollideSolidsAndBounds(System::SharedPtr<Level> level, float moveH, bool thruDashBlocks, System::Action<Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Vector2, System::SharedPtr<Platform>> onCollide /* = nullptr*/)
{
    if (Engine::get_DeltaTime() == 0.f)
    {
        this->LiftSpeed.X = 0.f;
    }
    else
    {
        this->LiftSpeed.X = moveH / Engine::get_DeltaTime();
    }
    this->movementCounter.X = this->movementCounter.X + moveH;
    int32_t num = (int32_t)System::Math::Round((double)this->movementCounter.X);
    if (num != 0)
    {
        this->movementCounter.X = this->movementCounter.X - (float)num;
        bool flag;
        if (Monocle::Entity::get_Left() + (float)num < (float)level->get_Bounds().get_Left())
        {
            flag = true;
            num = level->get_Bounds().get_Left() - (int32_t)Monocle::Entity::get_Left();
        }
        else if (Monocle::Entity::get_Right() + (float)num > (float)level->get_Bounds().get_Right())
        {
            flag = true;
            num = level->get_Bounds().get_Right() - (int32_t)Monocle::Entity::get_Right();
        }
        else
        {
            flag = false;
        }
        return this->MoveHExactCollideSolids(num, thruDashBlocks, onCollide) || flag;
    }
    return false;
}

bool Platform::MoveVCollideSolidsAndBounds(System::SharedPtr<Level> level, float moveV, bool thruDashBlocks, System::Action<Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Vector2, System::SharedPtr<Platform>> onCollide /* = nullptr*/, bool checkBottom /* = true*/)
{
    if (Engine::get_DeltaTime() == 0.f)
    {
        this->LiftSpeed.Y = 0.f;
    }
    else
    {
        this->LiftSpeed.Y = moveV / Engine::get_DeltaTime();
    }
    this->movementCounter.Y = this->movementCounter.Y + moveV;
    int32_t num = (int32_t)System::Math::Round((double)this->movementCounter.Y);
    if (num != 0)
    {
        this->movementCounter.Y = this->movementCounter.Y - (float)num;
        int32_t num2 = level->get_Bounds().get_Bottom() + 32;
        bool flag;
        if (Monocle::Entity::get_Top() + (float)num < (float)level->get_Bounds().get_Top())
        {
            flag = true;
            num = level->get_Bounds().get_Top() - (int32_t)Monocle::Entity::get_Top();
        }
        else if (checkBottom && Monocle::Entity::get_Bottom() + (float)num > (float)num2)
        {
            flag = true;
            num = num2 - (int32_t)Monocle::Entity::get_Bottom();
        }
        else
        {
            flag = false;
        }
        return this->MoveVExactCollideSolids(num, thruDashBlocks, onCollide) || flag;
    }
    return false;
}

bool Platform::MoveHExactCollideSolids(int32_t moveH, bool thruDashBlocks, System::Action<Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Vector2, System::SharedPtr<Platform>> onCollide /* = nullptr*/)
{
    float x = Monocle::Entity::get_X();
    int32_t num = System::Math::Sign(moveH);
    int32_t num2 = 0;
    System::SharedPtr<Solid> solid;
    while (moveH != 0)
    {
        if (thruDashBlocks)
        {
            auto entity_enumerator = (Monocle::Entity::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<DashBlock> >())->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                System::SharedPtr<DashBlock> dashBlock = System::ExplicitCast<Celeste::DashBlock>(entity);
                if (Monocle::Entity::CollideCheck(dashBlock, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)num))
                {
                    dashBlock->Break(Monocle::Entity::get_Center(), Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)num, true, true);
                    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Shake(0.2f);
                    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
                }
            }
        }
        solid = Monocle::Entity::CollideFirst<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)num);
        if (solid != nullptr)
        {
            break;
        }
        num2 += num;
        moveH -= num;
        System::setter_add_wrap(static_cast<Entity*>(this), &Entity::get_X, &Entity::set_X, (float)num);
    }
    Monocle::Entity::set_X(x);
    this->MoveHExact(num2);
    if (solid != nullptr && onCollide != nullptr)
    {
        onCollide(Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)num, Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)num2, solid);
    }
    return solid != nullptr;
}

bool Platform::MoveVExactCollideSolids(int32_t moveV, bool thruDashBlocks, System::Action<Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Vector2, System::SharedPtr<Platform>> onCollide /* = nullptr*/)
{
    float y = Monocle::Entity::get_Y();
    int32_t num = System::Math::Sign(moveV);
    int32_t num2 = 0;
    System::SharedPtr<Platform> platform;
    while (moveV != 0)
    {
        if (thruDashBlocks)
        {
            auto entity_enumerator = (Monocle::Entity::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<DashBlock> >())->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                System::SharedPtr<DashBlock> dashBlock = System::ExplicitCast<Celeste::DashBlock>(entity);
                if (Monocle::Entity::CollideCheck(dashBlock, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)num))
                {
                    dashBlock->Break(Monocle::Entity::get_Center(), Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)num, true, true);
                    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Shake(0.2f);
                    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
                }
            }
        }
        platform = Monocle::Entity::CollideFirst<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)num);
        if (platform != nullptr)
        {
            break;
        }
        if (moveV > 0)
        {
            platform = Monocle::Entity::CollideFirstOutside<System::SharedPtr<JumpThru> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)num);
            if (platform != nullptr)
            {
                break;
            }
        }
        num2 += num;
        moveV -= num;
        System::setter_add_wrap(static_cast<Entity*>(this), &Entity::get_Y, &Entity::set_Y, (float)num);
    }
    Monocle::Entity::set_Y(y);
    this->MoveVExact(num2);
    if (platform != nullptr && onCollide != nullptr)
    {
        onCollide(Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)num, Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)num2, platform);
    }
    return platform != nullptr;
}

Platform::~Platform()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Platform::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Platform::LiftSpeed", this->LiftSpeed);
    result.Add("Celeste::Platform::OnDashCollide", this->OnDashCollide);
    result.Add("Celeste::Platform::OnCollide", this->OnCollide);
    result.Add("Celeste::Platform::staticMovers", this->staticMovers);
    result.Add("Celeste::Platform::movementCounter", this->movementCounter);
    result.Add("Celeste::Platform::shakeAmount", this->shakeAmount);
}
#endif

} // namespace Celeste
