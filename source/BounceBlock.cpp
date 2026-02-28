#include "BounceBlock.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <system/random.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Pooler.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Monocle/Alarm.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "EntityData.h"
#include "CoreModeListener.h"
#include "Audio.h"
#include "Actor.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1256105063u, ::Celeste::BounceBlock::RespawnDebris, ThisTypeBaseTypesInfo);

System::SharedPtr<BounceBlock::RespawnDebris> BounceBlock::RespawnDebris::Init(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, bool ice, float duration)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures = GFX::Game->GetAtlasSubtextures(ice ? System::String(u"objects/bumpblocknew/ice_rubble") : System::String(u"objects/bumpblocknew/fire_rubble"));
    System::SharedPtr<MTexture> texture = Calc::Choose(Calc::Random, atlasSubtextures);
    if (this->sprite == nullptr)
    {
        Monocle::Entity::Add(this->sprite = System::MakeObject<Image>(texture));
        this->sprite->CenterOrigin();
    }
    else
    {
        this->sprite->Texture = texture;
    }
    this->from = from;
    this->Position = from;
    this->percent = 0.f;
    this->to = to;
    this->duration = duration;
    return System::MakeSharedPtr(this);
}

void BounceBlock::RespawnDebris::Update()
{
    if (this->percent > 1.f)
    {
        Monocle::Entity::RemoveSelf();
        return;
    }
    this->percent += Engine::get_DeltaTime() / this->duration;
    this->Position = Microsoft::Xna::Framework::Vector2::Lerp(this->from, this->to, Ease::CubeIn(this->percent));
    this->sprite->Color = Microsoft::Xna::Framework::Color::get_White() * this->percent;
}

void BounceBlock::RespawnDebris::Render()
{
    this->sprite->DrawOutline(Microsoft::Xna::Framework::Color::get_Black(), 1);
    Monocle::Entity::Render();
}

BounceBlock::RespawnDebris::RespawnDebris() : percent(0), duration(0)
{
}

BounceBlock::RespawnDebris::~RespawnDebris()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BounceBlock::RespawnDebris::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::BounceBlock::RespawnDebris::sprite", this->sprite);
    result.Add("Celeste::BounceBlock::RespawnDebris::from", this->from);
    result.Add("Celeste::BounceBlock::RespawnDebris::to", this->to);
}
#endif

RTTI_INFO_IMPL_HASH(3386121118u, ::Celeste::BounceBlock::BreakDebris, ThisTypeBaseTypesInfo);

System::SharedPtr<BounceBlock::BreakDebris> BounceBlock::BreakDebris::Init(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 direction, bool ice)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures = GFX::Game->GetAtlasSubtextures(ice ? System::String(u"objects/bumpblocknew/ice_rubble") : System::String(u"objects/bumpblocknew/fire_rubble"));
    System::SharedPtr<MTexture> texture = Calc::Choose(Calc::Random, atlasSubtextures);
    if (this->sprite == nullptr)
    {
        Monocle::Entity::Add(this->sprite = System::MakeObject<Image>(texture));
        this->sprite->CenterOrigin();
    }
    else
    {
        this->sprite->Texture = texture;
    }
    this->Position = position;
    direction = Calc::AngleToVector(Calc::Angle(direction) + Calc::Range(Calc::Random, -0.1f, 0.1f), 1.f);
    this->speed = direction * (float)(ice ? Calc::Range(Calc::Random, 20, 40) : Calc::Range(Calc::Random, 120, 200));
    this->percent = 0.f;
    this->duration = (float)Calc::Range(Calc::Random, 2, 3);
    return System::MakeSharedPtr(this);
}

void BounceBlock::BreakDebris::Update()
{
    Monocle::Entity::Update();
    if (this->percent >= 1.f)
    {
        Monocle::Entity::RemoveSelf();
        return;
    }
    this->Position += this->speed * Engine::get_DeltaTime();
    this->speed.X = Calc::Approach(this->speed.X, 0.f, 180.f * Engine::get_DeltaTime());
    this->speed.Y = this->speed.Y + 200.f * Engine::get_DeltaTime();
    this->percent += Engine::get_DeltaTime() / this->duration;
    this->sprite->Color = Microsoft::Xna::Framework::Color::get_White() * (1.f - this->percent);
}

void BounceBlock::BreakDebris::Render()
{
    this->sprite->DrawOutline(Microsoft::Xna::Framework::Color::get_Black(), 1);
    Monocle::Entity::Render();
}

BounceBlock::BreakDebris::BreakDebris() : percent(0), duration(0)
{
}

BounceBlock::BreakDebris::~BreakDebris()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BounceBlock::BreakDebris::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::BounceBlock::BreakDebris::sprite", this->sprite);
    result.Add("Celeste::BounceBlock::BreakDebris::speed", this->speed);
}
#endif


RTTI_INFO_IMPL_HASH(735590108u, ::Celeste::BounceBlock, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> BounceBlock::P_Reform;
System::SharedPtr<Monocle::ParticleType> BounceBlock::P_FireBreak;
System::SharedPtr<Monocle::ParticleType> BounceBlock::P_IceBreak;
const float BounceBlock::WindUpDelay = 0.f;
const float BounceBlock::WindUpDist = 10.f;
const float BounceBlock::IceWindUpDist = 16.f;
const float BounceBlock::BounceDist = 24.f;
const float BounceBlock::LiftSpeedXMult = 0.75f;
const float BounceBlock::RespawnTime = 1.6f;
const float BounceBlock::WallPushTime = 0.1f;
const float BounceBlock::BounceEndTime = 0.05f;

BounceBlock::BounceBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height)
    : Solid(position, width, height, false), state(((Celeste::BounceBlock::States)0)), moveSpeed(0)
    , windUpStartTimer(0), windUpProgress(0), iceMode(false), iceModeNext(false), respawnTimer(0), bounceEndTimer(0)
    , reappearFlash(0), reformed(true)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->state = Celeste::BounceBlock::States::Waiting;
    this->startPos = this->Position;
    this->hotImages = this->BuildSprite(GFX::Game->idx_get(u"objects/bumpblocknew/fire00"));
    this->hotCenterSprite = GFX::SpriteBank->Create(u"bumpBlockCenterFire");
    this->hotCenterSprite->Position = Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_Width(), Celeste::Solid::get_Height()) / 2.f;
    this->hotCenterSprite->Visible = false;
    Monocle::Entity::Add(this->hotCenterSprite);
    this->coldImages = this->BuildSprite(GFX::Game->idx_get(u"objects/bumpblocknew/ice00"));
    this->coldCenterSprite = GFX::SpriteBank->Create(u"bumpBlockCenterIce");
    this->coldCenterSprite->Position = Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_Width(), Celeste::Solid::get_Height()) / 2.f;
    this->coldCenterSprite->Visible = false;
    Monocle::Entity::Add(this->coldCenterSprite);
    Monocle::Entity::Add(System::MakeObject<CoreModeListener>(static_cast<System::Action<Session::CoreModes>>(System::Delegate<void(Session::CoreModes)>(&BounceBlock::OnChangeMode, this))));
}

BounceBlock::BounceBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : BounceBlock(data->Position + offset, (float)data->Width, (float)data->Height)
{
}

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> BounceBlock::BuildSprite(System::SharedPtr<Monocle::MTexture> source)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Image>>> list = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Image>>>();
    int32_t num = source->get_Width() / 8;
    int32_t num2 = source->get_Height() / 8;
    int32_t num3 = 0;
    while ((float)num3 < Celeste::Solid::get_Width())
    {
        int32_t num4 = 0;
        while ((float)num4 < Celeste::Solid::get_Height())
        {
            int32_t num5;
            if (num3 == 0)
            {
                num5 = 0;
            }
            else if ((float)num3 >= Celeste::Solid::get_Width() - 8.f)
            {
                num5 = num - 1;
            }
            else
            {
                num5 = Calc::Random->Next(1, num - 1);
            }
            int32_t num6;
            if (num4 == 0)
            {
                num6 = 0;
            }
            else if ((float)num4 >= Celeste::Solid::get_Height() - 8.f)
            {
                num6 = num2 - 1;
            }
            else
            {
                num6 = Calc::Random->Next(1, num2 - 1);
            }
            System::SharedPtr<Image> image = System::MakeObject<Image>(source->GetSubtexture(num5 * 8, num6 * 8, 8, 8, nullptr));
            image->Position = Microsoft::Xna::Framework::Vector2((float)num3, (float)num4);
            list->Add(image);
            Monocle::Entity::Add(image);
            num4 += 8;
        }
        num3 += 8;
    }
    return list;
}

void BounceBlock::ToggleSprite()
{
    this->hotCenterSprite->Visible = !this->iceMode;
    this->coldCenterSprite->Visible = this->iceMode;
    
    {
        auto image_enumerator = (this->hotImages)->GetEnumerator();
        while (image_enumerator->MoveNext())
        {
            auto&& image = image_enumerator->get_Current();
            
            image->Visible = !this->iceMode;
        }
    }
    
    {
        auto image2_enumerator = (this->coldImages)->GetEnumerator();
        while (image2_enumerator->MoveNext())
        {
            auto&& image2 = image2_enumerator->get_Current();
            
            image2->Visible = this->iceMode;
        }
    }
}

void BounceBlock::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->iceModeNext = (this->iceMode = (static_cast<Session::CoreModes>(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->CoreMode) == Celeste::Session::CoreModes::Cold));
    this->ToggleSprite();
}

void BounceBlock::OnChangeMode(Session::CoreModes coreMode)
{
    this->iceModeNext = (coreMode == Celeste::Session::CoreModes::Cold);
}

void BounceBlock::CheckModeChange()
{
    if (this->iceModeNext != this->iceMode)
    {
        this->iceMode = this->iceModeNext;
        this->ToggleSprite();
    }
}

void BounceBlock::Render()
{
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    this->Position += Celeste::Solid::get_Shake();
    if (this->state != Celeste::BounceBlock::States::Broken && this->reformed)
    {
        Monocle::Entity::Render();
    }
    if (this->reappearFlash > 0.f)
    {
        float num = Ease::CubeOut(this->reappearFlash);
        float num2 = num * 2.f;
        Draw::Rect(Celeste::Solid::get_X() - num2, Celeste::Solid::get_Y() - num2, Celeste::Solid::get_Width() + num2 * 2.f, Celeste::Solid::get_Height() + num2 * 2.f, Microsoft::Xna::Framework::Color::get_White() * num);
    }
    this->Position = position;
}

void BounceBlock::_anonymous_method_0(System::SharedPtr<BounceBlock> self)
{
    this->reformed = true;
    this->reappearFlash = 0.6f;
    Celeste::Platform::EnableStaticMovers();
    this->ReformParticles();
}

void BounceBlock::Update()
{
    Celeste::Solid::Update();
    this->reappearFlash = Calc::Approach(this->reappearFlash, 0.f, Engine::get_DeltaTime() * 8.f);
    if (this->state == Celeste::BounceBlock::States::Waiting)
    {
        this->CheckModeChange();
        this->moveSpeed = Calc::Approach(this->moveSpeed, 100.f, 400.f * Engine::get_DeltaTime());
        Microsoft::Xna::Framework::Vector2 vector = Calc::Approach(Celeste::Solid::get_ExactPosition(), this->startPos, this->moveSpeed * Engine::get_DeltaTime());
        Microsoft::Xna::Framework::Vector2 liftSpeed = Calc::SafeNormalize((vector - Celeste::Solid::get_ExactPosition()), this->moveSpeed);
        liftSpeed.X *= 0.75f;
        Celeste::Platform::MoveTo(vector, liftSpeed);
        this->windUpProgress = Calc::Approach(this->windUpProgress, 0.f, 1.f * Engine::get_DeltaTime());
        System::SharedPtr<Player> player = this->WindUpPlayerCheck();
        if (player != nullptr)
        {
            this->moveSpeed = 80.f;
            this->windUpStartTimer = 0.f;
            if (this->iceMode)
            {
                this->bounceDir = -Microsoft::Xna::Framework::Vector2::get_UnitY();
            }
            else
            {
                this->bounceDir = Calc::SafeNormalize((player->get_Center() - Celeste::Solid::get_Center()));
            }
            this->state = Celeste::BounceBlock::States::WindingUp;
            Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
            if (this->iceMode)
            {
                Celeste::Platform::StartShaking(0.2f);
                Audio::Play(u"event:/game/09_core/iceblock_touch", Celeste::Solid::get_Center());
                return;
            }
            Audio::Play(u"event:/game/09_core/bounceblock_touch", Celeste::Solid::get_Center());
            return;
        }
    }
    else if (this->state == Celeste::BounceBlock::States::WindingUp)
    {
        System::SharedPtr<Player> player2 = this->WindUpPlayerCheck();
        if (player2 != nullptr)
        {
            if (this->iceMode)
            {
                this->bounceDir = -Microsoft::Xna::Framework::Vector2::get_UnitY();
            }
            else
            {
                this->bounceDir = Calc::SafeNormalize((player2->get_Center() - Celeste::Solid::get_Center()));
            }
        }
        if (this->windUpStartTimer > 0.f)
        {
            this->windUpStartTimer -= Engine::get_DeltaTime();
            this->windUpProgress = Calc::Approach(this->windUpProgress, 0.f, 1.f * Engine::get_DeltaTime());
            return;
        }
        this->moveSpeed = Calc::Approach(this->moveSpeed, this->iceMode ? 35.f : 40.f, 600.f * Engine::get_DeltaTime());
        float num = this->iceMode ? 0.333f : 1.f;
        Microsoft::Xna::Framework::Vector2 vector2 = this->startPos - this->bounceDir * (this->iceMode ? 16.f : 10.f);
        Microsoft::Xna::Framework::Vector2 vector3 = Calc::Approach(Celeste::Solid::get_ExactPosition(), vector2, this->moveSpeed * num * Engine::get_DeltaTime());
        Microsoft::Xna::Framework::Vector2 liftSpeed2 = Calc::SafeNormalize((vector3 - Celeste::Solid::get_ExactPosition()), this->moveSpeed * num);
        liftSpeed2.X *= 0.75f;
        Celeste::Platform::MoveTo(vector3, liftSpeed2);
        this->windUpProgress = Calc::ClampedMap(Microsoft::Xna::Framework::Vector2::Distance(Celeste::Solid::get_ExactPosition(), vector2), 16.f, 2.f, 0.f, 1.f);
        if (this->iceMode && Microsoft::Xna::Framework::Vector2::DistanceSquared(Celeste::Solid::get_ExactPosition(), vector2) <= 12.f)
        {
            Celeste::Platform::StartShaking(0.1f);
        }
        else if (!this->iceMode && this->windUpProgress >= 0.5f)
        {
            Celeste::Platform::StartShaking(0.1f);
        }
        if (Microsoft::Xna::Framework::Vector2::DistanceSquared(Celeste::Solid::get_ExactPosition(), vector2) <= 2.f)
        {
            if (this->iceMode)
            {
                this->Break();
            }
            else
            {
                this->state = Celeste::BounceBlock::States::Bouncing;
            }
            this->moveSpeed = 0.f;
            return;
        }
    }
    else if (this->state == Celeste::BounceBlock::States::Bouncing)
    {
        this->moveSpeed = Calc::Approach(this->moveSpeed, 140.f, 800.f * Engine::get_DeltaTime());
        Microsoft::Xna::Framework::Vector2 vector4 = this->startPos + this->bounceDir * 24.f;
        Microsoft::Xna::Framework::Vector2 vector5 = Calc::Approach(Celeste::Solid::get_ExactPosition(), vector4, this->moveSpeed * Engine::get_DeltaTime());
        this->bounceLift = Calc::SafeNormalize((vector5 - Celeste::Solid::get_ExactPosition()), System::Math::Min(this->moveSpeed * 3.f, 200.f));
        this->bounceLift.X = this->bounceLift.X * 0.75f;
        Celeste::Platform::MoveTo(vector5, this->bounceLift);
        this->windUpProgress = 1.f;
        if (Celeste::Solid::get_ExactPosition() == vector4 || (!this->iceMode && this->WindUpPlayerCheck() == nullptr))
        {
            this->debrisDirection = Calc::SafeNormalize((vector4 - this->startPos));
            this->state = Celeste::BounceBlock::States::BounceEnd;
            Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
            this->moveSpeed = 0.f;
            this->bounceEndTimer = 0.05f;
            this->ShakeOffPlayer(this->bounceLift);
            return;
        }
    }
    else if (this->state == Celeste::BounceBlock::States::BounceEnd)
    {
        this->bounceEndTimer -= Engine::get_DeltaTime();
        if (this->bounceEndTimer <= 0.f)
        {
            this->Break();
            return;
        }
    }
    else if (this->state == Celeste::BounceBlock::States::Broken)
    {
        Celeste::Solid::set_Depth(8990);
        this->reformed = false;
        if (this->respawnTimer > 0.f)
        {
            this->respawnTimer -= Engine::get_DeltaTime();
            return;
        }
        Microsoft::Xna::Framework::Vector2 position = this->Position;
        this->Position = this->startPos;
        if (!Monocle::Entity::CollideCheck<System::SharedPtr<Actor> >() && !Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >())
        {
            this->CheckModeChange();
            Audio::Play(this->iceMode ? System::String(u"event:/game/09_core/iceblock_reappear") : System::String(u"event:/game/09_core/bounceblock_reappear"), Celeste::Solid::get_Center());
            float duration = 0.35f;
            int32_t num2 = 0;
            while ((float)num2 < Celeste::Solid::get_Width())
            {
                int32_t num3 = 0;
                while ((float)num3 < Celeste::Solid::get_Height())
                {
                    Microsoft::Xna::Framework::Vector2 vector6(Celeste::Solid::get_X() + (float)num2 + 4.f, Celeste::Solid::get_Y() + (float)num3 + 4.f);
                    Celeste::Solid::get_Scene()->Add(Engine::get_Pooler()->Create<System::SharedPtr<BounceBlock::RespawnDebris> >()->Init(vector6 + Calc::SafeNormalize((vector6 - Celeste::Solid::get_Center())) * 12.f, vector6, this->iceMode, duration));
                    num3 += 8;
                }
                num2 += 8;
            }
            Alarm::Set(System::MakeSharedPtr(this), duration, static_cast<System::Action<>>(std::bind(&BounceBlock::_anonymous_method_0, this, System::MakeSharedPtr(this))), Monocle::Alarm::AlarmMode::Oneshot);
            Celeste::Solid::set_Depth(-9000);
            Celeste::Platform::MoveStaticMovers(this->Position - position);
            this->Collidable = true;
            this->state = Celeste::BounceBlock::States::Waiting;
            return;
        }
        this->Position = position;
    }
}

void BounceBlock::ReformParticles()
{
    System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    int32_t num = 0;
    while ((float)num < Celeste::Solid::get_Width())
    {
        level->Particles->Emit(BounceBlock::P_Reform, Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + 2.f + (float)num + (float)Calc::Range(Calc::Random, -1, 1), Celeste::Solid::get_Y()), -1.5707964f);
        level->Particles->Emit(BounceBlock::P_Reform, Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + 2.f + (float)num + (float)Calc::Range(Calc::Random, -1, 1), Celeste::Solid::get_Bottom() - 1.f), 1.5707964f);
        num += 4;
    }
    int32_t num2 = 0;
    while ((float)num2 < Celeste::Solid::get_Height())
    {
        level->Particles->Emit(BounceBlock::P_Reform, Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X(), Celeste::Solid::get_Y() + 2.f + (float)num2 + (float)Calc::Range(Calc::Random, -1, 1)), 3.1415927f);
        level->Particles->Emit(BounceBlock::P_Reform, Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_Right() - 1.f, Celeste::Solid::get_Y() + 2.f + (float)num2 + (float)Calc::Range(Calc::Random, -1, 1)), 0.f);
        num2 += 4;
    }
}

System::SharedPtr<Player> BounceBlock::WindUpPlayerCheck()
{
    System::SharedPtr<Player> player = Monocle::Entity::CollideFirst<System::SharedPtr<Player> >(this->Position - Microsoft::Xna::Framework::Vector2::get_UnitY());
    if (player != nullptr && player->Speed.Y < 0.f)
    {
        player.reset();
    }
    if (player == nullptr)
    {
        player = Monocle::Entity::CollideFirst<System::SharedPtr<Player> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX());
        if (player == nullptr || player->StateMachine->get_State() != 1 || player->Facing != Celeste::Facings::Left)
        {
            player = Monocle::Entity::CollideFirst<System::SharedPtr<Player> >(this->Position - Microsoft::Xna::Framework::Vector2::get_UnitX());
            if (player == nullptr || player->StateMachine->get_State() != 1 || player->Facing != Celeste::Facings::Right)
            {
                player.reset();
            }
        }
    }
    return player;
}

void BounceBlock::ShakeOffPlayer(Microsoft::Xna::Framework::Vector2 liftSpeed)
{
    System::SharedPtr<Player> player = this->WindUpPlayerCheck();
    if (player != nullptr)
    {
        player->StateMachine->set_State(0);
        player->Speed = liftSpeed;
        player->StartJumpGraceTime();
    }
}

void BounceBlock::Break()
{
    if (!this->iceMode)
    {
        Audio::Play(u"event:/game/09_core/bounceblock_break", Celeste::Solid::get_Center());
    }
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
    this->state = Celeste::BounceBlock::States::Broken;
    this->Collidable = false;
    Celeste::Platform::DisableStaticMovers();
    this->respawnTimer = 1.6f;
    Microsoft::Xna::Framework::Vector2 direction(0.f, 1.f);
    if (!this->iceMode)
    {
        direction = this->debrisDirection;
    }
    Microsoft::Xna::Framework::Vector2 center = Celeste::Solid::get_Center();
    int32_t num = 0;
    while ((float)num < Celeste::Solid::get_Width())
    {
        int32_t num2 = 0;
        while ((float)num2 < Celeste::Solid::get_Height())
        {
            if (this->iceMode)
            {
                direction = Calc::SafeNormalize((Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + (float)num + 4.f, Celeste::Solid::get_Y() + (float)num2 + 4.f) - center));
            }
            Celeste::Solid::get_Scene()->Add(Engine::get_Pooler()->Create<System::SharedPtr<BounceBlock::BreakDebris> >()->Init(Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + (float)num + 4.f, Celeste::Solid::get_Y() + (float)num2 + 4.f), direction, this->iceMode));
            num2 += 8;
        }
        num += 8;
    }
    float num3 = Calc::Angle(this->debrisDirection);
    System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    int32_t num4 = 0;
    while ((float)num4 < Celeste::Solid::get_Width())
    {
        int32_t num5 = 0;
        while ((float)num5 < Celeste::Solid::get_Height())
        {
            Microsoft::Xna::Framework::Vector2 vector = this->Position + Microsoft::Xna::Framework::Vector2((float)(2 + num4), (float)(2 + num5)) + Calc::Range(Calc::Random, -Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Vector2::get_One());
            float direction2 = this->iceMode ? Calc::Angle((vector - center)) : num3;
            level->Particles->Emit(this->iceMode ? BounceBlock::P_IceBreak : BounceBlock::P_FireBreak, vector, direction2);
            num5 += 4;
        }
        num4 += 4;
    }
}

BounceBlock::~BounceBlock()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BounceBlock::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::BounceBlock::bounceDir", this->bounceDir);
    result.Add("Celeste::BounceBlock::state", this->state);
    result.Add("Celeste::BounceBlock::startPos", this->startPos);
    result.Add("Celeste::BounceBlock::bounceLift", this->bounceLift);
    result.Add("Celeste::BounceBlock::debrisDirection", this->debrisDirection);
    result.Add("Celeste::BounceBlock::hotImages", this->hotImages);
    result.Add("Celeste::BounceBlock::coldImages", this->coldImages);
    result.Add("Celeste::BounceBlock::hotCenterSprite", this->hotCenterSprite);
    result.Add("Celeste::BounceBlock::coldCenterSprite", this->coldCenterSprite);
}
#endif

} // namespace Celeste
