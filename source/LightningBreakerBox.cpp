#include "LightningBreakerBox.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/delegate.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>

#include "Tags.h"
#include "Spikes.h"
#include "SoundSource.h"
#include "SFX.h"
#include "Session.h"
#include "SaveData.h"
#include "RumbleTrigger.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/Wiggler.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SineWave.h"
#include "Monocle/Shaker.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Lightning.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "FMOD/RESULT.h"
#include "EntityData.h"
#include "DashCollisionResults.h"
#include "Celeste.h"
#include "AudioTrackState.h"
#include "AudioState.h"
#include "Audio.h"
#include "Assists.h"

namespace Celeste
{
using DashCollision = System::MulticastDelegate<Celeste::DashCollisionResults(System::SharedPtr<Celeste::Player>, Microsoft::Xna::Framework::Vector2)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2480670784u, ::Celeste::LightningBreakerBox, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> LightningBreakerBox::P_Smash;
System::SharedPtr<Monocle::ParticleType> LightningBreakerBox::P_Sparks;

void LightningBreakerBox::_anonymous_method_0(System::SharedPtr<LightningBreakerBox> self, System::String anim)
{
    if (anim == u"break")
    {
        this->Visible = false;
        return;
    }
    if (anim == u"open")
    {
        this->makeSparks = true;
    }
}

LightningBreakerBox::LightningBreakerBox(Microsoft::Xna::Framework::Vector2 position, bool flipX)
    : Solid(position, 32.f, 32.f, true), sink(0), health(2), flag(false), shakeCounter(0), musicProgress(-1)
    , musicStoreInSession(false), makeSparks(false), smashParticles(false), spikesLeft(false), spikesRight(false)
    , spikesUp(false), spikesDown(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->SurfaceSoundIndex = 9;
    this->start = this->Position;
    this->sprite = GFX::SpriteBank->Create(u"breakerBox");
    System::SharedPtr<Sprite> sprite = this->sprite;
    sprite->OnLastFrame = System::ExplicitCast<System::Action<System::String>>(System::Delegate::Combine(sprite->OnLastFrame, System::Action<System::String>(std::bind(&LightningBreakerBox::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1))));
    this->sprite->Position = Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_Width(), Celeste::Solid::get_Height()) / 2.f;
    this->sprite->set_FlipX(flipX);
    Monocle::Entity::Add(this->sprite);
    this->sine = System::MakeObject<SineWave>(0.5f, 0.f);
    Monocle::Entity::Add(this->sine);
    this->bounce = Wiggler::Create(1.f, 0.5f, static_cast<System::Action<float>>(nullptr), false, false);
    this->bounce->StartZero = false;
    Monocle::Entity::Add(this->bounce);
    Monocle::Entity::Add(this->shaker = System::MakeObject<Shaker>(false, static_cast<System::Action<Microsoft::Xna::Framework::Vector2>>(nullptr)));
    this->OnDashCollide = System::Delegate<DashCollisionResults(System::SharedPtr<Player>, Microsoft::Xna::Framework::Vector2)>(&LightningBreakerBox::Dashed, this);
}

LightningBreakerBox::LightningBreakerBox(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 levelOffset)
    : LightningBreakerBox(e->Position + levelOffset, e->Bool(u"flipX", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->flag = e->Bool(u"flag", false);
    this->music = e->Attr(u"music", nullptr);
    this->musicProgress = e->Int(u"music_progress", -1);
    this->musicStoreInSession = e->Bool(u"music_session", false);
}

void LightningBreakerBox::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Solid::Awake(scene);
    this->spikesUp = Monocle::Entity::CollideCheck<System::SharedPtr<Spikes> >(this->Position - Microsoft::Xna::Framework::Vector2::get_UnitY());
    this->spikesDown = Monocle::Entity::CollideCheck<System::SharedPtr<Spikes> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY());
    this->spikesLeft = Monocle::Entity::CollideCheck<System::SharedPtr<Spikes> >(this->Position - Microsoft::Xna::Framework::Vector2::get_UnitX());
    this->spikesRight = Monocle::Entity::CollideCheck<System::SharedPtr<Spikes> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX());
}

DashCollisionResults LightningBreakerBox::Dashed(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 dir)
{
    if (!SaveData::Instance->Assists.Invincible)
    {
        if (dir == Microsoft::Xna::Framework::Vector2::get_UnitX() && this->spikesLeft)
        {
            return Celeste::DashCollisionResults::NormalCollision;
        }
        if (dir == -Microsoft::Xna::Framework::Vector2::get_UnitX() && this->spikesRight)
        {
            return Celeste::DashCollisionResults::NormalCollision;
        }
        if (dir == Microsoft::Xna::Framework::Vector2::get_UnitY() && this->spikesUp)
        {
            return Celeste::DashCollisionResults::NormalCollision;
        }
        if (dir == -Microsoft::Xna::Framework::Vector2::get_UnitY() && this->spikesDown)
        {
            return Celeste::DashCollisionResults::NormalCollision;
        }
    }
    (System::AsCast<Celeste::Level>(Celeste::Solid::get_Scene()))->DirectionalShake(dir, 0.3f);
    this->sprite->Scale = Microsoft::Xna::Framework::Vector2(1.f + System::Math::Abs(dir.Y) * 0.4f - System::Math::Abs(dir.X) * 0.4f, 1.f + System::Math::Abs(dir.X) * 0.4f - System::Math::Abs(dir.Y) * 0.4f);
    this->health--;
    if (this->health > 0)
    {
        Monocle::Entity::Add(this->firstHitSfx = System::MakeObject<SoundSource>(u"event:/new_content/game/10_farewell/fusebox_hit_1"));
        Celeste::Celeste::Freeze(0.1f);
        this->shakeCounter = 0.2f;
        this->shaker->set_On(true);
        this->bounceDir = dir;
        this->bounce->Start();
        this->smashParticles = true;
        this->Pulse();
        Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    }
    else
    {
        if (this->firstHitSfx != nullptr)
        {
            this->firstHitSfx->Stop(true);
        }
        Audio::Play(u"event:/new_content/game/10_farewell/fusebox_hit_2", this->Position);
        Celeste::Celeste::Freeze(0.2f);
        player->RefillDash();
        this->Break();
        Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Long);
        this->SmashParticles(Calc::Perpendicular(dir));
        this->SmashParticles(-Calc::Perpendicular(dir));
    }
    return Celeste::DashCollisionResults::Rebound;
}

void LightningBreakerBox::SmashParticles(Microsoft::Xna::Framework::Vector2 dir)
{
    float direction;
    Microsoft::Xna::Framework::Vector2 position;
    Microsoft::Xna::Framework::Vector2 positionRange;
    int32_t num;
    if (dir == Microsoft::Xna::Framework::Vector2::get_UnitX())
    {
        direction = 0.f;
        position = Celeste::Solid::get_CenterRight() - Microsoft::Xna::Framework::Vector2::get_UnitX() * 12.f;
        positionRange = Microsoft::Xna::Framework::Vector2::get_UnitY() * (Celeste::Solid::get_Height() - 6.f) * 0.5f;
        num = (int32_t)(Celeste::Solid::get_Height() / 8.f) * 4;
    }
    else if (dir == -Microsoft::Xna::Framework::Vector2::get_UnitX())
    {
        direction = 3.1415927f;
        position = Celeste::Solid::get_CenterLeft() + Microsoft::Xna::Framework::Vector2::get_UnitX() * 12.f;
        positionRange = Microsoft::Xna::Framework::Vector2::get_UnitY() * (Celeste::Solid::get_Height() - 6.f) * 0.5f;
        num = (int32_t)(Celeste::Solid::get_Height() / 8.f) * 4;
    }
    else if (dir == Microsoft::Xna::Framework::Vector2::get_UnitY())
    {
        direction = 1.5707964f;
        position = Celeste::Solid::get_BottomCenter() - Microsoft::Xna::Framework::Vector2::get_UnitY() * 12.f;
        positionRange = Microsoft::Xna::Framework::Vector2::get_UnitX() * (Celeste::Solid::get_Width() - 6.f) * 0.5f;
        num = (int32_t)(Celeste::Solid::get_Width() / 8.f) * 4;
    }
    else
    {
        direction = -1.5707964f;
        position = Celeste::Solid::get_TopCenter() + Microsoft::Xna::Framework::Vector2::get_UnitY() * 12.f;
        positionRange = Microsoft::Xna::Framework::Vector2::get_UnitX() * (Celeste::Solid::get_Width() - 6.f) * 0.5f;
        num = (int32_t)(Celeste::Solid::get_Width() / 8.f) * 4;
    }
    num += 2;
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(LightningBreakerBox::P_Smash, num, position, positionRange, direction);
}

void LightningBreakerBox::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    if (this->flag && (System::AsCast<Celeste::Level>(Celeste::Solid::get_Scene()))->Session->GetFlag(u"disable_lightning"))
    {
        Monocle::Entity::RemoveSelf();
    }
}

void LightningBreakerBox::Update()
{
    Celeste::Solid::Update();
    if (this->makeSparks && Celeste::Solid::get_Scene()->OnInterval(0.03f))
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesFG->Emit(LightningBreakerBox::P_Sparks, 1, Celeste::Solid::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 12.f);
    }
    if (this->shakeCounter > 0.f)
    {
        this->shakeCounter -= Engine::get_DeltaTime();
        if (this->shakeCounter <= 0.f)
        {
            this->shaker->set_On(false);
            this->sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * 1.2f;
            this->sprite->Play(u"open", false, false);
        }
    }
    if (this->Collidable)
    {
        bool flag = Celeste::Solid::HasPlayerRider();
        this->sink = Calc::Approach(this->sink, (float)(flag ? 1 : 0), 2.f * Engine::get_DeltaTime());
        this->sine->Rate = Microsoft::Xna::Framework::MathHelper::Lerp(1.f, 0.5f, this->sink);
        Microsoft::Xna::Framework::Vector2 vector = this->start;
        vector.Y += this->sink * 6.f + this->sine->get_Value() * Microsoft::Xna::Framework::MathHelper::Lerp(4.f, 2.f, this->sink);
        vector += this->bounce->get_Value() * this->bounceDir * 12.f;
        Celeste::Platform::MoveToX(vector.X);
        Celeste::Platform::MoveToY(vector.Y);
        if (this->smashParticles)
        {
            this->smashParticles = false;
            this->SmashParticles(Calc::Perpendicular(this->bounceDir));
            this->SmashParticles(-Calc::Perpendicular(this->bounceDir));
        }
    }
    this->sprite->Scale.X = Calc::Approach(this->sprite->Scale.X, 1.f, Engine::get_DeltaTime() * 4.f);
    this->sprite->Scale.Y = Calc::Approach(this->sprite->Scale.Y, 1.f, Engine::get_DeltaTime() * 4.f);
    this->LiftSpeed = Microsoft::Xna::Framework::Vector2::get_Zero();
}

void LightningBreakerBox::Render()
{
    Microsoft::Xna::Framework::Vector2 position = this->sprite->Position;
    this->sprite->Position += this->shaker->Value;
    Monocle::Entity::Render();
    this->sprite->Position = position;
}

void LightningBreakerBox::Pulse()
{
    this->pulseRoutine = System::MakeObject<Coroutine>(Lightning::PulseRoutine(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()), true);
    Monocle::Entity::Add(this->pulseRoutine);
}

void LightningBreakerBox::Break()
{
    System::SharedPtr<Session> session = (System::AsCast<Celeste::Level>(Celeste::Solid::get_Scene()))->Session;
    RumbleTrigger::ManuallyTrigger(Celeste::Solid::get_Center().X, 1.2f);
    Celeste::Solid::set_Tag(BitTag::to_Int32(Tags::Persistent));
    this->shakeCounter = 0.f;
    this->shaker->set_On(false);
    this->sprite->Play(u"break", false, false);
    this->Collidable = false;
    Celeste::Platform::DestroyStaticMovers();
    if (this->flag)
    {
        session->SetFlag(u"disable_lightning", true);
    }
    if (this->musicStoreInSession)
    {
        if (!System::String::IsNullOrEmpty(this->music))
        {
            session->Audio->Music->set_Event(SFX::EventnameByHandle(this->music));
        }
        if (this->musicProgress >= 0)
        {
            session->Audio->Music->SetProgress(this->musicProgress);
        }
        session->Audio->Apply(false);
    }
    else
    {
        if (!System::String::IsNullOrEmpty(this->music))
        {
            Audio::SetMusic(SFX::EventnameByHandle(this->music), false, true);
        }
        if (this->musicProgress >= 0)
        {
            Audio::SetMusicParam(u"progress", (float)this->musicProgress);
        }
        if (!System::String::IsNullOrEmpty(this->music) && Audio::get_CurrentMusicEventInstance() != nullptr)
        {
            Audio::get_CurrentMusicEventInstance()->start();
        }
    }
    if (this->pulseRoutine != nullptr)
    {
        this->pulseRoutine->Active = false;
    }
    Monocle::Entity::Add(System::MakeObject<Coroutine>(Lightning::RemoveRoutine(Monocle::Entity::SceneAs<System::SharedPtr<Level> >(), static_cast<System::Action<>>(System::Delegate<void()>(static_cast<void(LightningBreakerBox::*)()>(&LightningBreakerBox::RemoveSelf), this))), true));
}

LightningBreakerBox::~LightningBreakerBox()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LightningBreakerBox::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::LightningBreakerBox::sprite", this->sprite);
    result.Add("Celeste::LightningBreakerBox::sine", this->sine);
    result.Add("Celeste::LightningBreakerBox::start", this->start);
    result.Add("Celeste::LightningBreakerBox::bounceDir", this->bounceDir);
    result.Add("Celeste::LightningBreakerBox::bounce", this->bounce);
    result.Add("Celeste::LightningBreakerBox::shaker", this->shaker);
    result.Add("Celeste::LightningBreakerBox::pulseRoutine", this->pulseRoutine);
    result.Add("Celeste::LightningBreakerBox::firstHitSfx", this->firstHitSfx);
}
#endif

} // namespace Celeste
