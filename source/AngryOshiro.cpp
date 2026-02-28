#include "AngryOshiro.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/random.h>
#include <system/math.h>
#include <system/func.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>

#include "VertexLight.h"
#include "TransitionListener.h"
#include "TrailManager.h"
#include "SoundSource.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SineWave.h"
#include "Monocle/Shaker.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Circle.h"
#include "Monocle/Calc.h"
#include "Monocle/Alarm.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Distort.h"
#include "Celeste.h"
#include "Audio.h"
#include "AreaMode.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3622092954u, ::Celeste::AngryOshiro, ThisTypeBaseTypesInfo);

const int32_t AngryOshiro::StChase = 0;
const int32_t AngryOshiro::StChargeUp = 1;
const int32_t AngryOshiro::StAttack = 2;
const int32_t AngryOshiro::StDummy = 3;
const int32_t AngryOshiro::StWaiting = 4;
const int32_t AngryOshiro::StHurt = 5;
const float AngryOshiro::HitboxBackRange = 4.f;
const float AngryOshiro::minCameraOffsetX = -48.f;
const float AngryOshiro::yApproachTargetSpeed = 100.f;
System::ArrayPtr<float> AngryOshiro::ChaseWaitTimes;
const float AngryOshiro::HurtXSpeed = 100.f;
const float AngryOshiro::HurtYSpeed = 200.f;

AngryOshiro::__StaticConstructor__ AngryOshiro::s_constructor__;

float AngryOshiro::get_TargetY()
{
    System::SharedPtr<Player> entity = this->level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        return Microsoft::Xna::Framework::MathHelper::Clamp(entity->get_CenterY(), (float)(this->level->get_Bounds().get_Top() + 8), (float)(this->level->get_Bounds().get_Bottom() - 8));
    }
    return Monocle::Entity::get_Y();
}

bool AngryOshiro::get_DummyMode()
{
    return this->state->get_State() == 3;
}

void AngryOshiro::_anonymous_method_0(System::SharedPtr<AngryOshiro> self, System::String s)
{
    this->lightningVisible = false;
}

void AngryOshiro::_anonymous_method_1(System::SharedPtr<AngryOshiro> self)
{
    if (Monocle::Entity::get_X() > (float)this->level->get_Bounds().get_Left() + this->Sprite->get_Width() / 2.f)
    {
        this->Visible = false;
        return;
    }
    this->easeBackFromRightEdge = true;
}

void AngryOshiro::_anonymous_method_2(System::SharedPtr<AngryOshiro> self, float f)
{
    this->lightning->Update();
    if (this->easeBackFromRightEdge)
    {
        System::setter_sub_wrap(static_cast<Entity*>(this), &Entity::get_X, &Entity::set_X, 128.f * Engine::get_RawDeltaTime());
    }
}

AngryOshiro::AngryOshiro(Microsoft::Xna::Framework::Vector2 position, bool fromCutscene) : Entity(position)
    , lightningVisible(false), cameraXOffset(0), attackIndex(0), targetAnxiety(0), anxietySpeed(0)
    , easeBackFromRightEdge(false), fromCutscene(false), doRespawnAnim(false), leaving(false)
    , canControlTimeRate(true), hasEnteredSfx(false), yApproachSpeed(100.f), attackSpeed(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"oshiro_boss"));
    this->Sprite->Play(u"idle", false, false);
    Monocle::Entity::Add(this->lightning = GFX::SpriteBank->Create(u"oshiro_boss_lightning"));
    this->lightning->Visible = false;
    this->lightning->OnFinish = std::bind(&AngryOshiro::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::set_Collider(System::MakeObject<Circle>(14.f, 0.f, 0.f));
    Monocle::Entity::get_Collider()->Position = (this->colliderTargetPosition = Microsoft::Xna::Framework::Vector2(3.f, 4.f));
    Monocle::Entity::Add(this->sine = System::MakeObject<SineWave>(0.5f, 0.f));
    Monocle::Entity::Add(this->bounceCollider = System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&AngryOshiro::OnPlayerBounce, this)), System::MakeObject<Hitbox>(28.f, 6.f, -11.f, -11.f), nullptr));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&AngryOshiro::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::set_Depth(-12500);
    this->Visible = false;
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_White(), 1.f, 32, 64));
    Monocle::Entity::Add(this->shaker = System::MakeObject<Shaker>(false, static_cast<System::Action<Microsoft::Xna::Framework::Vector2>>(nullptr)));
    this->state = System::MakeObject<StateMachine>(10);
    this->state->SetCallbacks(0, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&AngryOshiro::ChaseUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&AngryOshiro::ChaseCoroutine, this)), static_cast<System::Action<>>(System::Delegate<void()>(&AngryOshiro::ChaseBegin, this)), static_cast<System::Action<>>(nullptr));
    this->state->SetCallbacks(1, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&AngryOshiro::ChargeUpUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&AngryOshiro::ChargeUpCoroutine, this)), static_cast<System::Action<>>(nullptr), static_cast<System::Action<>>(System::Delegate<void()>(&AngryOshiro::ChargeUpEnd, this)));
    this->state->SetCallbacks(2, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&AngryOshiro::AttackUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&AngryOshiro::AttackCoroutine, this)), static_cast<System::Action<>>(System::Delegate<void()>(&AngryOshiro::AttackBegin, this)), static_cast<System::Action<>>(System::Delegate<void()>(&AngryOshiro::AttackEnd, this)));
    this->state->SetCallbacks(3, static_cast<System::Func<int32_t>>(nullptr), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(nullptr), static_cast<System::Action<>>(nullptr), static_cast<System::Action<>>(nullptr));
    this->state->SetCallbacks(4, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&AngryOshiro::WaitingUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(nullptr), static_cast<System::Action<>>(nullptr), static_cast<System::Action<>>(nullptr));
    this->state->SetCallbacks(5, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&AngryOshiro::HurtUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(nullptr), static_cast<System::Action<>>(System::Delegate<void()>(&AngryOshiro::HurtBegin, this)), static_cast<System::Action<>>(nullptr));
    Monocle::Entity::Add(this->state);
    if (fromCutscene)
    {
        this->yApproachSpeed = 0.f;
    }
    this->fromCutscene = fromCutscene;
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<TransitionListener>(); tmp_0->OnOutBegin = std::bind(&AngryOshiro::_anonymous_method_1, this, System::MakeSharedPtr(this)); tmp_0->OnOut = std::bind(&AngryOshiro::_anonymous_method_2, this, System::MakeSharedPtr(this), std::placeholders::_1); return tmp_0; }());
    Monocle::Entity::Add(this->prechargeSfx = System::MakeObject<SoundSource>());
    Monocle::Entity::Add(this->chargeSfx = System::MakeObject<SoundSource>());
    Distort::set_AnxietyOrigin(Microsoft::Xna::Framework::Vector2(1.f, 0.5f));
}

AngryOshiro::AngryOshiro(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : AngryOshiro(data->Position + offset, false)
{
}

void AngryOshiro::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    if (this->level->Session->GetFlag(u"oshiroEnding") || (!this->level->Session->GetFlag(u"oshiro_resort_roof") && this->level->Session->Level->Equals(u"roof00")))
    {
        Monocle::Entity::RemoveSelf();
    }
    if (this->state->get_State() != 3 && !this->fromCutscene)
    {
        this->state->set_State(4);
    }
    if (!this->fromCutscene)
    {
        Monocle::Entity::set_Y(this->get_TargetY());
        this->cameraXOffset = -48.f;
        return;
    }
    this->cameraXOffset = Monocle::Entity::get_X() - this->level->Camera->Left;
}

void AngryOshiro::OnPlayer(System::SharedPtr<Player> player)
{
    if (this->state->get_State() != 5 && (Monocle::Entity::get_CenterX() < player->get_CenterX() + 4.f || this->Sprite->get_CurrentAnimationID() != u"respawn"))
    {
        player->Die(Calc::SafeNormalize((player->get_Center() - Monocle::Entity::get_Center()), Microsoft::Xna::Framework::Vector2::get_UnitX()), false, true);
    }
}

void AngryOshiro::OnPlayerBounce(System::SharedPtr<Player> player)
{
    if (this->state->get_State() == 2 && player->get_Bottom() <= Monocle::Entity::get_Top() + 6.f)
    {
        Audio::Play(u"event:/game/general/thing_booped", this->Position);
        Celeste::Celeste::Freeze(0.2f);
        player->Bounce(Monocle::Entity::get_Top() + 2.f);
        this->state->set_State(5);
        this->prechargeSfx->Stop(true);
        this->chargeSfx->Stop(true);
    }
}

void AngryOshiro::Update()
{
    Monocle::Entity::Update();
    this->Sprite->Scale.X = Calc::Approach(this->Sprite->Scale.X, 1.f, 0.6f * Engine::get_DeltaTime());
    this->Sprite->Scale.Y = Calc::Approach(this->Sprite->Scale.Y, 1.f, 0.6f * Engine::get_DeltaTime());
    if (!this->doRespawnAnim)
    {
        this->Visible = (Monocle::Entity::get_X() > (float)this->level->get_Bounds().get_Left() - Monocle::Entity::get_Width() / 2.f);
    }
    this->yApproachSpeed = Calc::Approach(this->yApproachSpeed, 100.f, 300.f * Engine::get_DeltaTime());
    if (this->state->get_State() != 3 && this->canControlTimeRate)
    {
        if (this->state->get_State() == 2 && this->attackSpeed > 200.f)
        {
            System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
            if (entity != nullptr && !entity->get_Dead() && Monocle::Entity::get_CenterX() < entity->get_CenterX() + 4.f)
            {
                Engine::TimeRate = Microsoft::Xna::Framework::MathHelper::Lerp(Calc::ClampedMap(entity->get_CenterX() - Monocle::Entity::get_CenterX(), 30.f, 80.f, 0.5f, 1.f), 1.f, Calc::ClampedMap(System::Math::Abs(entity->get_CenterY() - Monocle::Entity::get_CenterY()), 32.f, 48.f, 0.f, 1.f));
            }
            else
            {
                Engine::TimeRate = 1.f;
            }
        }
        else
        {
            Engine::TimeRate = 1.f;
        }
        Distort::set_GameRate(Calc::Approach(Distort::get_GameRate(), Calc::Map(Engine::TimeRate, 0.5f, 1.f, 0.f, 1.f), Engine::get_DeltaTime() * 8.f));
        Distort::set_Anxiety(Calc::Approach(Distort::get_Anxiety(), this->targetAnxiety, this->anxietySpeed * Engine::get_DeltaTime()));
        return;
    }
    Distort::set_GameRate(1.f);
    Distort::set_Anxiety(0.f);
}

void AngryOshiro::StopControllingTime()
{
    this->canControlTimeRate = false;
}

void AngryOshiro::Render()
{
    if (this->lightningVisible)
    {
        this->lightning->set_RenderPosition(Microsoft::Xna::Framework::Vector2(this->level->Camera->Left - 2.f, Monocle::Entity::get_Top() + 16.f));
        this->lightning->Render();
    }
    this->Sprite->Position = this->shaker->Value * 2.f;
    Monocle::Entity::Render();
}

void AngryOshiro::Leave()
{
    this->leaving = true;
}

void AngryOshiro::Squish()
{
    this->Sprite->Scale = Microsoft::Xna::Framework::Vector2(1.3f, 0.5f);
    this->shaker->ShakeFor(0.5f, false);
}

void AngryOshiro::ChaseBegin()
{
    this->Sprite->Play(u"idle", false, false);
}

int32_t AngryOshiro::ChaseUpdate()
{
    if (!this->hasEnteredSfx && this->cameraXOffset >= -16.f && !this->doRespawnAnim)
    {
        Audio::Play(u"event:/char/oshiro/boss_enter_screen", this->Position);
        this->hasEnteredSfx = true;
    }
    if (this->doRespawnAnim && this->cameraXOffset >= 0.f)
    {
        Monocle::Entity::get_Collider()->Position.X = -48.f;
        this->Visible = true;
        this->Sprite->Play(u"respawn", false, false);
        this->doRespawnAnim = false;
        if (Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >() != nullptr)
        {
            Audio::Play(u"event:/char/oshiro/boss_reform", this->Position);
        }
    }
    this->cameraXOffset = Calc::Approach(this->cameraXOffset, 20.f, 80.f * Engine::get_DeltaTime());
    Monocle::Entity::set_X(this->level->Camera->Left + this->cameraXOffset);
    Monocle::Entity::get_Collider()->Position.X = Calc::Approach(Monocle::Entity::get_Collider()->Position.X, this->colliderTargetPosition.X, Engine::get_DeltaTime() * 128.f);
    this->Collidable = this->Visible;
    if (this->level->get_Tracker()->GetEntity<System::SharedPtr<Player> >() != nullptr && this->Sprite->get_CurrentAnimationID() != u"respawn")
    {
        Monocle::Entity::set_CenterY(Calc::Approach(Monocle::Entity::get_CenterY(), this->get_TargetY(), this->yApproachSpeed * Engine::get_DeltaTime()));
    }
    return 0;
}

void AngryOshiro::_anonymous_method_3(System::SharedPtr<AngryOshiro> self)
{
    this->chargeSfx->Play(u"event:/char/oshiro/boss_charge", nullptr, 0.f);
}

System::SharedPtr<System::Collections::IEnumerator> AngryOshiro::ChaseCoroutine()
{
    if (static_cast<AreaMode>(this->level->Session->Area->Mode) != Celeste::AreaMode::Normal)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 1f;
        
    }
    else
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return AngryOshiro.ChaseWaitTimes [this.attackIndex];
        
        this->attackIndex++;
        this->attackIndex %= AngryOshiro::ChaseWaitTimes->get_Length();
    }
    this->prechargeSfx->Play(u"event:/char/oshiro/boss_precharge", nullptr, 0.f);
    this->Sprite->Play(u"charge", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.7f;
    
    if (Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >() != nullptr)
    {
        Alarm::Set(System::MakeSharedPtr(this), 0.216f, static_cast<System::Action<>>(std::bind(&AngryOshiro::_anonymous_method_3, this, System::MakeSharedPtr(this))), Monocle::Alarm::AlarmMode::Oneshot);
        this->state->set_State(1);
    }
    else
    {
        this->Sprite->Play(u"idle", false, false);
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

int32_t AngryOshiro::ChargeUpUpdate()
{
    if (this->level->OnInterval(0.05f))
    {
        this->Sprite->Position = Calc::ShakeVector(Calc::Random);
    }
    this->cameraXOffset = Calc::Approach(this->cameraXOffset, 0.f, 40.f * Engine::get_DeltaTime());
    Monocle::Entity::set_X(this->level->Camera->Left + this->cameraXOffset);
    System::SharedPtr<Player> entity = this->level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        Monocle::Entity::set_CenterY(Calc::Approach(Monocle::Entity::get_CenterY(), Microsoft::Xna::Framework::MathHelper::Clamp(entity->get_CenterY(), (float)(this->level->get_Bounds().get_Top() + 8), (float)(this->level->get_Bounds().get_Bottom() - 8)), 30.f * Engine::get_DeltaTime()));
    }
    return 1;
}

void AngryOshiro::ChargeUpEnd()
{
    this->Sprite->Position = Microsoft::Xna::Framework::Vector2::get_Zero();
}

System::SharedPtr<System::Collections::IEnumerator> AngryOshiro::ChargeUpCoroutine()
{
    Celeste::Celeste::Freeze(0.05f);
    Distort::set_Anxiety(0.3f);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    this->lightningVisible = true;
    this->lightning->Play(u"once", true, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    if (Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >() != nullptr)
    {
        this->state->set_State(2);
    }
    else
    {
        this->state->set_State(0);
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void AngryOshiro::AttackBegin()
{
    this->attackSpeed = 0.f;
    this->targetAnxiety = 0.3f;
    this->anxietySpeed = 4.f;
    this->level->DirectionalShake(Microsoft::Xna::Framework::Vector2::get_UnitX(), 0.3f);
}

void AngryOshiro::AttackEnd()
{
    this->targetAnxiety = 0.f;
    this->anxietySpeed = 0.5f;
}

int32_t AngryOshiro::AttackUpdate()
{
    System::setter_add_wrap(static_cast<Entity*>(this), &Entity::get_X, &Entity::set_X, this->attackSpeed * Engine::get_DeltaTime());
    this->attackSpeed = Calc::Approach(this->attackSpeed, 500.f, 2000.f * Engine::get_DeltaTime());
    if (Monocle::Entity::get_X() < this->level->Camera->Right + 48.f)
    {
        Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Short);
        if (Monocle::Entity::get_Scene()->OnInterval(0.05f))
        {
            TrailManager::Add(System::MakeSharedPtr(this), Microsoft::Xna::Framework::Color::get_Red() * 0.6f, 0.5f, false, false);
        }
        return 2;
    }
    if (this->leaving)
    {
        Monocle::Entity::RemoveSelf();
        return 2;
    }
    Monocle::Entity::set_X(this->level->Camera->Left + -48.f);
    this->cameraXOffset = -48.f;
    this->doRespawnAnim = true;
    this->Visible = false;
    return 0;
}

System::SharedPtr<System::Collections::IEnumerator> AngryOshiro::AttackCoroutine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->targetAnxiety = 0.f;
    this->anxietySpeed = 0.5f;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void AngryOshiro::EnterDummyMode()
{
    this->state->set_State(3);
}

void AngryOshiro::LeaveDummyMode()
{
    this->state->set_State(0);
}

int32_t AngryOshiro::WaitingUpdate()
{
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr && entity->Speed != Microsoft::Xna::Framework::Vector2::get_Zero() && entity->get_X() > (float)(this->level->get_Bounds().get_Left() + 48))
    {
        return 0;
    }
    return 4;
}

void AngryOshiro::HurtBegin()
{
    this->Sprite->Play(u"hurt", true, false);
}

int32_t AngryOshiro::HurtUpdate()
{
    System::setter_add_wrap(static_cast<Entity*>(this), &Entity::get_X, &Entity::set_X, 100.f * Engine::get_DeltaTime());
    System::setter_add_wrap(static_cast<Entity*>(this), &Entity::get_Y, &Entity::set_Y, 200.f * Engine::get_DeltaTime());
    if (Monocle::Entity::get_Top() <= (float)(this->level->get_Bounds().get_Bottom() + 20))
    {
        return 5;
    }
    if (this->leaving)
    {
        Monocle::Entity::RemoveSelf();
        return 5;
    }
    Monocle::Entity::set_X(this->level->Camera->Left + -48.f);
    this->cameraXOffset = -48.f;
    this->doRespawnAnim = true;
    this->Visible = false;
    return 0;
}

AngryOshiro::__StaticConstructor__::__StaticConstructor__()
{
    ChaseWaitTimes = System::MakeArray<float>({1.f, 2.f, 3.f, 2.f, 3.f});
}

AngryOshiro::~AngryOshiro()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AngryOshiro::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::AngryOshiro::Sprite", this->Sprite);
    result.Add("Celeste::AngryOshiro::lightning", this->lightning);
    result.Add("Celeste::AngryOshiro::light", this->light);
    result.Add("Celeste::AngryOshiro::level", this->level);
    result.Add("Celeste::AngryOshiro::sine", this->sine);
    result.Add("Celeste::AngryOshiro::state", this->state);
    result.Add("Celeste::AngryOshiro::shaker", this->shaker);
    result.Add("Celeste::AngryOshiro::bounceCollider", this->bounceCollider);
    result.Add("Celeste::AngryOshiro::colliderTargetPosition", this->colliderTargetPosition);
    result.Add("Celeste::AngryOshiro::prechargeSfx", this->prechargeSfx);
    result.Add("Celeste::AngryOshiro::chargeSfx", this->chargeSfx);
}
#endif

} // namespace Celeste
