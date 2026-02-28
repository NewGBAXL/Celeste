#include "RisingLava.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <functional>

#include "SoundSource.h"
#include "SaveData.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Tween.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "LavaRect.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "CoreModeListener.h"
#include "Audio.h"
#include "Assists.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(645344143u, ::Celeste::RisingLava, ThisTypeBaseTypesInfo);

const float RisingLava::Speed = -30.f;
System::ArrayPtr<Microsoft::Xna::Framework::Color> RisingLava::Hot;
System::ArrayPtr<Microsoft::Xna::Framework::Color> RisingLava::Cold;

RisingLava::__StaticConstructor__ RisingLava::s_constructor__;

RisingLava::RisingLava(bool intro) : intro(false), iceMode(false), waiting(false), lerp(0), delay(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->intro = intro;
    Monocle::Entity::set_Depth(-1000000);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(340.f, 120.f, 0.f, 0.f));
    this->Visible = false;
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&RisingLava::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(System::MakeObject<CoreModeListener>(static_cast<System::Action<Session::CoreModes>>(System::Delegate<void(Session::CoreModes)>(&RisingLava::OnChangeMode, this))));
    Monocle::Entity::Add(this->loopSfx = System::MakeObject<SoundSource>());
    Monocle::Entity::Add(this->bottomRect = System::MakeObject<LavaRect>(400.f, 200.f, 4));
    this->bottomRect->Position = Microsoft::Xna::Framework::Vector2(-40.f, 0.f);
    this->bottomRect->OnlyMode = Celeste::LavaRect::OnlyModes::OnlyTop;
    this->bottomRect->SmallWaveAmplitude = 2.f;
}

RisingLava::RisingLava(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : RisingLava(data->Bool(u"intro", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void RisingLava::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    Monocle::Entity::set_X((float)(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->get_Bounds().get_Left() - 10));
    Monocle::Entity::set_Y((float)(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->get_Bounds().get_Bottom() + 16));
    this->iceMode = (static_cast<Session::CoreModes>(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->CoreMode) == Celeste::Session::CoreModes::Cold);
    this->loopSfx->Play(u"event:/game/09_core/rising_threat", u"room_state", (float)(this->iceMode ? 1 : 0));
    this->loopSfx->Position = Microsoft::Xna::Framework::Vector2(Monocle::Entity::get_Width() / 2.f, 0.f);
}

void RisingLava::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    if (this->intro)
    {
        this->waiting = true;
    }
    else
    {
        System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr && entity->JustRespawned)
        {
            this->waiting = true;
        }
    }
    if (this->intro)
    {
        this->Visible = true;
    }
}

void RisingLava::OnChangeMode(Session::CoreModes mode)
{
    this->iceMode = (mode == Celeste::Session::CoreModes::Cold);
    this->loopSfx->Param(u"room_state", (float)(this->iceMode ? 1 : 0));
}

void RisingLava::OnPlayer(System::SharedPtr<Player> player)
{
    if (SaveData::Instance->Assists.Invincible)
    {
        if (this->delay <= 0.f)
        {
            System::Details::LambdaCaptureHolder<float> _lch_from = Monocle::Entity::get_Y();
            float &from = _lch_from.GetCapture();
            System::Details::LambdaCaptureHolder<float> _lch_to = Monocle::Entity::get_Y() + 48.f;
            float &to = _lch_to.GetCapture();
            player->Speed.Y = -200.f;
            player->RefillDash();
            auto self = System::SharedPtr<RisingLava>(this);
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

void RisingLava::Update()
{
    this->delay -= Engine::get_DeltaTime();
    Monocle::Entity::set_X(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Camera->X);
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    Monocle::Entity::Update();
    this->Visible = true;
    if (this->waiting)
    {
        this->loopSfx->Param(u"rising", 0.f);
        if (!this->intro && entity != nullptr && entity->JustRespawned)
        {
            Monocle::Entity::set_Y(Calc::Approach(Monocle::Entity::get_Y(), entity->get_Y() + 32.f, 32.f * Engine::get_DeltaTime()));
        }
        if ((!this->iceMode || !this->intro) && (entity == nullptr || !entity->JustRespawned))
        {
            this->waiting = false;
        }
    }
    else
    {
        float num = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Camera->Bottom - 12.f;
        if (Monocle::Entity::get_Top() > num + 96.f)
        {
            Monocle::Entity::set_Top(num + 96.f);
        }
        float num2;
        if (Monocle::Entity::get_Top() > num)
        {
            num2 = Calc::ClampedMap(Monocle::Entity::get_Top() - num, 0.f, 96.f, 1.f, 2.f);
        }
        else
        {
            num2 = Calc::ClampedMap(num - Monocle::Entity::get_Top(), 0.f, 32.f, 1.f, 0.5f);
        }
        if (this->delay <= 0.f)
        {
            this->loopSfx->Param(u"rising", 1.f);
            System::setter_add_wrap(static_cast<Entity*>(this), &Entity::get_Y, &Entity::set_Y, -30.f * num2 * Engine::get_DeltaTime());
        }
    }
    this->lerp = Calc::Approach(this->lerp, (float)(this->iceMode ? 1 : 0), Engine::get_DeltaTime() * 4.f);
    this->bottomRect->SurfaceColor = Microsoft::Xna::Framework::Color::Lerp(RisingLava::Hot[0], RisingLava::Cold[0], this->lerp);
    this->bottomRect->EdgeColor = Microsoft::Xna::Framework::Color::Lerp(RisingLava::Hot[1], RisingLava::Cold[1], this->lerp);
    this->bottomRect->CenterColor = Microsoft::Xna::Framework::Color::Lerp(RisingLava::Hot[2], RisingLava::Cold[2], this->lerp);
    this->bottomRect->Spikey = this->lerp * 5.f;
    this->bottomRect->UpdateMultiplier = (1.f - this->lerp) * 2.f;
    this->bottomRect->Fade = (float)(this->iceMode ? 128 : 32);
}

RisingLava::__StaticConstructor__::__StaticConstructor__()
{
    Hot = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"ff8933"), Calc::HexToColor(u"f25e29"), Calc::HexToColor(u"d01c01")});
    Cold = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"33ffe7"), Calc::HexToColor(u"4ca2eb"), Calc::HexToColor(u"0151d0")});
}

RisingLava::~RisingLava()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void RisingLava::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::RisingLava::bottomRect", this->bottomRect);
    result.Add("Celeste::RisingLava::loopSfx", this->loopSfx);
}
#endif

} // namespace Celeste
