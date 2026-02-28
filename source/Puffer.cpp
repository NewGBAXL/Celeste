#include "Puffer.h"

#include <system/scope_guard.h>
#include <system/details/dispose_guard.h>
#include <functional>

#include "TouchSwitch.h"
#include "TheoCrystal.h"
#include "TempleCrackedBlock.h"
#include "Spring.h"
#include "Solid.h"
#include "Seeker.h"
#include "PufferCollider.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SineWave.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Component.h"
#include "Monocle/Collider.h"
#include "Monocle/Circle.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "FloatingDebris.h"
#include "EntityData.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2922515387u, ::Celeste::Puffer, ThisTypeBaseTypesInfo);

const float Puffer::RespawnTime = 2.5f;
const float Puffer::RespawnMoveTime = 0.5f;
const float Puffer::BounceSpeed = 200.f;
const float Puffer::ExplodeRadius = 40.f;
const float Puffer::DetectRadius = 32.f;
const float Puffer::StunnedAccel = 320.f;
const float Puffer::AlertedRadius = 60.f;
const float Puffer::CantExplodeTime = 0.5f;

void Puffer::_anonymous_method_0(System::SharedPtr<Puffer> self, float v)
{
    this->sprite->Rotation = v * 20.f * 0.017453292f;
}

Puffer::Puffer(Microsoft::Xna::Framework::Vector2 position, bool faceRight) : Actor(position)
    , state(((Celeste::Puffer::States)0)), goneTimer(0), cannotHitTimer(0), alertTimer(0), cantExplodeTimer(0)
    , playerAliveFade(0), facing(Microsoft::Xna::Framework::Vector2::get_One()), eyeSpin(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::Actor::set_Collider(System::MakeObject<Hitbox>(12.f, 10.f, -6.f, -5.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Puffer::OnPlayer, this)), System::MakeObject<Hitbox>(14.f, 12.f, -7.f, -7.f), nullptr));
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"pufferFish"));
    this->sprite->Play(u"idle", false, false);
    if (!faceRight)
    {
        this->facing.X = -1.f;
    }
    this->idleSine = System::MakeObject<SineWave>(0.5f, 0.f);
    this->idleSine->Randomize();
    Monocle::Entity::Add(this->idleSine);
    this->anchorPosition = this->Position;
    this->Position += Microsoft::Xna::Framework::Vector2(this->idleSine->get_Value() * 3.f, this->idleSine->get_ValueOverTwo() * 2.f);
    this->state = Celeste::Puffer::States::Idle;
    this->startPosition = (this->lastSinePosition = (this->lastSpeedPosition = this->Position));
    this->pushRadius = System::MakeObject<Circle>(40.f, 0.f, 0.f);
    this->detectRadius = System::MakeObject<Circle>(32.f, 0.f, 0.f);
    this->breakWallsRadius = System::MakeObject<Circle>(16.f, 0.f, 0.f);
    this->onCollideV = System::Delegate<void(CollisionData)>(&Puffer::OnCollideV, this);
    this->onCollideH = System::Delegate<void(CollisionData)>(&Puffer::OnCollideH, this);
    this->scale = Microsoft::Xna::Framework::Vector2::get_One();
    this->bounceWiggler = Wiggler::Create(0.6f, 2.5f, static_cast<System::Action<float>>(std::bind(&Puffer::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false);
    Monocle::Entity::Add(this->bounceWiggler);
    this->inflateWiggler = Wiggler::Create(0.6f, 2.f, static_cast<System::Action<float>>(nullptr), false, false);
    Monocle::Entity::Add(this->inflateWiggler);
}

Puffer::Puffer(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Puffer(data->Position + offset, data->Bool(u"right", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

bool Puffer::IsRiding(System::SharedPtr<JumpThru> jumpThru)
{
    return false;
}

bool Puffer::IsRiding(System::SharedPtr<Solid> solid)
{
    return false;
}

void Puffer::OnSquish(CollisionData data)
{
    this->Explode();
    this->GotoGone();
}

void Puffer::OnCollideH(CollisionData data)
{
    this->hitSpeed.X = this->hitSpeed.X * -0.8f;
}

void Puffer::OnCollideV(CollisionData data)
{
    if (data.Direction.Y > 0.f)
    {
        for (int32_t i = -1; i <= 1; i += 2)
        {
            for (int32_t j = 1; j <= 2; j++)
            {
                Microsoft::Xna::Framework::Vector2 vector = this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)j * (float)i;
                if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(vector) && !Celeste::Actor::OnGround(vector, 1))
                {
                    this->Position = vector;
                    return;
                }
            }
        }
        this->hitSpeed.Y = this->hitSpeed.Y * -0.2f;
    }
}

void Puffer::GotoIdle()
{
    if (this->state == Celeste::Puffer::States::Gone)
    {
        this->Position = this->startPosition;
        this->cantExplodeTimer = 0.5f;
        this->sprite->Play(u"recover", false, false);
        Audio::Play(u"event:/new_content/game/10_farewell/puffer_reform", this->Position);
    }
    this->lastSinePosition = (this->lastSpeedPosition = (this->anchorPosition = this->Position));
    this->hitSpeed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->idleSine->Reset();
    this->state = Celeste::Puffer::States::Idle;
}

void Puffer::GotoHit(Microsoft::Xna::Framework::Vector2 from)
{
    this->scale = Microsoft::Xna::Framework::Vector2(1.2f, 0.8f);
    this->hitSpeed = Microsoft::Xna::Framework::Vector2::get_UnitY() * 200.f;
    this->state = Celeste::Puffer::States::Hit;
    this->bounceWiggler->Start();
    this->Alert(true, false);
    Audio::Play(u"event:/new_content/game/10_farewell/puffer_boop", this->Position);
}

void Puffer::GotoHitSpeed(Microsoft::Xna::Framework::Vector2 speed)
{
    this->hitSpeed = speed;
    this->state = Celeste::Puffer::States::Hit;
}

void Puffer::GotoGone()
{
    Microsoft::Xna::Framework::Vector2 vector = this->Position + (this->startPosition - this->Position) * 0.5f;
    if ((this->startPosition - this->Position).LengthSquared() > 100.f)
    {
        if (System::Math::Abs(this->Position.Y - this->startPosition.Y) > System::Math::Abs(this->Position.X - this->startPosition.X))
        {
            if (this->Position.X > this->startPosition.X)
            {
                vector += Microsoft::Xna::Framework::Vector2::get_UnitX() * -24.f;
            }
            else
            {
                vector += Microsoft::Xna::Framework::Vector2::get_UnitX() * 24.f;
            }
        }
        else if (this->Position.Y > this->startPosition.Y)
        {
            vector += Microsoft::Xna::Framework::Vector2::get_UnitY() * -24.f;
        }
        else
        {
            vector += Microsoft::Xna::Framework::Vector2::get_UnitY() * 24.f;
        }
    }
    this->returnCurve = SimpleCurve(this->Position, this->startPosition, vector);
    this->Collidable = false;
    this->goneTimer = 2.5f;
    this->state = Celeste::Puffer::States::Gone;
}

void Puffer::Explode()
{
    System::SharedPtr<Monocle::Collider> collider = Celeste::Actor::get_Collider();
    Celeste::Actor::set_Collider(this->pushRadius);
    Audio::Play(u"event:/new_content/game/10_farewell/puffer_splode", this->Position);
    this->sprite->Play(u"explode", false, false);
    System::SharedPtr<Player> player = Monocle::Entity::CollideFirst<System::SharedPtr<Player> >();
    if (player != nullptr && !Celeste::Actor::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(this->Position, player->get_Center()))
    {
        player->ExplodeLaunch(this->Position, false, true);
    }
    System::SharedPtr<TheoCrystal> theoCrystal = Monocle::Entity::CollideFirst<System::SharedPtr<TheoCrystal> >();
    if (theoCrystal != nullptr && !Celeste::Actor::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(this->Position, theoCrystal->get_Center()))
    {
        theoCrystal->ExplodeLaunch(this->Position);
    }
    
    {
        auto entity_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<TempleCrackedBlock> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<TempleCrackedBlock> templeCrackedBlock = System::ExplicitCast<Celeste::TempleCrackedBlock>(entity);
            if (Monocle::Entity::CollideCheck(templeCrackedBlock))
            {
                templeCrackedBlock->Break(this->Position);
            }
        }
    }
    
    {
        auto entity2_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<TouchSwitch> >())->GetEnumerator();
        while (entity2_enumerator->MoveNext())
        {
            auto&& entity2 = entity2_enumerator->get_Current();
            
            System::SharedPtr<TouchSwitch> touchSwitch = System::ExplicitCast<Celeste::TouchSwitch>(entity2);
            if (Monocle::Entity::CollideCheck(touchSwitch))
            {
                touchSwitch->TurnOn();
            }
        }
    }
    
    {
        auto entity3_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<FloatingDebris> >())->GetEnumerator();
        while (entity3_enumerator->MoveNext())
        {
            auto&& entity3 = entity3_enumerator->get_Current();
            
            System::SharedPtr<FloatingDebris> floatingDebris = System::ExplicitCast<Celeste::FloatingDebris>(entity3);
            if (Monocle::Entity::CollideCheck(floatingDebris))
            {
                floatingDebris->OnExplode(this->Position);
            }
        }
    }
    Celeste::Actor::set_Collider(collider);
    System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    level->Shake(0.3f);
    level->Displacement->AddBurst(this->Position, 0.4f, 12.f, 36.f, 0.5f, nullptr, nullptr);
    level->Displacement->AddBurst(this->Position, 0.4f, 24.f, 48.f, 0.5f, nullptr, nullptr);
    level->Displacement->AddBurst(this->Position, 0.4f, 36.f, 60.f, 0.5f, nullptr, nullptr);
    for (float num = 0.f; num < 6.2831855f; num += 0.17453292f)
    {
        Microsoft::Xna::Framework::Vector2 position = Celeste::Actor::get_Center() + Calc::AngleToVector(num + Calc::Range(Calc::Random, -0.034906585f, 0.034906585f), (float)Calc::Range(Calc::Random, 12, 18));
        level->Particles->Emit(Seeker::P_Regen, position, num);
    }
}

void Puffer::Render()
{
    this->sprite->Scale = this->scale * (1.f + this->inflateWiggler->get_Value() * 0.4f);
    this->sprite->Scale *= this->facing;
    bool flag = false;
    if (this->sprite->get_CurrentAnimationID() != u"hidden" && this->sprite->get_CurrentAnimationID() != u"explode" && this->sprite->get_CurrentAnimationID() != u"recover")
    {
        flag = true;
    }
    else if (this->sprite->get_CurrentAnimationID() == u"explode" && this->sprite->get_CurrentAnimationFrame() <= 1)
    {
        flag = true;
    }
    else if (this->sprite->get_CurrentAnimationID() == u"recover" && this->sprite->get_CurrentAnimationFrame() >= 4)
    {
        flag = true;
    }
    if (flag)
    {
        this->sprite->DrawSimpleOutline();
    }
    float num = this->playerAliveFade * Calc::ClampedMap((this->Position - this->lastPlayerPos).Length(), 128.f, 96.f, 0.f, 1.f);
    if (num > 0.f && this->state != Celeste::Puffer::States::Gone)
    {
        bool flag2 = false;
        Microsoft::Xna::Framework::Vector2 vector = this->lastPlayerPos;
        if (vector.Y < Celeste::Actor::get_Y())
        {
            vector.Y = Celeste::Actor::get_Y() - (vector.Y - Celeste::Actor::get_Y()) * 0.5f;
            vector.X += vector.X - Celeste::Actor::get_X();
            flag2 = true;
        }
        float radiansB = Calc::Angle((vector - this->Position));
        for (int32_t i = 0; i < 28; i++)
        {
            float num2 = (float)System::Math::Sin((double)(Celeste::Actor::get_Scene()->TimeActive * 0.5f)) * 0.02f;
            float num3 = Calc::Map((float)i / 28.f + num2, 0.f, 1.f, -0.10471976f, 3.2463126f);
            num3 += this->bounceWiggler->get_Value() * 20.f * 0.017453292f;
            Microsoft::Xna::Framework::Vector2 value = Calc::AngleToVector(num3, 1.f);
            Microsoft::Xna::Framework::Vector2 vector2 = this->Position + value * 32.f;
            float num4 = Calc::ClampedMap(Calc::AbsAngleDiff(num3, radiansB), 1.5707964f, 0.17453292f, 0.f, 1.f);
            num4 = Ease::CubeOut(num4) * 0.8f * num;
            if (num4 > 0.f)
            {
                if (i == 0 || i == 27)
                {
                    Draw::Line(vector2, vector2 - value * 10.f, Microsoft::Xna::Framework::Color::get_White() * num4);
                }
                else
                {
                    Microsoft::Xna::Framework::Vector2 vector3 = value * (float)System::Math::Sin((double)(Celeste::Actor::get_Scene()->TimeActive * 2.f + (float)i * 0.6f));
                    if (i % 2 == 0)
                    {
                        vector3 *= -1.f;
                    }
                    vector2 += vector3;
                    if (!flag2 && Calc::AbsAngleDiff(num3, radiansB) <= 0.17453292f)
                    {
                        Draw::Line(vector2, vector2 - value * 3.f, Microsoft::Xna::Framework::Color::get_White() * num4);
                    }
                    else
                    {
                        Draw::Point(vector2, Microsoft::Xna::Framework::Color::get_White() * num4);
                    }
                }
            }
        }
    }
    Monocle::Entity::Render();
    if (this->sprite->get_CurrentAnimationID() == u"alerted")
    {
        Microsoft::Xna::Framework::Vector2 vector4 = this->Position + Microsoft::Xna::Framework::Vector2(3.f, (float)((this->facing.X < 0.f) ? -5 : -4)) * this->sprite->Scale;
        Microsoft::Xna::Framework::Vector2 to = this->lastPlayerPos + Microsoft::Xna::Framework::Vector2(0.f, -4.f);
        Microsoft::Xna::Framework::Vector2 vector5 = Calc::AngleToVector(Calc::Angle(vector4, to) + this->eyeSpin * 6.2831855f * 2.f, 1.f);
        Microsoft::Xna::Framework::Vector2 vector6 = vector4 + Microsoft::Xna::Framework::Vector2((float)System::Math::Round((double)vector5.X), (float)System::Math::Round((double)Calc::ClampedMap(vector5.Y, -1.f, 1.f, -1.f, 2.f)));
        Draw::Rect(vector6.X, vector6.Y, 1.f, 1.f, Microsoft::Xna::Framework::Color::get_Black());
    }
    this->sprite->Scale /= this->facing;
}

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
void Puffer::Update()
{
    Celeste::Actor::Update();
    this->eyeSpin = Calc::Approach(this->eyeSpin, 0.f, Engine::get_DeltaTime() * 1.5f);
    this->scale = Calc::Approach(this->scale, Microsoft::Xna::Framework::Vector2::get_One(), 1.f * Engine::get_DeltaTime());
    if (this->cannotHitTimer > 0.f)
    {
        this->cannotHitTimer -= Engine::get_DeltaTime();
    }
    if (this->state != Celeste::Puffer::States::Gone && this->cantExplodeTimer > 0.f)
    {
        this->cantExplodeTimer -= Engine::get_DeltaTime();
    }
    if (this->alertTimer > 0.f)
    {
        this->alertTimer -= Engine::get_DeltaTime();
    }
    System::SharedPtr<Player> entity = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity == nullptr)
    {
        this->playerAliveFade = Calc::Approach(this->playerAliveFade, 0.f, 1.f * Engine::get_DeltaTime());
    }
    else
    {
        this->playerAliveFade = Calc::Approach(this->playerAliveFade, 1.f, 1.f * Engine::get_DeltaTime());
        this->lastPlayerPos = entity->get_Center();
    }
    switch (this->state)
    {
        case Celeste::Puffer::States::Idle:
            {
                if (this->Position != this->lastSinePosition)
                {
                    this->anchorPosition += this->Position - this->lastSinePosition;
                }
                Microsoft::Xna::Framework::Vector2 vector = this->anchorPosition + Microsoft::Xna::Framework::Vector2(this->idleSine->get_Value() * 3.f, this->idleSine->get_ValueOverTwo() * 2.f);
                Celeste::Actor::MoveToX(vector.X, static_cast<Collision>(nullptr));
                Celeste::Actor::MoveToY(vector.Y, static_cast<Collision>(nullptr));
                this->lastSinePosition = this->Position;
                if (this->ProximityExplodeCheck())
                {
                    this->Explode();
                    this->GotoGone();
                    return;
                }
                if (this->AlertedCheck())
                {
                    this->Alert(false, true);
                }
                else if (this->sprite->get_CurrentAnimationID() == u"alerted" && this->alertTimer <= 0.f)
                {
                    Audio::Play(u"event:/new_content/game/10_farewell/puffer_shrink", this->Position);
                    this->sprite->Play(u"unalert", false, false);
                }
                {
                    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator>(Celeste::Actor::get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<PufferCollider> >()->GetEnumerator());
                    // Clearing resources under 'using' statement
                    System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
                    // ------------------------------------------
                    
                    try
                    {
                        while (enumerator->MoveNext())
                        {
                            System::SharedPtr<Component> component = enumerator->get_Current();
                            (System::ExplicitCast<Celeste::PufferCollider>(component))->Check(System::MakeSharedPtr(this));
                        }
                        return;
                    }
                    catch(...)
                    {
                        __dispose_guard_0.SetCurrentException(std::current_exception());
                    }
                }
                break;
            }
        
        case Celeste::Puffer::States::Hit:
            break;
        
        case Celeste::Puffer::States::Gone:
            {
                float num = this->goneTimer;
                this->goneTimer -= Engine::get_DeltaTime();
                if (this->goneTimer <= 0.5f)
                {
                    if (num > 0.5f && this->returnCurve.GetLengthParametric(8) > 8.f)
                    {
                        Audio::Play(u"event:/new_content/game/10_farewell/puffer_return", this->Position);
                    }
                    this->Position = this->returnCurve.GetPoint(Ease::CubeInOut(Calc::ClampedMap(this->goneTimer, 0.5f, 0.f, 0.f, 1.f)));
                }
                if (this->goneTimer <= 0.f)
                {
                    this->Visible = (this->Collidable = true);
                    this->GotoIdle();
                    return;
                }
                return;
            }
        
        default: 
            return;
        
    }
    this->lastSpeedPosition = this->Position;
    Celeste::Actor::MoveH(this->hitSpeed.X * Engine::get_DeltaTime(), this->onCollideH, nullptr);
    Celeste::Actor::MoveV(this->hitSpeed.Y * Engine::get_DeltaTime(), static_cast<Collision>(System::Delegate<void(CollisionData)>(&Puffer::OnCollideV, this)), nullptr);
    this->anchorPosition = this->Position;
    this->hitSpeed.X = Calc::Approach(this->hitSpeed.X, 0.f, 150.f * Engine::get_DeltaTime());
    this->hitSpeed = Calc::Approach(this->hitSpeed, Microsoft::Xna::Framework::Vector2::get_Zero(), 320.f * Engine::get_DeltaTime());
    if (this->ProximityExplodeCheck())
    {
        this->Explode();
        this->GotoGone();
        return;
    }
    if (Celeste::Actor::get_Top() >= (float)(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->get_Bounds().get_Bottom() + 5))
    {
        this->sprite->Play(u"hidden", false, false);
        this->GotoGone();
        return;
    }
    
    {
        auto component2_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<PufferCollider> >())->GetEnumerator();
        while (component2_enumerator->MoveNext())
        {
            auto&& component2 = component2_enumerator->get_Current();
            
            (System::ExplicitCast<Celeste::PufferCollider>(component2))->Check(System::MakeSharedPtr(this));
        }
    }
    if (this->hitSpeed == Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        Celeste::Actor::ZeroRemainderX();
        Celeste::Actor::ZeroRemainderY();
        this->GotoIdle();
        return;
    }
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

bool Puffer::HitSpring(System::SharedPtr<Spring> spring)
{
    switch (spring->Orientation)
    {
        default: 
            if (this->hitSpeed.Y >= 0.f)
            {
                this->GotoHitSpeed(224.f * -Microsoft::Xna::Framework::Vector2::get_UnitY());
                Celeste::Actor::MoveTowardsX(spring->get_CenterX(), 4.f, static_cast<Collision>(nullptr));
                this->bounceWiggler->Start();
                this->Alert(true, false);
                return true;
            }
            return false;
        
        case Celeste::Spring::Orientations::WallLeft:
            if (this->hitSpeed.X <= 60.f)
            {
                this->facing.X = 1.f;
                this->GotoHitSpeed(280.f * Microsoft::Xna::Framework::Vector2::get_UnitX());
                Celeste::Actor::MoveTowardsY(spring->get_CenterY(), 4.f, static_cast<Collision>(nullptr));
                this->bounceWiggler->Start();
                this->Alert(true, false);
                return true;
            }
            return false;
        
        case Celeste::Spring::Orientations::WallRight:
            if (this->hitSpeed.X >= -60.f)
            {
                this->facing.X = -1.f;
                this->GotoHitSpeed(280.f * -Microsoft::Xna::Framework::Vector2::get_UnitX());
                Celeste::Actor::MoveTowardsY(spring->get_CenterY(), 4.f, static_cast<Collision>(nullptr));
                this->bounceWiggler->Start();
                this->Alert(true, false);
                return true;
            }
            return false;
        
    }
}

bool Puffer::ProximityExplodeCheck()
{
    if (this->cantExplodeTimer > 0.f)
    {
        return false;
    }
    bool result = false;
    System::SharedPtr<Monocle::Collider> collider = Celeste::Actor::get_Collider();
    Celeste::Actor::set_Collider(this->detectRadius);
    System::SharedPtr<Player> player;
    if ((player = Monocle::Entity::CollideFirst<System::SharedPtr<Player> >()) != nullptr && player->get_CenterY() >= Celeste::Actor::get_Y() + collider->get_Bottom() - 4.f && !Celeste::Actor::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(this->Position, player->get_Center()))
    {
        result = true;
    }
    Celeste::Actor::set_Collider(collider);
    return result;
}

bool Puffer::AlertedCheck()
{
    System::SharedPtr<Player> entity = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    return entity != nullptr && (entity->get_Center() - Celeste::Actor::get_Center()).Length() < 60.f;
}

void Puffer::Alert(bool restart, bool playSfx)
{
    if (this->sprite->get_CurrentAnimationID() == u"idle")
    {
        if (playSfx)
        {
            Audio::Play(u"event:/new_content/game/10_farewell/puffer_expand", this->Position);
        }
        this->sprite->Play(u"alert", false, false);
        this->inflateWiggler->Start();
    }
    else if (restart && playSfx)
    {
        Audio::Play(u"event:/new_content/game/10_farewell/puffer_expand", this->Position);
    }
    this->alertTimer = 2.f;
}

void Puffer::OnPlayer(System::SharedPtr<Player> player)
{
    if (this->state != Celeste::Puffer::States::Gone && this->cantExplodeTimer <= 0.f)
    {
        if (this->cannotHitTimer <= 0.f)
        {
            if (player->get_Bottom() > this->lastSpeedPosition.Y + 3.f)
            {
                this->Explode();
                this->GotoGone();
            }
            else
            {
                player->Bounce(Celeste::Actor::get_Top());
                this->GotoHit(player->get_Center());
                Celeste::Actor::MoveToX(this->anchorPosition.X, static_cast<Collision>(nullptr));
                this->idleSine->Reset();
                this->anchorPosition = (this->lastSinePosition = this->Position);
                this->eyeSpin = 1.f;
            }
        }
        this->cannotHitTimer = 0.1f;
    }
}

Puffer::~Puffer()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Puffer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Actor::GetSharedMembers(result);
    
    result.Add("Celeste::Puffer::sprite", this->sprite);
    result.Add("Celeste::Puffer::state", this->state);
    result.Add("Celeste::Puffer::startPosition", this->startPosition);
    result.Add("Celeste::Puffer::anchorPosition", this->anchorPosition);
    result.Add("Celeste::Puffer::lastSpeedPosition", this->lastSpeedPosition);
    result.Add("Celeste::Puffer::lastSinePosition", this->lastSinePosition);
    result.Add("Celeste::Puffer::pushRadius", this->pushRadius);
    result.Add("Celeste::Puffer::breakWallsRadius", this->breakWallsRadius);
    result.Add("Celeste::Puffer::detectRadius", this->detectRadius);
    result.Add("Celeste::Puffer::idleSine", this->idleSine);
    result.Add("Celeste::Puffer::hitSpeed", this->hitSpeed);
    result.Add("Celeste::Puffer::onCollideV", this->onCollideV);
    result.Add("Celeste::Puffer::onCollideH", this->onCollideH);
    result.Add("Celeste::Puffer::bounceWiggler", this->bounceWiggler);
    result.Add("Celeste::Puffer::inflateWiggler", this->inflateWiggler);
    result.Add("Celeste::Puffer::scale", this->scale);
    result.Add("Celeste::Puffer::returnCurve", this->returnCurve);
    result.Add("Celeste::Puffer::lastPlayerPos", this->lastPlayerPos);
    result.Add("Celeste::Puffer::facing", this->facing);
}
#endif

} // namespace Celeste
