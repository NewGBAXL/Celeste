#include "SandwichLava.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <functional>

#include "TransitionListener.h"
#include "Tags.h"
#include "SoundSource.h"
#include "SaveData.h"
#include "RisingLava.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Tween.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/ColliderList.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Alarm.h"
#include "Level.h"
#include "LavaRect.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "CoreModeListener.h"
#include "Audio.h"
#include "Assists.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2950646276u, ::Celeste::SandwichLava, ThisTypeBaseTypesInfo);

const float SandwichLava::TopOffset = -160.f;
const float SandwichLava::Speed = 20.f;

float SandwichLava::get_centerY()
{
    return (float)Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->get_Bounds().get_Bottom() - 10.f;
}

void SandwichLava::_anonymous_method_0(System::SharedPtr<SandwichLava> self)
{
    this->transitionStartY = Monocle::Entity::get_Y();
    if (this->persistent && Monocle::Entity::get_Scene() != nullptr && Monocle::Entity::get_Scene()->get_Entities()->FindAll<System::SharedPtr<SandwichLava> >()->get_Count() <= 1)
    {
        this->Leave();
    }
}

void SandwichLava::_anonymous_method_1(System::SharedPtr<SandwichLava> self, float f)
{
    if (Monocle::Entity::get_Scene() != nullptr)
    {
        Monocle::Entity::set_X((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->X);
        if (!this->leaving)
        {
            Monocle::Entity::set_Y(Microsoft::Xna::Framework::MathHelper::Lerp(this->transitionStartY, this->get_centerY(), f));
        }
    }
    if (f > 0.95f & this->leaving)
    {
        Monocle::Entity::RemoveSelf();
    }
}

SandwichLava::SandwichLava(float startX) : Waiting(false), iceMode(false), startX(0), lerp(0), transitionStartY(0)
    , leaving(false), delay(0), persistent(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->startX = startX;
    Monocle::Entity::set_Depth(-1000000);
    Monocle::Entity::set_Collider(System::MakeObject<ColliderList>(System::MakeArray<System::SharedPtr<Monocle::Collider>>({System::MakeObject<Hitbox>(340.f, 120.f, 0.f, 0.f), System::MakeObject<Hitbox>(340.f, 120.f, 0.f, -280.f)})));
    this->Visible = false;
    Monocle::Entity::Add(this->loopSfx = System::MakeObject<SoundSource>());
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&SandwichLava::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(System::MakeObject<CoreModeListener>(static_cast<System::Action<Session::CoreModes>>(System::Delegate<void(Session::CoreModes)>(&SandwichLava::OnChangeMode, this))));
    Monocle::Entity::Add(this->bottomRect = System::MakeObject<LavaRect>(400.f, 200.f, 4));
    this->bottomRect->Position = Microsoft::Xna::Framework::Vector2(-40.f, 0.f);
    this->bottomRect->OnlyMode = Celeste::LavaRect::OnlyModes::OnlyTop;
    this->bottomRect->SmallWaveAmplitude = 2.f;
    Monocle::Entity::Add(this->topRect = System::MakeObject<LavaRect>(400.f, 200.f, 4));
    this->topRect->Position = Microsoft::Xna::Framework::Vector2(-40.f, -360.f);
    this->topRect->OnlyMode = Celeste::LavaRect::OnlyModes::OnlyBottom;
    this->topRect->SmallWaveAmplitude = 2.f;
    this->topRect->BigWaveAmplitude = (this->bottomRect->BigWaveAmplitude = 2.f);
    this->topRect->CurveAmplitude = (this->bottomRect->CurveAmplitude = 4.f);
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<TransitionListener>(); tmp_0->OnOutBegin = std::bind(&SandwichLava::_anonymous_method_0, this, System::MakeSharedPtr(this)); tmp_0->OnOut = std::bind(&SandwichLava::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1); return tmp_0; }());
}

SandwichLava::SandwichLava(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : SandwichLava(data->Position.X + offset.X)
{
}

void SandwichLava::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    Monocle::Entity::set_X((float)(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->get_Bounds().get_Left() - 10));
    Monocle::Entity::set_Y(this->get_centerY());
    this->iceMode = (static_cast<Session::CoreModes>(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->CoreMode) == Celeste::Session::CoreModes::Cold);
}

void SandwichLava::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr && (entity->JustRespawned || entity->get_X() < this->startX))
    {
        this->Waiting = true;
    }
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<SandwichLava>>> list = Monocle::Entity::get_Scene()->get_Entities()->FindAll<System::SharedPtr<SandwichLava> >();
    bool flag = false;
    if (!this->persistent && list->get_Count() >= 2)
    {
        System::SharedPtr<SandwichLava> sandwichLava = (list->idx_get(0) == this) ? list->idx_get(1) : list->idx_get(0);
        if (!sandwichLava->leaving)
        {
            sandwichLava->startX = this->startX;
            sandwichLava->Waiting = true;
            Monocle::Entity::RemoveSelf();
            flag = true;
        }
    }
    if (!flag)
    {
        this->persistent = true;
        Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::Persistent));
        if (static_cast<Player::IntroTypes>((System::AsCast<Celeste::Level>(scene))->LastIntroType) != Celeste::Player::IntroTypes::Respawn)
        {
            System::SharedPtr<LavaRect> lavaRect = this->topRect;
            lavaRect->Position.Y = lavaRect->Position.Y - 60.f;
            System::SharedPtr<LavaRect> lavaRect2 = this->bottomRect;
            lavaRect2->Position.Y = lavaRect2->Position.Y + 60.f;
        }
        else
        {
            this->Visible = true;
        }
        this->loopSfx->Play(u"event:/game/09_core/rising_threat", u"room_state", (float)(this->iceMode ? 1 : 0));
        this->loopSfx->Position = Microsoft::Xna::Framework::Vector2(Monocle::Entity::get_Width() / 2.f, 0.f);
    }
}

void SandwichLava::OnChangeMode(Session::CoreModes mode)
{
    this->iceMode = (mode == Celeste::Session::CoreModes::Cold);
    this->loopSfx->Param(u"room_state", (float)(this->iceMode ? 1 : 0));
}

void SandwichLava::OnPlayer(System::SharedPtr<Player> player)
{
    if (!this->Waiting)
    {
        if (SaveData::Instance->Assists.Invincible)
        {
            if (this->delay <= 0.f)
            {
                int32_t num = (player->get_Y() > Monocle::Entity::get_Y() + this->bottomRect->Position.Y - 32.f) ? 1 : -1;
                System::Details::LambdaCaptureHolder<float> _lch_from = Monocle::Entity::get_Y();
                float &from = _lch_from.GetCapture();
                System::Details::LambdaCaptureHolder<float> _lch_to = Monocle::Entity::get_Y() + (float)(num * 48);
                float &to = _lch_to.GetCapture();
                player->Speed.Y = (float)(-(float)num * 200);
                if (num > 0)
                {
                    player->RefillDash();
                }
                auto self = System::SharedPtr<SandwichLava>(this);
                Tween::Set(System::MakeSharedPtr(this), Monocle::Tween::TweenMode::Oneshot, 0.4f, Ease::CubeOut, static_cast<System::Action<System::SharedPtr<Tween>>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_from, &from, _lch_to, &to, self](System::SharedPtr<Tween> t) -> void
                {
                    self->set_Y(Microsoft::Xna::Framework::MathHelper::Lerp(from, to, t->get_Eased()));
                })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("from", from).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("to", to).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self), static_cast<System::Action<System::SharedPtr<Tween>>>(nullptr));
                this->delay = 0.5f;
                this->loopSfx->Param(u"rising", 0.f);
                Audio::Play(u"event:/game/general/assist_screenbottom", player->Position);
                return;
            }
        }
        else
        {
            player->Die(-Microsoft::Xna::Framework::Vector2::get_UnitY(), false, true);
        }
    }
}

void SandwichLava::_anonymous_method_2(System::SharedPtr<SandwichLava> self)
{
    Monocle::Entity::RemoveSelf();
}

void SandwichLava::Leave()
{
    Monocle::Entity::AddTag(BitTag::to_Int32(Tags::TransitionUpdate));
    this->leaving = true;
    this->Collidable = false;
    Alarm::Set(System::MakeSharedPtr(this), 2.f, static_cast<System::Action<>>(std::bind(&SandwichLava::_anonymous_method_2, this, System::MakeSharedPtr(this))), Monocle::Alarm::AlarmMode::Oneshot);
}

void SandwichLava::Update()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    Monocle::Entity::set_X(level->Camera->X);
    this->delay -= Engine::get_DeltaTime();
    Monocle::Entity::Update();
    this->Visible = true;
    if (this->Waiting)
    {
        Monocle::Entity::set_Y(Calc::Approach(Monocle::Entity::get_Y(), this->get_centerY(), 128.f * Engine::get_DeltaTime()));
        this->loopSfx->Param(u"rising", 0.f);
        System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr && entity->get_X() >= this->startX && !entity->JustRespawned && entity->StateMachine->get_State() != 11)
        {
            this->Waiting = false;
        }
    }
    else if (!this->leaving && this->delay <= 0.f)
    {
        this->loopSfx->Param(u"rising", 1.f);
        if (this->iceMode)
        {
            System::setter_add_wrap(static_cast<Entity*>(this), &Entity::get_Y, &Entity::set_Y, 20.f * Engine::get_DeltaTime());
        }
        else
        {
            System::setter_sub_wrap(static_cast<Entity*>(this), &Entity::get_Y, &Entity::set_Y, 20.f * Engine::get_DeltaTime());
        }
    }
    this->topRect->Position.Y = Calc::Approach(this->topRect->Position.Y, -160.f - this->topRect->get_Height() + (float)(this->leaving ? -512 : 0), (float)(this->leaving ? 256 : 64) * Engine::get_DeltaTime());
    this->bottomRect->Position.Y = Calc::Approach(this->bottomRect->Position.Y, (float)(this->leaving ? 512 : 0), (float)(this->leaving ? 256 : 64) * Engine::get_DeltaTime());
    this->lerp = Calc::Approach(this->lerp, (float)(this->iceMode ? 1 : 0), Engine::get_DeltaTime() * 4.f);
    this->bottomRect->SurfaceColor = Microsoft::Xna::Framework::Color::Lerp(RisingLava::Hot[0], RisingLava::Cold[0], this->lerp);
    this->bottomRect->EdgeColor = Microsoft::Xna::Framework::Color::Lerp(RisingLava::Hot[1], RisingLava::Cold[1], this->lerp);
    this->bottomRect->CenterColor = Microsoft::Xna::Framework::Color::Lerp(RisingLava::Hot[2], RisingLava::Cold[2], this->lerp);
    this->bottomRect->Spikey = this->lerp * 5.f;
    this->bottomRect->UpdateMultiplier = (1.f - this->lerp) * 2.f;
    this->bottomRect->Fade = (float)(this->iceMode ? 128 : 32);
    this->topRect->SurfaceColor = this->bottomRect->SurfaceColor;
    this->topRect->EdgeColor = this->bottomRect->EdgeColor;
    this->topRect->CenterColor = this->bottomRect->CenterColor;
    this->topRect->Spikey = this->bottomRect->Spikey;
    this->topRect->UpdateMultiplier = this->bottomRect->UpdateMultiplier;
    this->topRect->Fade = this->bottomRect->Fade;
}

SandwichLava::~SandwichLava()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SandwichLava::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SandwichLava::bottomRect", this->bottomRect);
    result.Add("Celeste::SandwichLava::topRect", this->topRect);
    result.Add("Celeste::SandwichLava::loopSfx", this->loopSfx);
}
#endif

} // namespace Celeste
