#include "Glider.h"

#include <system/scope_guard.h>
#include <system/math.h>
#include <system/func.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>

#include "WindMover.h"
#include "Tags.h"
#include "Spring.h"
#include "SoundSource.h"
#include "Solid.h"
#include "SeekerBarrier.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/Wiggler.h"
#include "Monocle/VirtualIntegerAxis.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SineWave.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "Language.h"
#include "Input.h"
#include "Holdable.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Dialog.h"
#include "DashSwitch.h"
#include "DashCollisionResults.h"
#include "BirdTutorialGui.h"
#include "Audio.h"

namespace Celeste
{
using DashCollision = System::MulticastDelegate<Celeste::DashCollisionResults(System::SharedPtr<Celeste::Player>, Microsoft::Xna::Framework::Vector2)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(233544886u, ::Celeste::Glider, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> Glider::P_Glide;
System::SharedPtr<Monocle::ParticleType> Glider::P_GlideUp;
System::SharedPtr<Monocle::ParticleType> Glider::P_Platform;
System::SharedPtr<Monocle::ParticleType> Glider::P_Glow;
System::SharedPtr<Monocle::ParticleType> Glider::P_Expand;
const float Glider::HighFrictionTime = 0.5f;

Glider::Glider(Microsoft::Xna::Framework::Vector2 position, bool bubble, bool tutorial) : Actor(position)
    , noGravityTimer(0), highFrictionTimer(0), bubble(false), tutorial(false), destroyed(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->bubble = bubble;
    this->tutorial = tutorial;
    this->startPos = this->Position;
    Celeste::Actor::set_Collider(System::MakeObject<Hitbox>(8.f, 10.f, -4.f, -10.f));
    this->onCollideH = System::Delegate<void(CollisionData)>(&Glider::OnCollideH, this);
    this->onCollideV = System::Delegate<void(CollisionData)>(&Glider::OnCollideV, this);
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"glider"));
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.25f, 4.f, static_cast<System::Action<float>>(nullptr), false, false));
    Celeste::Actor::set_Depth(-5);
    Monocle::Entity::Add(this->Hold = System::MakeObject<Holdable>(0.3f));
    this->Hold->PickupCollider = System::MakeObject<Hitbox>(20.f, 22.f, -10.f, -16.f);
    this->Hold->SlowFall = true;
    this->Hold->SlowRun = false;
    this->Hold->OnPickup = System::Delegate<void()>(&Glider::OnPickup, this);
    this->Hold->OnRelease = System::Delegate<void(Microsoft::Xna::Framework::Vector2)>(&Glider::OnRelease, this);
    auto self = System::SharedPtr<Glider>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    this->Hold->SpeedGetter = System::Func<Microsoft::Xna::Framework::Vector2>((static_cast<std::function<Microsoft::Xna::Framework::Vector2()>>([self]() -> Microsoft::Xna::Framework::Vector2
    {
        return self->Speed;
    }))).template AddHeldVariable<System::Func<Microsoft::Xna::Framework::Vector2>>("self", self);
    this->Hold->OnHitSpring = System::Delegate<bool(System::SharedPtr<Spring>)>(&Glider::HitSpring, this);
    this->platformSine = System::MakeObject<SineWave>(0.3f, 0.f);
    Monocle::Entity::Add(this->platformSine);
    this->fallingSfx = System::MakeObject<SoundSource>();
    Monocle::Entity::Add(this->fallingSfx);
    Monocle::Entity::Add(System::MakeObject<WindMover>(static_cast<System::Action<Microsoft::Xna::Framework::Vector2>>(System::Delegate<void(Microsoft::Xna::Framework::Vector2)>(&Glider::WindMode, this))));
}

Glider::Glider(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 offset)
    : Glider(e->Position + offset, e->Bool(u"bubble", false), e->Bool(u"tutorial", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void Glider::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    if (this->tutorial)
    {
        this->tutorialGui = System::MakeObject<BirdTutorialGui>(System::MakeSharedPtr(this), Microsoft::Xna::Framework::Vector2(0.f, -24.f), System::ExplicitCast<System::Object>(Dialog::Clean(u"tutorial_carry", nullptr)), System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(Dialog::Clean(u"tutorial_hold", nullptr)), System::ExplicitCast<System::Object>(Celeste::BirdTutorialGui::ButtonPrompt::Grab)}));
        this->tutorialGui->Open = true;
        Celeste::Actor::get_Scene()->Add(this->tutorialGui);
    }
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
void Glider::Update()
{
    if (Celeste::Actor::get_Scene()->OnInterval(0.05f))
    {
        this->level->Particles->Emit(Glider::P_Glow, 1, Celeste::Actor::get_Center() + Microsoft::Xna::Framework::Vector2::get_UnitY() * -9.f, Microsoft::Xna::Framework::Vector2(10.f, 4.f));
    }
    float target;
    if (this->Hold->get_IsHeld())
    {
        if (this->Hold->get_Holder()->OnGround(1))
        {
            target = Calc::ClampedMap(this->Hold->get_Holder()->Speed.X, -300.f, 300.f, 0.6981317f, -0.6981317f);
        }
        else
        {
            target = Calc::ClampedMap(this->Hold->get_Holder()->Speed.X, -300.f, 300.f, 1.0471976f, -1.0471976f);
        }
    }
    else
    {
        target = 0.f;
    }
    this->sprite->Rotation = Calc::Approach(this->sprite->Rotation, target, 3.1415927f * Engine::get_DeltaTime());
    if (this->Hold->get_IsHeld() && !this->Hold->get_Holder()->OnGround(1) && (this->sprite->get_CurrentAnimationID() == u"fall" || this->sprite->get_CurrentAnimationID() == u"fallLoop"))
    {
        if (!this->fallingSfx->get_Playing())
        {
            Audio::Play(u"event:/new_content/game/10_farewell/glider_engage", this->Position);
            this->fallingSfx->Play(u"event:/new_content/game/10_farewell/glider_movement", nullptr, 0.f);
        }
        Microsoft::Xna::Framework::Vector2 speed = this->Hold->get_Holder()->Speed;
        Microsoft::Xna::Framework::Vector2 vector(speed.X * 0.5f, (speed.Y < 0.f) ? (speed.Y * 2.f) : speed.Y);
        float value = Calc::Map(vector.Length(), 0.f, 120.f, 0.f, 0.7f);
        this->fallingSfx->Param(u"glider_speed", value);
    }
    else
    {
        this->fallingSfx->Stop(true);
    }
    Celeste::Actor::Update();
    if (!this->destroyed)
    {
        {
            System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator>(Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<SeekerBarrier> >()->GetEnumerator());
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
            // ------------------------------------------
            
            try
            {
                while (enumerator->MoveNext())
                {
                    System::SharedPtr<Entity> entity = enumerator->get_Current();
                    System::SharedPtr<SeekerBarrier> seekerBarrier = System::ExplicitCast<Celeste::SeekerBarrier>(entity);
                    seekerBarrier->Collidable = true;
                    bool flag = Monocle::Entity::CollideCheck(seekerBarrier);
                    seekerBarrier->Collidable = false;
                    if (flag)
                    {
                        this->destroyed = true;
                        this->Collidable = false;
                        if (this->Hold->get_IsHeld())
                        {
                            Microsoft::Xna::Framework::Vector2 speed2 = this->Hold->get_Holder()->Speed;
                            this->Hold->get_Holder()->Drop();
                            this->Speed = speed2 * 0.333f;
                            Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
                        }
                        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->DestroyAnimationRoutine(), true));
                        return;
                    }
                }
                goto IL_313;
            }
            catch(...)
            {
                __dispose_guard_0.SetCurrentException(std::current_exception());
            }
        }
        goto IL_2F1;
        IL_313:
        if (this->Hold->get_IsHeld())
        {
            this->prevLiftSpeed = Microsoft::Xna::Framework::Vector2::get_Zero();
        }
        else if (!this->bubble)
        {
            if (this->highFrictionTimer > 0.f)
            {
                this->highFrictionTimer -= Engine::get_DeltaTime();
            }
            if (Celeste::Actor::OnGround(1))
            {
                float target2;
                if (!Celeste::Actor::OnGround(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * 3.f, 1))
                {
                    target2 = 20.f;
                }
                else if (!Celeste::Actor::OnGround(this->Position - Microsoft::Xna::Framework::Vector2::get_UnitX() * 3.f, 1))
                {
                    target2 = -20.f;
                }
                else
                {
                    target2 = 0.f;
                }
                this->Speed.X = Calc::Approach(this->Speed.X, target2, 800.f * Engine::get_DeltaTime());
                Microsoft::Xna::Framework::Vector2 liftSpeed = Celeste::Actor::get_LiftSpeed();
                if (liftSpeed == Microsoft::Xna::Framework::Vector2::get_Zero() && this->prevLiftSpeed != Microsoft::Xna::Framework::Vector2::get_Zero())
                {
                    this->Speed = this->prevLiftSpeed;
                    this->prevLiftSpeed = Microsoft::Xna::Framework::Vector2::get_Zero();
                    this->Speed.Y = System::Math::Min(this->Speed.Y * 0.6f, 0.f);
                    if (this->Speed.X != 0.f && this->Speed.Y == 0.f)
                    {
                        this->Speed.Y = -60.f;
                    }
                    if (this->Speed.Y < 0.f)
                    {
                        this->noGravityTimer = 0.15f;
                    }
                }
                else
                {
                    this->prevLiftSpeed = liftSpeed;
                    if (liftSpeed.Y < 0.f && this->Speed.Y < 0.f)
                    {
                        this->Speed.Y = 0.f;
                    }
                }
            }
            else if (this->Hold->get_ShouldHaveGravity())
            {
                float num = 200.f;
                if (this->Speed.Y >= -30.f)
                {
                    num *= 0.5f;
                }
                float num2;
                if (this->Speed.Y < 0.f)
                {
                    num2 = 40.f;
                }
                else if (this->highFrictionTimer <= 0.f)
                {
                    num2 = 40.f;
                }
                else
                {
                    num2 = 10.f;
                }
                this->Speed.X = Calc::Approach(this->Speed.X, 0.f, num2 * Engine::get_DeltaTime());
                if (this->noGravityTimer > 0.f)
                {
                    this->noGravityTimer -= Engine::get_DeltaTime();
                }
                else if (this->level->Wind->Y < 0.f)
                {
                    this->Speed.Y = Calc::Approach(this->Speed.Y, 0.f, num * Engine::get_DeltaTime());
                }
                else
                {
                    this->Speed.Y = Calc::Approach(this->Speed.Y, 30.f, num * Engine::get_DeltaTime());
                }
            }
            Celeste::Actor::MoveH(this->Speed.X * Engine::get_DeltaTime(), this->onCollideH, nullptr);
            Celeste::Actor::MoveV(this->Speed.Y * Engine::get_DeltaTime(), this->onCollideV, nullptr);
            if (Celeste::Actor::get_Left() < (float)this->level->get_Bounds().get_Left())
            {
                Celeste::Actor::set_Left((float)this->level->get_Bounds().get_Left());
                this->OnCollideH([&]{ auto tmp_0 = CollisionData(); tmp_0.Direction = -Microsoft::Xna::Framework::Vector2::get_UnitX(); return tmp_0; }());
            }
            else if (Celeste::Actor::get_Right() > (float)this->level->get_Bounds().get_Right())
            {
                Celeste::Actor::set_Right((float)this->level->get_Bounds().get_Right());
                this->OnCollideH([&]{ auto tmp_1 = CollisionData(); tmp_1.Direction = Microsoft::Xna::Framework::Vector2::get_UnitX(); return tmp_1; }());
            }
            if (Celeste::Actor::get_Top() < (float)this->level->get_Bounds().get_Top())
            {
                Celeste::Actor::set_Top((float)this->level->get_Bounds().get_Top());
                this->OnCollideV([&]{ auto tmp_2 = CollisionData(); tmp_2.Direction = -Microsoft::Xna::Framework::Vector2::get_UnitY(); return tmp_2; }());
            }
            else if (Celeste::Actor::get_Top() > (float)(this->level->get_Bounds().get_Bottom() + 16))
            {
                Monocle::Entity::RemoveSelf();
                return;
            }
            this->Hold->CheckAgainstColliders();
        }
        else
        {
            this->Position = this->startPos + Microsoft::Xna::Framework::Vector2::get_UnitY() * this->platformSine->get_Value() * 1.f;
        }
        Microsoft::Xna::Framework::Vector2 one = Microsoft::Xna::Framework::Vector2::get_One();
        if (!this->Hold->get_IsHeld())
        {
            if (this->level->Wind->Y < 0.f)
            {
                this->PlayOpen();
            }
            else
            {
                this->sprite->Play(u"idle", false, false);
            }
        }
        else if (this->Hold->get_Holder()->Speed.Y > 20.f || this->level->Wind->Y < 0.f)
        {
            if (this->level->OnInterval(0.04f))
            {
                if (this->level->Wind->Y < 0.f)
                {
                    this->level->ParticlesBG->Emit(Glider::P_GlideUp, 1, this->Position - Microsoft::Xna::Framework::Vector2::get_UnitY() * 20.f, Microsoft::Xna::Framework::Vector2(6.f, 4.f));
                }
                else
                {
                    this->level->ParticlesBG->Emit(Glider::P_Glide, 1, this->Position - Microsoft::Xna::Framework::Vector2::get_UnitY() * 10.f, Microsoft::Xna::Framework::Vector2(6.f, 4.f));
                }
            }
            this->PlayOpen();
            if (Input::GliderMoveY->Value > 0)
            {
                one.X = 0.7f;
                one.Y = 1.4f;
            }
            else if (Input::GliderMoveY->Value < 0)
            {
                one.X = 1.2f;
                one.Y = 0.8f;
            }
            Input::Rumble(Celeste::RumbleStrength::Climb, Celeste::RumbleLength::Short);
        }
        else
        {
            this->sprite->Play(u"held", false, false);
        }
        this->sprite->Scale.Y = Calc::Approach(this->sprite->Scale.Y, one.Y, Engine::get_DeltaTime() * 2.f);
        this->sprite->Scale.X = Calc::Approach(this->sprite->Scale.X, (float)System::Math::Sign(this->sprite->Scale.X) * one.X, Engine::get_DeltaTime() * 2.f);
        if (this->tutorialGui != nullptr)
        {
            this->tutorialGui->Open = (this->tutorial && !this->Hold->get_IsHeld() && (Celeste::Actor::OnGround(4) || this->bubble));
        }
        return;
    }
    IL_2F1:
    this->Position += this->Speed * Engine::get_DeltaTime();
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void Glider::PlayOpen()
{
    if (this->sprite->get_CurrentAnimationID() != u"fall" && this->sprite->get_CurrentAnimationID() != u"fallLoop")
    {
        this->sprite->Play(u"fall", false, false);
        this->sprite->Scale = Microsoft::Xna::Framework::Vector2(1.5f, 0.6f);
        this->level->Particles->Emit(Glider::P_Expand, 16, Celeste::Actor::get_Center() + Calc::Rotate((Microsoft::Xna::Framework::Vector2::get_UnitY() * -12.f), this->sprite->Rotation), Microsoft::Xna::Framework::Vector2(8.f, 3.f), -1.5707964f + this->sprite->Rotation);
        if (this->Hold->get_IsHeld())
        {
            Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Short);
        }
    }
}

void Glider::Render()
{
    if (!this->destroyed)
    {
        this->sprite->DrawSimpleOutline();
    }
    Monocle::Entity::Render();
    if (this->bubble)
    {
        for (int32_t i = 0; i < 24; i++)
        {
            Draw::Point(this->Position + this->PlatformAdd(i), this->PlatformColor(i));
        }
    }
}

void Glider::WindMode(Microsoft::Xna::Framework::Vector2 wind)
{
    if (!this->Hold->get_IsHeld())
    {
        if (wind.X != 0.f)
        {
            Celeste::Actor::MoveH(wind.X * 0.5f, static_cast<Collision>(nullptr), nullptr);
        }
        if (wind.Y != 0.f)
        {
            Celeste::Actor::MoveV(wind.Y, static_cast<Collision>(nullptr), nullptr);
        }
    }
}

Microsoft::Xna::Framework::Vector2 Glider::PlatformAdd(int32_t num)
{
    return Microsoft::Xna::Framework::Vector2((float)(-12 + num), (float)(-5 + (int32_t)System::Math::Round(System::Math::Sin((double)(Celeste::Actor::get_Scene()->TimeActive + (float)num * 0.2f)) * 1.7999999523162842)));
}

Microsoft::Xna::Framework::Color Glider::PlatformColor(int32_t num)
{
    if (num <= 1 || num >= 22)
    {
        return Microsoft::Xna::Framework::Color::get_White() * 0.4f;
    }
    return Microsoft::Xna::Framework::Color::get_White() * 0.8f;
}

void Glider::OnCollideH(CollisionData data)
{
    if (System::ObjectExt::Is<DashSwitch>(data.Hit))
    {
        (System::AsCast<Celeste::DashSwitch>(data.Hit))->OnDashCollide(nullptr, Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)System::Math::Sign(this->Speed.X));
    }
    if (this->Speed.X < 0.f)
    {
        Audio::Play(u"event:/new_content/game/10_farewell/glider_wallbounce_left", this->Position);
    }
    else
    {
        Audio::Play(u"event:/new_content/game/10_farewell/glider_wallbounce_right", this->Position);
    }
    this->Speed.X = this->Speed.X * -1.f;
    this->sprite->Scale = Microsoft::Xna::Framework::Vector2(0.8f, 1.2f);
}

void Glider::OnCollideV(CollisionData data)
{
    if (System::Math::Abs(this->Speed.Y) > 8.f)
    {
        this->sprite->Scale = Microsoft::Xna::Framework::Vector2(1.2f, 0.8f);
        Audio::Play(u"event:/new_content/game/10_farewell/glider_land", this->Position);
    }
    if (this->Speed.Y < 0.f)
    {
        this->Speed.Y = this->Speed.Y * -0.5f;
        return;
    }
    this->Speed.Y = 0.f;
}

void Glider::OnPickup()
{
    if (this->bubble)
    {
        for (int32_t i = 0; i < 24; i++)
        {
            this->level->Particles->Emit(Glider::P_Platform, this->Position + this->PlatformAdd(i), this->PlatformColor(i));
        }
    }
    this->AllowPushing = false;
    this->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    Monocle::Entity::AddTag(BitTag::to_Int32(Tags::Persistent));
    this->highFrictionTimer = 0.5f;
    this->bubble = false;
    this->wiggler->Start();
    this->tutorial = false;
}

void Glider::OnRelease(Microsoft::Xna::Framework::Vector2 force)
{
    if (force.X == 0.f)
    {
        Audio::Play(u"event:/new_content/char/madeline/glider_drop", this->Position);
    }
    this->AllowPushing = true;
    Monocle::Entity::RemoveTag(BitTag::to_Int32(Tags::Persistent));
    force.Y *= 0.5f;
    if (force.X != 0.f && force.Y == 0.f)
    {
        force.Y = -0.4f;
    }
    this->Speed = force * 100.f;
    this->wiggler->Start();
}

void Glider::OnSquish(CollisionData data)
{
    if (!Celeste::Actor::TrySquishWiggle(data, 3, 3))
    {
        Monocle::Entity::RemoveSelf();
    }
}

bool Glider::HitSpring(System::SharedPtr<Spring> spring)
{
    if (!this->Hold->get_IsHeld())
    {
        if (spring->Orientation == Celeste::Spring::Orientations::Floor && this->Speed.Y >= 0.f)
        {
            this->Speed.X = this->Speed.X * 0.5f;
            this->Speed.Y = -160.f;
            this->noGravityTimer = 0.15f;
            this->wiggler->Start();
            return true;
        }
        if (spring->Orientation == Celeste::Spring::Orientations::WallLeft && this->Speed.X <= 0.f)
        {
            Celeste::Actor::MoveTowardsY(spring->get_CenterY() + 5.f, 4.f, static_cast<Collision>(nullptr));
            this->Speed.X = 160.f;
            this->Speed.Y = -80.f;
            this->noGravityTimer = 0.1f;
            this->wiggler->Start();
            return true;
        }
        if (spring->Orientation == Celeste::Spring::Orientations::WallRight && this->Speed.X >= 0.f)
        {
            Celeste::Actor::MoveTowardsY(spring->get_CenterY() + 5.f, 4.f, static_cast<Collision>(nullptr));
            this->Speed.X = -160.f;
            this->Speed.Y = -80.f;
            this->noGravityTimer = 0.1f;
            this->wiggler->Start();
            return true;
        }
    }
    return false;
}

System::SharedPtr<System::Collections::IEnumerator> Glider::DestroyAnimationRoutine()
{
    Audio::Play(u"event:/new_content/game/10_farewell/glider_emancipate", this->Position);
    this->sprite->Play(u"death", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

Glider::~Glider()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Glider::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Actor::GetSharedMembers(result);
    
    result.Add("Celeste::Glider::Speed", this->Speed);
    result.Add("Celeste::Glider::Hold", this->Hold);
    result.Add("Celeste::Glider::level", this->level);
    result.Add("Celeste::Glider::onCollideH", this->onCollideH);
    result.Add("Celeste::Glider::onCollideV", this->onCollideV);
    result.Add("Celeste::Glider::prevLiftSpeed", this->prevLiftSpeed);
    result.Add("Celeste::Glider::startPos", this->startPos);
    result.Add("Celeste::Glider::sprite", this->sprite);
    result.Add("Celeste::Glider::wiggler", this->wiggler);
    result.Add("Celeste::Glider::platformSine", this->platformSine);
    result.Add("Celeste::Glider::fallingSfx", this->fallingSfx);
    result.Add("Celeste::Glider::tutorialGui", this->tutorialGui);
}
#endif

} // namespace Celeste
