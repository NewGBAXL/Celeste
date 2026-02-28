#include "StrawberrySeed.h"

#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "VertexLight.h"
#include "Tags.h"
#include "Strawberry.h"
#include "StaticMover.h"
#include "Solid.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Tween.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SineWave.h"
#include "Monocle/Shaker.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/ParticleSystem.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "Leader.h"
#include "Input.h"
#include "GFX.h"
#include "Follower.h"
#include "FMOD/Studio/EventInstance.h"
#include "CSGEN_StrawberrySeeds.h"
#include "BloomPoint.h"
#include "Audio.h"
#include "AreaMode.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2119907497u, ::Celeste::StrawberrySeed, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> StrawberrySeed::P_Burst;
const float StrawberrySeed::LoseDelay = 0.25f;
const float StrawberrySeed::LoseGraceTime = 0.15f;

bool StrawberrySeed::get_Collected()
{
    return this->follower->get_HasLeader() || this->finished;
}

void StrawberrySeed::_anonymous_method_0(System::SharedPtr<StrawberrySeed> self, System::SharedPtr<Platform> p)
{
    Monocle::Entity::set_Depth(-1000000);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(24.f, 24.f, -12.f, -12.f));
    this->attached = p;
    this->start = this->Position - p->Position;
}

void StrawberrySeed::_anonymous_method_1(System::SharedPtr<StrawberrySeed> self, float v)
{
    this->sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + 0.2f * v);
}

StrawberrySeed::StrawberrySeed(System::SharedPtr<Celeste::Strawberry> strawberry, Microsoft::Xna::Framework::Vector2 position, int32_t index, bool ghost)
    : Entity(position), index(0), canLoseTimer(0), loseTimer(0), finished(false), losing(false), ghost(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Strawberry = strawberry;
    Monocle::Entity::set_Depth(-100);
    this->start = this->Position;
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(12.f, 12.f, -6.f, -6.f));
    this->index = index;
    this->ghost = ghost;
    Monocle::Entity::Add(this->follower = System::MakeObject<Follower>(static_cast<System::Action<>>(System::Delegate<void()>(&StrawberrySeed::OnGainLeader, this)), static_cast<System::Action<>>(System::Delegate<void()>(&StrawberrySeed::OnLoseLeader, this))));
    this->follower->FollowDelay = 0.2f;
    this->follower->PersistentFollow = false;
    auto self = System::SharedPtr<StrawberrySeed>(this);
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<StaticMover>(); tmp_0->SolidChecker = (static_cast<std::function<bool(System::SharedPtr<Solid> s)>>([self](System::SharedPtr<Solid> s) -> bool
    {
        return s->CollideCheck(self);
    })); tmp_0->OnAttach = std::bind(&StrawberrySeed::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1); return tmp_0; }());
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&StrawberrySeed::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.5f, 4.f, static_cast<System::Action<float>>(std::bind(&StrawberrySeed::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    Monocle::Entity::Add(this->sine = System::MakeObject<SineWave>(0.5f, 0.f)->Randomize());
    Monocle::Entity::Add(this->shaker = System::MakeObject<Shaker>(false, static_cast<System::Action<Microsoft::Xna::Framework::Vector2>>(nullptr)));
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(1.f, 12.f));
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_White(), 1.f, 16, 24));
    Monocle::Entity::Add(this->lightTween = this->light->CreatePulseTween());
}

void StrawberrySeed::_anonymous_method_2(System::SharedPtr<StrawberrySeed> self, System::String s)
{
    if (this->Visible && this->sprite->get_CurrentAnimationID() == u"idle" && this->sprite->get_CurrentAnimationFrame() == 19)
    {
        Audio::Play(u"event:/game/general/seed_pulse", this->Position, u"count", (float)this->index);
        this->lightTween->Start();
        this->level->Displacement->AddBurst(this->Position, 0.6f, 8.f, 20.f, 0.2f, nullptr, nullptr);
    }
}

void StrawberrySeed::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    this->level = (System::AsCast<Celeste::Level>(scene));
    Monocle::Entity::Awake(scene);
    this->sprite = GFX::SpriteBank->Create(this->ghost ? u"ghostberrySeed" : ((static_cast<AreaMode>(this->level->Session->Area->Mode) == Celeste::AreaMode::CSide) ? System::String(u"goldberrySeed") : System::String(u"strawberrySeed")));
    this->sprite->Position = Microsoft::Xna::Framework::Vector2(this->sine->get_Value() * 2.f, this->sine->get_ValueOverTwo() * 1.f);
    Monocle::Entity::Add(this->sprite);
    if (this->ghost)
    {
        this->sprite->Color = Microsoft::Xna::Framework::Color::get_White() * 0.8f;
    }
    int32_t num = Monocle::Entity::get_Scene()->get_Tracker()->CountEntities<System::SharedPtr<StrawberrySeed> >();
    float num2 = 1.f - (float)this->index / ((float)num + 1.f);
    num2 = 0.25f + num2 * 0.75f;
    this->sprite->PlayOffset(u"idle", num2, false);
    this->sprite->OnFrameChange = std::bind(&StrawberrySeed::_anonymous_method_2, this, System::MakeSharedPtr(this), std::placeholders::_1);
    StrawberrySeed::P_Burst->Color = this->sprite->Color;
}

void StrawberrySeed::Update()
{
    Monocle::Entity::Update();
    if (!this->finished)
    {
        if (this->canLoseTimer > 0.f)
        {
            this->canLoseTimer -= Engine::get_DeltaTime();
        }
        else if (this->follower->get_HasLeader() && this->player->get_LoseShards())
        {
            this->losing = true;
        }
        if (this->losing)
        {
            if (this->loseTimer <= 0.f || this->player->Speed.Y < 0.f)
            {
                this->player->Leader->LoseFollower(this->follower);
                this->losing = false;
            }
            else if (this->player->get_LoseShards())
            {
                this->loseTimer -= Engine::get_DeltaTime();
            }
            else
            {
                this->loseTimer = 0.15f;
                this->losing = false;
            }
        }
        this->sprite->Position = Microsoft::Xna::Framework::Vector2(this->sine->get_Value() * 2.f, this->sine->get_ValueOverTwo() * 1.f) + this->shaker->Value;
        return;
    }
    this->light->Alpha = Calc::Approach(this->light->Alpha, 0.f, Engine::get_DeltaTime() * 4.f);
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
void StrawberrySeed::OnPlayer(System::SharedPtr<Player> player)
{
    Audio::Play(u"event:/game/general/seed_touch", this->Position, u"count", (float)this->index);
    this->player = player;
    player->Leader->GainFollower(this->follower);
    this->Collidable = false;
    Monocle::Entity::set_Depth(-1000000);
    bool flag = true;
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<StrawberrySeed>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<StrawberrySeed>>::Enumerator>(this->Strawberry->Seeds->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                if (!enumerator->get_Current()->follower->get_HasLeader())
                {
                    flag = false;
                }
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    if (flag)
    {
        Monocle::Entity::get_Scene()->Add(System::MakeObject<CSGEN_StrawberrySeeds>(this->Strawberry));
    }
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void StrawberrySeed::OnGainLeader()
{
    this->wiggler->Start();
    this->canLoseTimer = 0.25f;
    this->loseTimer = 0.15f;
}

void StrawberrySeed::OnLoseLeader()
{
    if (!this->finished)
    {
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->ReturnRoutine(), true));
    }
}

System::SharedPtr<System::Collections::IEnumerator> StrawberrySeed::ReturnRoutine()
{
    Audio::Play(u"event:/game/general/seed_poof", this->Position);
    this->Collidable = false;
    this->sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * 2.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.05f;
    
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    for (int32_t i = 0; i < 6; i++)
    {
        float num = Calc::NextFloat(Calc::Random, 6.2831855f);
        this->level->ParticlesFG->Emit(StrawberrySeed::P_Burst, 1, this->Position + Calc::AngleToVector(num, 4.f), Microsoft::Xna::Framework::Vector2::get_Zero(), num);
    }
    this->Visible = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f + (float)this.index * 0.1f;
    
    Audio::Play(u"event:/game/general/seed_reappear", this->Position, u"count", (float)this->index);
    this->Position = this->start;
    if (this->attached != nullptr)
    {
        this->Position += this->attached->Position;
    }
    this->shaker->ShakeFor(0.4f, false);
    this->sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One();
    this->Visible = true;
    this->Collidable = true;
    this->level->Displacement->AddBurst(this->Position, 0.2f, 8.f, 28.f, 0.2f, nullptr, nullptr);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void StrawberrySeed::OnAllCollected()
{
    this->finished = true;
    this->follower->Leader->LoseFollower(this->follower);
    Monocle::Entity::set_Depth(-2000002);
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::FrozenUpdate));
    this->wiggler->Start();
}

void StrawberrySeed::StartSpinAnimation(Microsoft::Xna::Framework::Vector2 averagePos, Microsoft::Xna::Framework::Vector2 centerPos, float angleOffset, float time)
{
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_averagePos = averagePos;
    Microsoft::Xna::Framework::Vector2& _averagePos = _lch_averagePos.GetCapture();
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_centerPos = centerPos;
    Microsoft::Xna::Framework::Vector2& _centerPos = _lch_centerPos.GetCapture();
    System::Details::LambdaCaptureHolder<float> _lch_angleOffset = angleOffset;
    float& _angleOffset = _lch_angleOffset.GetCapture();
    System::Details::LambdaCaptureHolder<float> _lch_spinLerp = 0.f;
    float &spinLerp = _lch_spinLerp.GetCapture();
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_start = this->Position;
    Microsoft::Xna::Framework::Vector2 &start = _lch_start.GetCapture();
    this->sprite->Play(u"noFlash", false, false);
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::CubeIn, time / 2.f, true);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_spinLerp, &spinLerp](System::SharedPtr<Tween> t) -> void
    {
        spinLerp = t->get_Eased();
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("spinLerp", spinLerp);
    Monocle::Entity::Add(tween);
    tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::CubeInOut, time, true);
    auto self = System::SharedPtr<StrawberrySeed>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_angleOffset, &_angleOffset, _lch_averagePos, &_averagePos, _lch_centerPos, &_centerPos, _lch_spinLerp, &spinLerp, _lch_start, &start, self](System::SharedPtr<Tween> t) -> void
    {
        float angleRadians = 1.5707964f + _angleOffset - Microsoft::Xna::Framework::MathHelper::Lerp(0.f, 32.201324f, t->get_Eased());
        Microsoft::Xna::Framework::Vector2 value = Microsoft::Xna::Framework::Vector2::Lerp(_averagePos, _centerPos, spinLerp) + Calc::AngleToVector(angleRadians, 25.f);
        self->Position = Microsoft::Xna::Framework::Vector2::Lerp(start, value, spinLerp);
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("_angleOffset", _angleOffset).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("_averagePos", _averagePos).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("_centerPos", _centerPos).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("spinLerp", spinLerp).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("start", start).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    Monocle::Entity::Add(tween);
}

void StrawberrySeed::StartCombineAnimation(Microsoft::Xna::Framework::Vector2 centerPos, float time, System::SharedPtr<Monocle::ParticleSystem> particleSystem)
{
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_centerPos = centerPos;
    Microsoft::Xna::Framework::Vector2& _centerPos = _lch_centerPos.GetCapture();
    System::Details::LambdaCaptureHolder<System::SharedPtr<ParticleSystem>> _lch_particleSystem = particleSystem;
    System::SharedPtr<ParticleSystem>& _particleSystem = _lch_particleSystem.GetCapture();
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    System::Details::LambdaCaptureHolder<float> _lch_startAngle = Calc::Angle(centerPos, position);
    float &startAngle = _lch_startAngle.GetCapture();
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::BigBackIn, time, true);
    auto self = System::SharedPtr<StrawberrySeed>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_startAngle, &startAngle, _lch_centerPos, &_centerPos, self](System::SharedPtr<Tween> t) -> void
    {
        float angleRadians = Microsoft::Xna::Framework::MathHelper::Lerp(startAngle, startAngle - 6.2831855f, Ease::CubeIn(t->get_Percent()));
        float length = Microsoft::Xna::Framework::MathHelper::Lerp(25.f, 0.f, t->get_Eased());
        self->Position = _centerPos + Calc::AngleToVector(angleRadians, length);
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("startAngle", startAngle).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("_centerPos", _centerPos).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnComplete = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_particleSystem, &_particleSystem, self](System::SharedPtr<Tween> t) -> void
    {
        self->Visible = false;
        for (int32_t i = 0; i < 6; i++)
        {
            float num = Calc::NextFloat(Calc::Random, 6.2831855f);
            _particleSystem->Emit(StrawberrySeed::P_Burst, 1, self->Position + Calc::AngleToVector(num, 4.f), Microsoft::Xna::Framework::Vector2::get_Zero(), num);
        }
        self->RemoveSelf();
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("_particleSystem", _particleSystem).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    Monocle::Entity::Add(tween);
}

StrawberrySeed::~StrawberrySeed()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void StrawberrySeed::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::StrawberrySeed::Strawberry", this->Strawberry);
    result.Add("Celeste::StrawberrySeed::sprite", this->sprite);
    result.Add("Celeste::StrawberrySeed::follower", this->follower);
    result.Add("Celeste::StrawberrySeed::wiggler", this->wiggler);
    result.Add("Celeste::StrawberrySeed::attached", this->attached);
    result.Add("Celeste::StrawberrySeed::sine", this->sine);
    result.Add("Celeste::StrawberrySeed::lightTween", this->lightTween);
    result.Add("Celeste::StrawberrySeed::light", this->light);
    result.Add("Celeste::StrawberrySeed::bloom", this->bloom);
    result.Add("Celeste::StrawberrySeed::shaker", this->shaker);
    result.Add("Celeste::StrawberrySeed::start", this->start);
    result.Add("Celeste::StrawberrySeed::player", this->player);
    result.Add("Celeste::StrawberrySeed::level", this->level);
}
#endif

} // namespace Celeste
