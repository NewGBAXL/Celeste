#include "TempleBigEyeball.h"

#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "TheoCrystal.h"
#include "TempleEye.h"
#include "TempleBigEyeballShockwave.h"
#include "Tags.h"
#include "PlayerSprite.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Tween.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Pooler.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Monocle/Alarm.h"
#include "Level.h"
#include "HoldableCollider.h"
#include "Holdable.h"
#include "Glitch.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Celeste.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3333207376u, ::Celeste::TempleBigEyeball::Fader, ThisTypeBaseTypesInfo);

TempleBigEyeball::Fader::Fader() : Fade(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::HUD));
}

void TempleBigEyeball::Fader::Render()
{
    Draw::Rect(-10.f, -10.f, (float)(Engine::get_Width() + 20), (float)(Engine::get_Height() + 20), Microsoft::Xna::Framework::Color::get_White() * this->Fade);
}

TempleBigEyeball::Fader::~Fader()
{
}


RTTI_INFO_IMPL_HASH(2905702662u, ::Celeste::TempleBigEyeball, ThisTypeBaseTypesInfo);

TempleBigEyeball::TempleBigEyeball(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset), triggered(false), pupilDelay(0), shockwaveTimer(0), shockwaveFlag(false)
    , pupilSpeed(40.f), bursting(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"temple_eyeball"));
    Monocle::Entity::Add(this->pupil = System::MakeObject<Image>(GFX::Game->idx_get(u"danger/templeeye/pupil")));
    this->pupil->CenterOrigin();
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(48.f, 64.f, -24.f, -32.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&TempleBigEyeball::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(System::MakeObject<HoldableCollider>(static_cast<System::Action<System::SharedPtr<Holdable>>>(System::Delegate<void(System::SharedPtr<Holdable>)>(&TempleBigEyeball::OnHoldable, this)), nullptr));
    Monocle::Entity::Add(this->bounceWiggler = Wiggler::Create(0.5f, 3.f, static_cast<System::Action<float>>(nullptr), false, false));
    Monocle::Entity::Add(this->pupilWiggler = Wiggler::Create(0.5f, 3.f, static_cast<System::Action<float>>(nullptr), false, false));
    this->shockwaveTimer = 2.f;
}

void TempleBigEyeball::OnPlayer(System::SharedPtr<Player> player)
{
    if (!this->triggered)
    {
        Audio::Play(u"event:/game/05_mirror_temple/eyewall_bounce", player->Position);
        player->ExplodeLaunch(player->get_Center() + Microsoft::Xna::Framework::Vector2::get_UnitX() * 20.f, true, false);
        player->Swat(-1);
        this->bounceWiggler->Start();
    }
}

void TempleBigEyeball::_anonymous_method_0()
{
    Audio::SetMusic(nullptr, true, true);
}

void TempleBigEyeball::OnHoldable(System::SharedPtr<Holdable> h)
{
    if (System::ObjectExt::Is<TheoCrystal>(h->get_Entity()))
    {
        System::SharedPtr<TheoCrystal> theoCrystal = System::AsCast<Celeste::TheoCrystal>(h->get_Entity());
        if (!this->triggered && theoCrystal->Speed.X > 32.f && !theoCrystal->Hold->get_IsHeld())
        {
            theoCrystal->Speed.X = -50.f;
            theoCrystal->Speed.Y = -10.f;
            this->triggered = true;
            this->bounceWiggler->Start();
            this->Collidable = false;
            Audio::SetAmbience(nullptr, true);
            Audio::Play(u"event:/game/05_mirror_temple/eyewall_destroy", this->Position);
            Alarm::Set(System::MakeSharedPtr(this), 1.3f, static_cast<System::Action<>>(&TempleBigEyeball::_anonymous_method_0), Monocle::Alarm::AlarmMode::Oneshot);
            Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Burst(), true));
        }
    }
}

System::SharedPtr<System::Collections::IEnumerator> TempleBigEyeball::Burst()
{
    this->bursting = true;
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    level->StartCutscene(System::Action<System::SharedPtr<Level>>(std::bind(&Celeste::TempleBigEyeball::OnSkip, System::WeakPtr<TempleBigEyeball>(this), std::placeholders::_1)), false, true, true);
    level->RegisterAreaComplete();
    Celeste::Celeste::Freeze(0.1f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    System::Details::LambdaCaptureHolder<float> _lch_start = Glitch::Value;
    float &start = _lch_start.GetCapture();
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, static_cast<Ease::Easer>(nullptr), 0.5f, true);
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_start, &start](System::SharedPtr<Tween> t) -> void
    {
        Glitch::Value = Microsoft::Xna::Framework::MathHelper::Lerp(start, 0.f, t->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("start", start);
    Monocle::Entity::Add(tween);
    System::SharedPtr<Player> player = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    System::SharedPtr<TheoCrystal> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<TheoCrystal> >();
    if (player != nullptr)
    {
        player->StateMachine->set_State(11);
        player->StateMachine->Locked = true;
        if (player->OnGround(1))
        {
            player->DummyAutoAnimate = false;
            player->Sprite->Play(u"shaking", false, false);
        }
    }
    Monocle::Entity::Add(System::MakeObject<Coroutine>(level->ZoomTo(entity->get_TopCenter() - level->Camera->Position, 2.f, 0.5f), true));
    Monocle::Entity::Add(System::MakeObject<Coroutine>(entity->Shatter(), true));
    
    {
        auto templeEye_enumerator = (Monocle::Entity::get_Scene()->get_Entities()->FindAll<System::SharedPtr<TempleEye> >())->GetEnumerator();
        while (templeEye_enumerator->MoveNext())
        {
            auto&& templeEye = templeEye_enumerator->get_Current();
            
            templeEye->Burst();
        }
    }
    this->sprite->Play(u"burst", false, false);
    this->pupil->Visible = false;
    level->Shake(0.4f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    if (player != nullptr && player->OnGround(1))
    {
        player->DummyAutoAnimate = false;
        player->Sprite->Play(u"shaking", false, false);
    }
    this->Visible = false;
    System::SharedPtr<TempleBigEyeball::Fader> fade = System::MakeObject<TempleBigEyeball::Fader>();
    level->Add(fade);
    while ((fade->Fade += Engine::get_DeltaTime()) < 1.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    fade.reset();
    level->EndCutscene();
    level->CompleteArea(false, false, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void TempleBigEyeball::OnSkip(System::SharedPtr<Level> level)
{
    level->CompleteArea(false, false, false);
}

void TempleBigEyeball::Update()
{
    Monocle::Entity::Update();
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        Audio::SetMusicParam(u"eye_distance", Calc::ClampedMap(entity->get_X(), (float)(System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->get_Bounds().get_Left(), Monocle::Entity::get_X(), 0.f, 1.f));
    }
    if (entity != nullptr && !this->bursting)
    {
        Glitch::Value = Calc::ClampedMap(System::Math::Abs(Monocle::Entity::get_X() - entity->get_X()), 100.f, 900.f, 0.2f, 0.f);
    }
    if (!this->triggered && this->shockwaveTimer > 0.f)
    {
        this->shockwaveTimer -= Engine::get_DeltaTime();
        if (this->shockwaveTimer <= 0.f)
        {
            if (entity != nullptr)
            {
                this->shockwaveTimer = Calc::ClampedMap(System::Math::Abs(Monocle::Entity::get_X() - entity->get_X()), 100.f, 500.f, 2.f, 3.f);
                this->shockwaveFlag = !this->shockwaveFlag;
                if (this->shockwaveFlag)
                {
                    this->shockwaveTimer -= 1.f;
                }
            }
            Monocle::Entity::get_Scene()->Add(Engine::get_Pooler()->Create<System::SharedPtr<TempleBigEyeballShockwave> >()->Init(Monocle::Entity::get_Center() + Microsoft::Xna::Framework::Vector2(50.f, 0.f)));
            this->pupilWiggler->Start();
            this->pupilTarget = Microsoft::Xna::Framework::Vector2(-1.f, 0.f);
            this->pupilSpeed = 120.f;
            this->pupilDelay = System::Math::Max(0.5f, this->pupilDelay);
        }
    }
    this->pupil->Position = Calc::Approach(this->pupil->Position, this->pupilTarget * 12.f, Engine::get_DeltaTime() * this->pupilSpeed);
    this->pupilSpeed = Calc::Approach(this->pupilSpeed, 40.f, Engine::get_DeltaTime() * 400.f);
    System::SharedPtr<TheoCrystal> entity2 = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<TheoCrystal> >();
    if (entity2 != nullptr && System::Math::Abs(Monocle::Entity::get_X() - entity2->get_X()) < 64.f && System::Math::Abs(Monocle::Entity::get_Y() - entity2->get_Y()) < 64.f)
    {
        this->pupilTarget = Calc::SafeNormalize((entity2->get_Center() - this->Position));
    }
    else if (this->pupilDelay < 0.f)
    {
        this->pupilTarget = Calc::AngleToVector(Calc::NextFloat(Calc::Random, 6.2831855f), 1.f);
        this->pupilDelay = Calc::Choose(Calc::Random, 0.2f, 1.f, 2.f);
    }
    else
    {
        this->pupilDelay -= Engine::get_DeltaTime();
    }
    if (entity != nullptr)
    {
        System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
        Audio::SetMusicParam(u"eye_distance", Calc::ClampedMap(entity->get_X(), (float)(level->get_Bounds().get_Left() + 32), Monocle::Entity::get_X() - 32.f, 1.f, 0.f));
    }
}

void TempleBigEyeball::Render()
{
    this->sprite->Scale.X = 1.f + 0.15f * this->bounceWiggler->get_Value();
    this->pupil->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + this->pupilWiggler->get_Value() * 0.15f);
    Monocle::Entity::Render();
}

TempleBigEyeball::~TempleBigEyeball()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TempleBigEyeball::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::TempleBigEyeball::sprite", this->sprite);
    result.Add("Celeste::TempleBigEyeball::pupil", this->pupil);
    result.Add("Celeste::TempleBigEyeball::pupilTarget", this->pupilTarget);
    result.Add("Celeste::TempleBigEyeball::bounceWiggler", this->bounceWiggler);
    result.Add("Celeste::TempleBigEyeball::pupilWiggler", this->pupilWiggler);
}
#endif

} // namespace Celeste
