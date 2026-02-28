#include "PlayerSeeker.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "VertexLight.h"
#include "TrailManager.h"
#include "TempleCrackedBlock.h"
#include "Solid.h"
#include "SeekerBarrier.h"
#include "Seeker.h"
#include "SaveData.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerSprite.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/VirtualJoystick.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Tween.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Shaker.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "MirrorReflection.h"
#include "Level.h"
#include "Leader.h"
#include "Input.h"
#include "Glitch.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "EntityData.h"
#include "Distort.h"
#include "CollisionData.h"
#include "Celeste.h"
#include "Audio.h"
#include "Assists.h"

namespace Celeste
{
using Collision = System::MulticastDelegate<void(Celeste::CollisionData)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2995833583u, ::Celeste::PlayerSeeker, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Vector2 PlayerSeeker::get_CameraTarget()
{
    Microsoft::Xna::Framework::Rectangle bounds = (System::AsCast<Celeste::Level>(Celeste::Actor::get_Scene()))->get_Bounds();
    return Calc::Clamp((this->Position + Microsoft::Xna::Framework::Vector2(-160.f, -90.f)), (float)bounds.get_Left(), (float)bounds.get_Top(), (float)(bounds.get_Right() - 320), (float)(bounds.get_Bottom() - 180));
}

void PlayerSeeker::_anonymous_method_0(System::SharedPtr<PlayerSeeker> self, System::String a)
{
    if (a == u"flipMouth" || a == u"flipEyes")
    {
        this->facing = (Facings)-this->facing;
    }
}

PlayerSeeker::PlayerSeeker(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Actor(data->Position + offset), facing(((Celeste::Facings)0)), enabled(false), dashTimer(0), trailTimerA(0)
    , trailTimerB(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"seeker"));
    this->sprite->Play(u"statue", false, false);
    this->sprite->OnLastFrame = std::bind(&PlayerSeeker::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Celeste::Actor::set_Collider(System::MakeObject<Hitbox>(10.f, 10.f, -5.f, -5.f));
    Monocle::Entity::Add(System::MakeObject<MirrorReflection>());
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&PlayerSeeker::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_White(), 1.f, 32, 64));
    this->facing = Celeste::Facings::Right;
    Monocle::Entity::Add(this->shaker = System::MakeObject<Shaker>(false, static_cast<System::Action<Microsoft::Xna::Framework::Vector2>>(nullptr)));
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->IntroSequence(), true));
}

void PlayerSeeker::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(scene);
    level->Session->ColorGrade = u"templevoid";
    level->ScreenPadding = 32.f;
    level->CanRetry = false;
}

System::SharedPtr<System::Collections::IEnumerator> PlayerSeeker::IntroSequence()
{
    System::Details::LambdaCaptureHolder<System::SharedPtr<Level>> _lch_level = System::AsCast<Celeste::Level>(Celeste::Actor::get_Scene());
    System::SharedPtr<Level> &level = _lch_level.GetCapture();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    Glitch::Value = 0.05f;
    System::SharedPtr<Player> entity = level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        entity->StartTempleMirrorVoidSleep();
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 3f;
    
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_from = level->Camera->Position;
    Microsoft::Xna::Framework::Vector2 &from = _lch_from.GetCapture();
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::SineInOut, 2.f, true);
    auto self = System::SharedPtr<PlayerSeeker>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> f)>>([_lch_level, &level, _lch_from, &from, self](System::SharedPtr<Tween> f) -> void
    {
        Microsoft::Xna::Framework::Vector2 cameraTarget = self->get_CameraTarget();
        level->Camera->Position = from + (cameraTarget - from) * f->get_Eased();
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("level", level).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("from", from).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    Monocle::Entity::Add(tween);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    this->shaker->ShakeFor(0.5f, false);
    this->BreakOutParticles();
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Long);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->shaker->ShakeFor(0.5f, false);
    this->BreakOutParticles();
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Long);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->BreakOutParticles();
    Audio::Play(u"event:/game/05_mirror_temple/seeker_statue_break", this->Position);
    this->shaker->ShakeFor(1.f, false);
    this->sprite->Play(u"hatch", false, false);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::FullSecond);
    this->enabled = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    this->BreakOutParticles();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.7f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void PlayerSeeker::BreakOutParticles()
{
    System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    for (float num = 0.f; num < 6.2831855f; num += 0.17453292f)
    {
        Microsoft::Xna::Framework::Vector2 position = Celeste::Actor::get_Center() + Calc::AngleToVector(num + Calc::Range(Calc::Random, -0.034906585f, 0.034906585f), (float)Calc::Range(Calc::Random, 12, 20));
        level->Particles->Emit(Seeker::P_BreakOut, position, num);
    }
}

void PlayerSeeker::OnPlayer(System::SharedPtr<Player> player)
{
    if (!player->get_Dead())
    {
        Leader::StoreStrawberries(player->Leader);
        System::SharedPtr<PlayerDeadBody> playerDeadBody = player->Die(Calc::SafeNormalize((player->Position - this->Position)), true, false);
        playerDeadBody->DeathAction = System::Action<>(std::bind(&Celeste::PlayerSeeker::End, System::WeakPtr<PlayerSeeker>(this)));
        playerDeadBody->ActionDelay = 0.3f;
        Engine::TimeRate = 0.25f;
    }
}

void PlayerSeeker::End()
{
    System::Details::LambdaCaptureHolder<System::SharedPtr<Level>> _lch_level = System::AsCast<Celeste::Level>(Celeste::Actor::get_Scene());
    System::SharedPtr<Level> &level = _lch_level.GetCapture();
    level->OnEndOfFrame.connect(static_cast<std::function<void()>>([_lch_level, &level]() -> void
    {
        Glitch::Value = 0.f;
        Distort::set_Anxiety(0.f);
        Engine::TimeRate = 1.f;
        level->Session->ColorGrade.reset();
        level->UnloadLevel();
        level->CanRetry = true;
        level->Session->Level = u"c-00";
        level->Session->RespawnPoint = System::Nullable<Microsoft::Xna::Framework::Vector2>(level->GetSpawnPoint(Microsoft::Xna::Framework::Vector2((float)level->get_Bounds().get_Left(), (float)level->get_Bounds().get_Top())));
        level->LoadLevel(Celeste::Player::IntroTypes::WakeUp, false);
        Leader::RestoreStrawberries(level->get_Tracker()->GetEntity<System::SharedPtr<Player> >()->Leader);
    }));
}

void PlayerSeeker::Update()
{
    
    {
        auto entity_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<SeekerBarrier> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            entity->Collidable = true;
        }
    }
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Celeste::Actor::get_Scene());
    Celeste::Actor::Update();
    this->sprite->Scale.X = Calc::Approach(this->sprite->Scale.X, 1.f, 2.f * Engine::get_DeltaTime());
    this->sprite->Scale.Y = Calc::Approach(this->sprite->Scale.Y, 1.f, 2.f * Engine::get_DeltaTime());
    if (this->enabled && this->sprite->get_CurrentAnimationID() != u"hatch")
    {
        if (this->dashTimer > 0.f)
        {
            this->speed = Calc::Approach(this->speed, Microsoft::Xna::Framework::Vector2::get_Zero(), 800.f * Engine::get_DeltaTime());
            this->dashTimer -= Engine::get_DeltaTime();
            if (this->dashTimer <= 0.f)
            {
                this->sprite->Play(u"spotted", false, false);
            }
            if (this->trailTimerA > 0.f)
            {
                this->trailTimerA -= Engine::get_DeltaTime();
                if (this->trailTimerA <= 0.f)
                {
                    this->CreateTrail();
                }
            }
            if (this->trailTimerB > 0.f)
            {
                this->trailTimerB -= Engine::get_DeltaTime();
                if (this->trailTimerB <= 0.f)
                {
                    this->CreateTrail();
                }
            }
            if (Celeste::Actor::get_Scene()->OnInterval(0.04f))
            {
                Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize(this->speed);
                Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(Seeker::P_Attack, 2, this->Position + vector * 4.f, Microsoft::Xna::Framework::Vector2::get_One() * 4.f, Calc::Angle(vector));
            }
        }
        else
        {
            Microsoft::Xna::Framework::Vector2 vector2 = Calc::SafeNormalize(Input::Aim->get_Value());
            this->speed += vector2 * 600.f * Engine::get_DeltaTime();
            float num = this->speed.Length();
            if (num > 120.f)
            {
                num = Calc::Approach(num, 120.f, Engine::get_DeltaTime() * 700.f);
                this->speed = Calc::SafeNormalize(this->speed, num);
            }
            if (vector2.Y == 0.f)
            {
                this->speed.Y = Calc::Approach(this->speed.Y, 0.f, 400.f * Engine::get_DeltaTime());
            }
            if (vector2.X == 0.f)
            {
                this->speed.X = Calc::Approach(this->speed.X, 0.f, 400.f * Engine::get_DeltaTime());
            }
            if (vector2.Length() > 0.f && this->sprite->get_CurrentAnimationID() == u"idle")
            {
                level->Displacement->AddBurst(this->Position, 0.5f, 8.f, 32.f, 1.f, nullptr, nullptr);
                this->sprite->Play(u"spotted", false, false);
                Audio::Play(u"event:/game/05_mirror_temple/seeker_playercontrolstart");
            }
            int32_t num2 = System::Math::Sign((int32_t)this->facing);
            int32_t num3 = System::Math::Sign(this->speed.X);
            if (num3 != 0 && num2 != num3 && System::Math::Sign(Input::Aim->get_Value().X) == System::Math::Sign(this->speed.X) && System::Math::Abs(this->speed.X) > 20.f && this->sprite->get_CurrentAnimationID() != u"flipMouth" && this->sprite->get_CurrentAnimationID() != u"flipEyes")
            {
                this->sprite->Play(u"flipMouth", false, false);
            }
            if (Input::Dash->get_Pressed())
            {
                this->Dash(Calc::EightWayNormal(Input::Aim->get_Value()));
            }
        }
        Celeste::Actor::MoveH(this->speed.X * Engine::get_DeltaTime(), static_cast<Collision>(System::Delegate<void(CollisionData)>(&PlayerSeeker::OnCollide, this)), nullptr);
        Celeste::Actor::MoveV(this->speed.Y * Engine::get_DeltaTime(), static_cast<Collision>(System::Delegate<void(CollisionData)>(&PlayerSeeker::OnCollide, this)), nullptr);
        this->Position = Calc::Clamp(this->Position, (float)level->get_Bounds().X, (float)level->get_Bounds().Y, (float)level->get_Bounds().get_Right(), (float)level->get_Bounds().get_Bottom());
        System::SharedPtr<Player> entity2 = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity2 != nullptr)
        {
            float num4 = (this->Position - entity2->Position).Length();
            if (num4 < 200.f && entity2->Sprite->get_CurrentAnimationID() == u"asleep")
            {
                entity2->Sprite->Rate = 2.f;
                entity2->Sprite->Play(u"wakeUp", false, false);
            }
            else if (num4 < 100.f && entity2->Sprite->get_CurrentAnimationID() != u"wakeUp")
            {
                entity2->Sprite->Rate = 1.f;
                entity2->Sprite->Play(u"runFast", false, false);
                entity2->Facing = ((Celeste::Actor::get_X() > entity2->get_X()) ? Celeste::Facings::Left : Celeste::Facings::Right);
            }
            if (num4 < 50.f && this->dashTimer <= 0.f)
            {
                this->Dash(Calc::SafeNormalize((entity2->get_Center() - Celeste::Actor::get_Center())));
            }
            Engine::TimeRate = Calc::ClampedMap(num4, 60.f, 220.f, 0.5f, 1.f);
            System::SharedPtr<Camera> camera = level->Camera;
            Microsoft::Xna::Framework::Vector2 cameraTarget = this->get_CameraTarget();
            System::setter_add_wrap(static_cast<Camera*>(camera.GetPointer()), &Camera::get_Position, &Camera::set_Position, (cameraTarget - camera->get_Position()) * (1.f - (float)System::Math::Pow(0.009999999776482582, (double)Engine::get_DeltaTime())));
            Distort::set_Anxiety(Calc::ClampedMap(num4, 0.f, 200.f, 0.25f, 0.f) + Calc::NextFloat(Calc::Random, 0.05f));
            Distort::set_AnxietyOrigin((Microsoft::Xna::Framework::Vector2(entity2->get_X(), level->Camera->Top) - level->Camera->Position) / Microsoft::Xna::Framework::Vector2(320.f, 180.f));
        }
        else
        {
            Engine::TimeRate = Calc::Approach(Engine::TimeRate, 1.f, 1.f * Engine::get_DeltaTime());
        }
    }
    
    {
        auto entity3_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<SeekerBarrier> >())->GetEnumerator();
        while (entity3_enumerator->MoveNext())
        {
            auto&& entity3 = entity3_enumerator->get_Current();
            
            entity3->Collidable = false;
        }
    }
}

void PlayerSeeker::CreateTrail()
{
    Microsoft::Xna::Framework::Vector2 scale = this->sprite->Scale;
    System::SharedPtr<Sprite> sprite = this->sprite;
    sprite->Scale.X = sprite->Scale.X * (float)this->facing;
    TrailManager::Add(System::MakeSharedPtr(this), Seeker::TrailColor, 1.f, false, false);
    this->sprite->Scale = scale;
}

void PlayerSeeker::OnCollide(CollisionData data)
{
    if (this->dashTimer <= 0.f)
    {
        if (data.Direction.X != 0.f)
        {
            this->speed.X = 0.f;
        }
        if (data.Direction.Y != 0.f)
        {
            this->speed.Y = 0.f;
            return;
        }
    }
    else
    {
        float direction;
        Microsoft::Xna::Framework::Vector2 position;
        Microsoft::Xna::Framework::Vector2 positionRange;
        if (data.Direction.X > 0.f)
        {
            direction = 3.1415927f;
            position = Microsoft::Xna::Framework::Vector2(Celeste::Actor::get_Right(), Celeste::Actor::get_Y());
            positionRange = Microsoft::Xna::Framework::Vector2::get_UnitY() * 4.f;
        }
        else if (data.Direction.X < 0.f)
        {
            direction = 0.f;
            position = Microsoft::Xna::Framework::Vector2(Celeste::Actor::get_Left(), Celeste::Actor::get_Y());
            positionRange = Microsoft::Xna::Framework::Vector2::get_UnitY() * 4.f;
        }
        else if (data.Direction.Y > 0.f)
        {
            direction = -1.5707964f;
            position = Microsoft::Xna::Framework::Vector2(Celeste::Actor::get_X(), Celeste::Actor::get_Bottom());
            positionRange = Microsoft::Xna::Framework::Vector2::get_UnitX() * 4.f;
        }
        else
        {
            direction = 1.5707964f;
            position = Microsoft::Xna::Framework::Vector2(Celeste::Actor::get_X(), Celeste::Actor::get_Top());
            positionRange = Microsoft::Xna::Framework::Vector2::get_UnitX() * 4.f;
        }
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(Seeker::P_HitWall, 12, position, positionRange, direction);
        if (System::ObjectExt::Is<SeekerBarrier>(data.Hit))
        {
            (System::AsCast<Celeste::SeekerBarrier>(data.Hit))->OnReflectSeeker();
            Audio::Play(u"event:/game/05_mirror_temple/seeker_hit_lightwall", this->Position);
        }
        else
        {
            Audio::Play(u"event:/game/05_mirror_temple/seeker_hit_normal", this->Position);
        }
        if (data.Direction.X != 0.f)
        {
            this->speed.X = this->speed.X * -0.8f;
            this->sprite->Scale = Microsoft::Xna::Framework::Vector2(0.6f, 1.4f);
        }
        else if (data.Direction.Y != 0.f)
        {
            this->speed.Y = this->speed.Y * -0.8f;
            this->sprite->Scale = Microsoft::Xna::Framework::Vector2(1.4f, 0.6f);
        }
        if (System::ObjectExt::Is<TempleCrackedBlock>(data.Hit))
        {
            Celeste::Celeste::Freeze(0.15f);
            Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Long);
            (System::AsCast<Celeste::TempleCrackedBlock>(data.Hit))->Break(this->Position);
        }
    }
}

void PlayerSeeker::Dash(Microsoft::Xna::Framework::Vector2 dir)
{
    if (this->dashTimer <= 0.f)
    {
        this->CreateTrail();
        this->trailTimerA = 0.1f;
        this->trailTimerB = 0.25f;
    }
    this->dashTimer = 0.3f;
    this->dashDirection = dir;
    if (this->dashDirection == Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        this->dashDirection.X = (float)System::Math::Sign((int32_t)this->facing);
    }
    if (this->dashDirection.X != 0.f)
    {
        this->facing = (Facings)System::Math::Sign(this->dashDirection.X);
    }
    this->speed = this->dashDirection * 400.f;
    this->sprite->Play(u"attacking", false, false);
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->DirectionalShake(this->dashDirection, 0.3f);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    Audio::Play(u"event:/game/05_mirror_temple/seeker_dash", this->Position);
    if (this->dashDirection.X == 0.f)
    {
        this->sprite->Scale = Microsoft::Xna::Framework::Vector2(0.6f, 1.4f);
        return;
    }
    this->sprite->Scale = Microsoft::Xna::Framework::Vector2(1.4f, 0.6f);
}

void PlayerSeeker::Render()
{
    if (SaveData::Instance->Assists.InvisibleMotion && this->enabled && this->speed.LengthSquared() > 100.f)
    {
        return;
    }
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    this->Position += this->shaker->Value;
    Microsoft::Xna::Framework::Vector2 scale = this->sprite->Scale;
    System::SharedPtr<Sprite> sprite = this->sprite;
    sprite->Scale.X = sprite->Scale.X * (float)this->facing;
    Monocle::Entity::Render();
    this->Position = position;
    this->sprite->Scale = scale;
}

PlayerSeeker::~PlayerSeeker()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PlayerSeeker::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Actor::GetSharedMembers(result);
    
    result.Add("Celeste::PlayerSeeker::facing", this->facing);
    result.Add("Celeste::PlayerSeeker::sprite", this->sprite);
    result.Add("Celeste::PlayerSeeker::speed", this->speed);
    result.Add("Celeste::PlayerSeeker::dashDirection", this->dashDirection);
    result.Add("Celeste::PlayerSeeker::shaker", this->shaker);
}
#endif

} // namespace Celeste
