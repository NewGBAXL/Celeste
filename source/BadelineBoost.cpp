#include "BadelineBoost.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/multicast_delegate.h>
#include <system/math.h>
#include <system/diagnostics/stopwatch.h>
#include <system/details/lambda_capture_holder.h>
#include <system/default.h>
#include <system/console.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>
#include <functional>

#include "VertexLight.h"
#include "TrailManager.h"
#include "Strawberry.h"
#include "SoundSource.h"
#include "Solid.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerSprite.h"
#include "PlayerInventory.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Tween.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Circle.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Monocle/Alarm.h"
#include "Level.h"
#include "Leader.h"
#include "Input.h"
#include "Holdable.h"
#include "GFX.h"
#include "Follower.h"
#include "FMOD/Studio/EventInstance.h"
#include "FakeWall.h"
#include "Facings.h"
#include "EntityData.h"
#include "CS10_FinalLaunch.h"
#include "CollisionData.h"
#include "CameraLocker.h"
#include "BloomPoint.h"
#include "BadelineOldsite.h"
#include "BadelineDummy.h"
#include "Audio.h"

namespace Celeste
{
using Collision = System::MulticastDelegate<void(Celeste::CollisionData)>;
} // namespace Celeste


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1816609702u, ::Celeste::BadelineBoost, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> BadelineBoost::P_Ambience;
System::SharedPtr<Monocle::ParticleType> BadelineBoost::P_Move;
const float BadelineBoost::MoveSpeed = 320.f;

void BadelineBoost::_anonymous_method_0(System::SharedPtr<BadelineBoost> self, float f)
{
    this->sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + this->wiggler->get_Value() * 0.4f);
}

BadelineBoost::BadelineBoost(System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes, bool lockCamera, bool canSkip /* = false*/, bool finalCh9Boost /* = false*/, bool finalCh9GoldenBoost /* = false*/, bool finalCh9Dialog /* = false*/)
    : Entity(nodes[0]), canSkip(false), finalCh9Boost(false), finalCh9GoldenBoost(false), finalCh9Dialog(false)
    , nodeIndex(0), travelling(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-1000000);
    this->nodes = nodes;
    this->canSkip = canSkip;
    this->finalCh9Boost = finalCh9Boost;
    this->finalCh9GoldenBoost = finalCh9GoldenBoost;
    this->finalCh9Dialog = finalCh9Dialog;
    Monocle::Entity::set_Collider(System::MakeObject<Circle>(16.f, 0.f, 0.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&BadelineBoost::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"badelineBoost"));
    Monocle::Entity::Add(this->stretch = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/badelineboost/stretch")));
    this->stretch->Visible = false;
    this->stretch->CenterOrigin();
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_White(), 0.7f, 12, 20));
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(0.5f, 12.f));
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.4f, 3.f, static_cast<System::Action<float>>(std::bind(&BadelineBoost::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    if (lockCamera)
    {
        Monocle::Entity::Add(System::MakeObject<CameraLocker>(Level::CameraLockModes->BoostSequence, 0.f, 160.f));
    }
    Monocle::Entity::Add(this->relocateSfx = System::MakeObject<SoundSource>());
}

BadelineBoost::BadelineBoost(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : BadelineBoost(data->NodesWithPosition(offset), data->Bool(u"lockCamera", true), data->Bool(u"canSkip", false), data->Bool(u"finalCh9Boost", false), data->Bool(u"finalCh9GoldenBoost", false), data->Bool(u"finalCh9Dialog", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void BadelineBoost::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    if (Monocle::Entity::CollideCheck<System::SharedPtr<FakeWall> >())
    {
        Monocle::Entity::set_Depth(-12500);
    }
}

void BadelineBoost::OnPlayer(System::SharedPtr<Player> player)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->BoostRoutine(player), true));
}

System::SharedPtr<System::Collections::IEnumerator> BadelineBoost::BoostRoutine(System::SharedPtr<Player> player)
{
    System::Details::LambdaCaptureHolder<System::SharedPtr<Player>> _lch_player = player;
    System::SharedPtr<Player>& _player = _lch_player.GetCapture();
    this->holding = player;
    this->travelling = true;
    this->nodeIndex++;
    this->sprite->Visible = false;
    this->sprite->Position = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->Collidable = false;
    bool finalBoost = this->nodeIndex >= this->nodes->get_Length();
    System::Details::LambdaCaptureHolder<System::SharedPtr<Level>> _lch_level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    System::SharedPtr<Level> &level = _lch_level.GetCapture();
    bool endLevel = false;
    if (finalBoost && this->finalCh9GoldenBoost)
    {
        endLevel = true;
    }
    else
    {
        bool flag = false;
        
        {
            auto follower_enumerator = (player->Leader->Followers)->GetEnumerator();
            while (follower_enumerator->MoveNext())
            {
                auto&& follower = follower_enumerator->get_Current();
                
                System::SharedPtr<Strawberry> strawberry = System::AsCast<Celeste::Strawberry>(follower->get_Entity());
                if (strawberry != nullptr && strawberry->get_Golden())
                {
                    flag = true;
                    break;
                }
            }
        }
        endLevel = (finalBoost && this->finalCh9Boost && !flag);
    }
    System::SharedPtr<System::Diagnostics::Stopwatch> sw = System::MakeObject<System::Diagnostics::Stopwatch>();
    sw->Start();
    if (this->finalCh9Boost)
    {
        Audio::Play(u"event:/new_content/char/badeline/booster_finalfinal_part1", this->Position);
    }
    else if (!finalBoost)
    {
        Audio::Play(u"event:/char/badeline/booster_begin", this->Position);
    }
    else
    {
        Audio::Play(u"event:/char/badeline/booster_final", this->Position);
    }
    if (player->get_Holding() != nullptr)
    {
        player->Drop();
    }
    player->StateMachine->set_State(11);
    player->DummyAutoAnimate = false;
    player->DummyGravity = false;
    if (player->get_Inventory().Dashes > 1)
    {
        player->Dashes = 1;
    }
    else
    {
        player->RefillDash();
    }
    player->RefillStamina();
    player->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    int32_t num = System::Math::Sign(player->get_X() - Monocle::Entity::get_X());
    if (num == 0)
    {
        num = -1;
    }
    System::Details::LambdaCaptureHolder<System::SharedPtr<BadelineDummy>> _lch_badeline = System::MakeObject<BadelineDummy>(this->Position);
    System::SharedPtr<BadelineDummy> &badeline = _lch_badeline.GetCapture();
    Monocle::Entity::get_Scene()->Add(badeline);
    player->Facing = (Facings)(-(Facings)num);
    badeline->Sprite->Scale.X = (float)num;
    Microsoft::Xna::Framework::Vector2 playerFrom = player->Position;
    Microsoft::Xna::Framework::Vector2 playerTo = this->Position + Microsoft::Xna::Framework::Vector2((float)(num * 4), -3.f);
    Microsoft::Xna::Framework::Vector2 badelineFrom = badeline->Position;
    Microsoft::Xna::Framework::Vector2 badelineTo = this->Position + Microsoft::Xna::Framework::Vector2((float)(-(float)num * 4), 3.f);
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 0.2f)
    {
        Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2::Lerp(playerFrom, playerTo, p);
        if (player->get_Scene() != nullptr)
        {
            player->MoveToX(vector.X, static_cast<Collision>(nullptr));
        }
        if (player->get_Scene() != nullptr)
        {
            player->MoveToY(vector.Y, static_cast<Collision>(nullptr));
        }
        badeline->Position = Microsoft::Xna::Framework::Vector2::Lerp(badelineFrom, badelineTo, p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    playerFrom = System::Default<Microsoft::Xna::Framework::Vector2>();
    playerTo = System::Default<Microsoft::Xna::Framework::Vector2>();
    badelineFrom = System::Default<Microsoft::Xna::Framework::Vector2>();
    badelineTo = System::Default<Microsoft::Xna::Framework::Vector2>();
    if (finalBoost)
    {
        Microsoft::Xna::Framework::Vector2 screenSpaceFocusPoint(Calc::Clamp(player->get_X() - level->Camera->X, 120.f, 200.f), Calc::Clamp(player->get_Y() - level->Camera->Y, 60.f, 120.f));
        Monocle::Entity::Add(System::MakeObject<Coroutine>(level->ZoomTo(screenSpaceFocusPoint, 1.5f, 0.18f), true));
        Engine::TimeRate = 0.5f;
    }
    else
    {
        Audio::Play(u"event:/char/badeline/booster_throw", this->Position);
    }
    badeline->Sprite->Play(u"boost", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    if (!player->get_Dead())
    {
        player->MoveV(5.f, static_cast<Collision>(nullptr), nullptr);
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    if (endLevel)
    {
        level->TimerStopped = true;
        level->RegisterAreaComplete();
    }
    if (finalBoost && this->finalCh9Boost)
    {
        Monocle::Entity::get_Scene()->Add(System::MakeObject<CS10_FinalLaunch>(player, System::MakeSharedPtr(this), this->finalCh9Dialog));
        player->Active = false;
        badeline->Active = false;
        this->Active = false;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        player->Active = true;
        badeline->Active = true;
    }
    auto self = System::SharedPtr<BadelineBoost>(this);
    Monocle::Entity::Add(Alarm::Create(Monocle::Alarm::AlarmMode::Oneshot, static_cast<System::Action<>>(static_cast<std::function<void()>>([_lch_player, &_player, _lch_badeline, &badeline, self]() -> void
    {
        if (_player->Dashes < _player->get_Inventory().Dashes)
        {
            _player->Dashes++;
        }
        self->get_Scene()->Remove(badeline);
        (System::AsCast<Celeste::Level>(self->get_Scene()))->Displacement->AddBurst(badeline->Position, 0.25f, 8.f, 32.f, 0.5f, nullptr, nullptr);
    })).template AddHeldVariable<System::Action<>>("_player", _player).template AddHeldVariable<System::Action<>>("badeline", badeline).template AddHeldVariable<System::Action<>>("self", self), 0.15f, true));
    (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Shake(0.3f);
    this->holding.reset();
    if (!finalBoost)
    {
        player->BadelineBoostLaunch(Monocle::Entity::get_CenterX());
        System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_from = this->Position;
        Microsoft::Xna::Framework::Vector2 &from = _lch_from.GetCapture();
        System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_to = this->nodes[this->nodeIndex];
        Microsoft::Xna::Framework::Vector2 &to = _lch_to.GetCapture();
        float num2 = Microsoft::Xna::Framework::Vector2::Distance(from, to) / 320.f;
        num2 = System::Math::Min(3.f, num2);
        this->stretch->Visible = true;
        this->stretch->Rotation = Calc::Angle((to - from));
        System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::SineInOut, num2, true);
        // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
        tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_from, &from, _lch_to, &to, _lch_level, &level, self](System::SharedPtr<Tween> t) -> void
        {
            self->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, to, t->get_Eased());
            self->stretch->Scale.X = 1.f + Calc::YoYo(t->get_Eased()) * 2.f;
            self->stretch->Scale.Y = 1.f - Calc::YoYo(t->get_Eased()) * 0.75f;
            if (t->get_Eased() < 0.9f && self->get_Scene()->OnInterval(0.03f))
            {
                TrailManager::Add(self, Player::TwoDashesHairColor, 0.5f, false, false);
                level->ParticlesFG->Emit(BadelineBoost::P_Move, 1, self->get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 4.f);
            }
        })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("from", from).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("to", to).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("level", level).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
        // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
        tween->OnComplete = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_level, &level, self](System::SharedPtr<Tween> t) -> void
        {
            if (self->get_X() >= (float)level->get_Bounds().get_Right())
            {
                self->RemoveSelf();
                return;
            }
            self->travelling = false;
            self->stretch->Visible = false;
            self->sprite->Visible = true;
            self->Collidable = true;
            Audio::Play(u"event:/char/badeline/booster_reappear", self->Position);
        })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("level", level).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
        Monocle::Entity::Add(tween);
        this->relocateSfx->Play(u"event:/char/badeline/booster_relocate", nullptr, 0.f);
        Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
        level->DirectionalShake(-Microsoft::Xna::Framework::Vector2::get_UnitY(), 0.3f);
        level->Displacement->AddBurst(Monocle::Entity::get_Center(), 0.4f, 8.f, 32.f, 0.5f, nullptr, nullptr);
    }
    else
    {
        if (this->finalCh9Boost)
        {
            this->Ch9FinalBoostSfx = Audio::Play(u"event:/new_content/char/badeline/booster_finalfinal_part2", this->Position);
        }
        System::Console::WriteLine(System::String(u"TIME: ") + sw->get_ElapsedMilliseconds());
        Engine::FreezeTimer = 0.1f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        if (endLevel)
        {
            level->TimerHidden = true;
        }
        Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Long);
        level->Flash(Microsoft::Xna::Framework::Color::get_White() * 0.5f, true);
        level->DirectionalShake(-Microsoft::Xna::Framework::Vector2::get_UnitY(), 0.6f);
        level->Displacement->AddBurst(Monocle::Entity::get_Center(), 0.6f, 8.f, 64.f, 0.5f, nullptr, nullptr);
        level->ResetZoom();
        player->SummitLaunch(Monocle::Entity::get_X());
        Engine::TimeRate = 1.f;
        this->Finish();
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void BadelineBoost::Skip()
{
    this->travelling = true;
    this->nodeIndex++;
    this->Collidable = false;
    System::Details::LambdaCaptureHolder<System::SharedPtr<Level>> _lch_level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    System::SharedPtr<Level> &level = _lch_level.GetCapture();
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_from = this->Position;
    Microsoft::Xna::Framework::Vector2 &from = _lch_from.GetCapture();
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_to = this->nodes[this->nodeIndex];
    Microsoft::Xna::Framework::Vector2 &to = _lch_to.GetCapture();
    float num = Microsoft::Xna::Framework::Vector2::Distance(from, to) / 320.f;
    num = System::Math::Min(3.f, num);
    this->stretch->Visible = true;
    this->stretch->Rotation = Calc::Angle((to - from));
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::SineInOut, num, true);
    auto self = System::SharedPtr<BadelineBoost>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_from, &from, _lch_to, &to, _lch_level, &level, self](System::SharedPtr<Tween> t) -> void
    {
        self->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, to, t->get_Eased());
        self->stretch->Scale.X = 1.f + Calc::YoYo(t->get_Eased()) * 2.f;
        self->stretch->Scale.Y = 1.f - Calc::YoYo(t->get_Eased()) * 0.75f;
        if (t->get_Eased() < 0.9f && self->get_Scene()->OnInterval(0.03f))
        {
            TrailManager::Add(self, Player::TwoDashesHairColor, 0.5f, false, false);
            level->ParticlesFG->Emit(BadelineBoost::P_Move, 1, self->get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 4.f);
        }
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("from", from).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("to", to).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("level", level).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnComplete = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_level, &level, self](System::SharedPtr<Tween> t) -> void
    {
        if (self->get_X() >= (float)level->get_Bounds().get_Right())
        {
            self->RemoveSelf();
            return;
        }
        self->travelling = false;
        self->stretch->Visible = false;
        self->sprite->Visible = true;
        self->Collidable = true;
        Audio::Play(u"event:/char/badeline/booster_reappear", self->Position);
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("level", level).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    Monocle::Entity::Add(tween);
    this->relocateSfx->Play(u"event:/char/badeline/booster_relocate", nullptr, 0.f);
    level->Displacement->AddBurst(Monocle::Entity::get_Center(), 0.4f, 8.f, 32.f, 0.5f, nullptr, nullptr);
}

void BadelineBoost::Wiggle()
{
    this->wiggler->Start();
    (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Displacement->AddBurst(this->Position, 0.3f, 4.f, 16.f, 0.25f, nullptr, nullptr);
    Audio::Play(u"event:/game/general/crystalheart_pulse", this->Position);
}

void BadelineBoost::Update()
{
    if (this->sprite->Visible && Monocle::Entity::get_Scene()->OnInterval(0.05f))
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(BadelineBoost::P_Ambience, 1, Monocle::Entity::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 3.f);
    }
    if (this->holding != nullptr)
    {
        this->holding->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    }
    if (!this->travelling)
    {
        System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr)
        {
            float scaleFactor = Calc::ClampedMap((entity->get_Center() - this->Position).Length(), 16.f, 64.f, 12.f, 0.f);
            Microsoft::Xna::Framework::Vector2 value = Calc::SafeNormalize((entity->get_Center() - this->Position));
            this->sprite->Position = Calc::Approach(this->sprite->Position, value * scaleFactor, 32.f * Engine::get_DeltaTime());
            if (this->canSkip && entity->Position.X - Monocle::Entity::get_X() >= 100.f && this->nodeIndex + 1 < this->nodes->get_Length())
            {
                this->Skip();
            }
        }
    }
    this->light->Visible = (this->bloom->Visible = (this->sprite->Visible || this->stretch->Visible));
    Monocle::Entity::Update();
}

void BadelineBoost::Finish()
{
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Displacement->AddBurst(Monocle::Entity::get_Center(), 0.5f, 24.f, 96.f, 0.4f, nullptr, nullptr);
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(BadelineOldsite::P_Vanish, 12, Monocle::Entity::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 6.f);
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->CameraLockMode = Level::CameraLockModes->None;
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->CameraOffset = Microsoft::Xna::Framework::Vector2(0.f, -16.f);
    Monocle::Entity::RemoveSelf();
}

BadelineBoost::~BadelineBoost()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BadelineBoost::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::BadelineBoost::Ch9FinalBoostSfx", this->Ch9FinalBoostSfx);
    result.Add("Celeste::BadelineBoost::sprite", this->sprite);
    result.Add("Celeste::BadelineBoost::stretch", this->stretch);
    result.Add("Celeste::BadelineBoost::wiggler", this->wiggler);
    result.Add("Celeste::BadelineBoost::light", this->light);
    result.Add("Celeste::BadelineBoost::bloom", this->bloom);
    result.Add("Celeste::BadelineBoost::nodes", this->nodes);
    result.Add("Celeste::BadelineBoost::holding", this->holding);
    result.Add("Celeste::BadelineBoost::relocateSfx", this->relocateSfx);
}
#endif

} // namespace Celeste
