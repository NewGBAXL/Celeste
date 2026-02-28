#include "Strawberry.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <functional>

#include "VertexLight.h"
#include "Tags.h"
#include "StrawberrySeed.h"
#include "StrawberryPoints.h"
#include "Solid.h"
#include "Session.h"
#include "SaveData.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SimpleCurve.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Alarm.h"
#include "MirrorReflection.h"
#include "Level.h"
#include "Leader.h"
#include "Input.h"
#include "GoldBerryCollectTrigger.h"
#include "GFX.h"
#include "Follower.h"
#include "FMOD/Studio/EventInstance.h"
#include "FakeWall.h"
#include "EntityData.h"
#include "DashListener.h"
#include "BloomPoint.h"
#include "Audio.h"
#include "Achievements.h"
#include "Achievement.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2633427864u, ::Celeste::Strawberry, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> Strawberry::P_Glow;
System::SharedPtr<Monocle::ParticleType> Strawberry::P_GhostGlow;
System::SharedPtr<Monocle::ParticleType> Strawberry::P_GoldGlow;
System::SharedPtr<Monocle::ParticleType> Strawberry::P_MoonGlow;
System::SharedPtr<Monocle::ParticleType> Strawberry::P_WingsBurst;

bool Strawberry::get_Winged()
{
    return pr_Winged;
}

void Strawberry::set_Winged(bool value)
{
    pr_Winged = value;
}

bool Strawberry::get_Golden()
{
    return pr_Golden;
}

void Strawberry::set_Golden(bool value)
{
    pr_Golden = value;
}

bool Strawberry::get_Moon()
{
    return pr_Moon;
}

void Strawberry::set_Moon(bool value)
{
    pr_Moon = value;
}

System::String Strawberry::get_gotSeedFlag()
{
    return System::String(u"collected_seeds_of_") + System::ObjectExt::ToString(this->ID);
}

bool Strawberry::get_IsFirstStrawberry()
{
    for (int32_t i = this->Follower->get_FollowIndex() - 1; i >= 0; i--)
    {
        System::SharedPtr<Strawberry> strawberry = System::AsCast<Celeste::Strawberry>(this->Follower->Leader->Followers->idx_get(i)->get_Entity());
        if (strawberry != nullptr && !strawberry->get_Golden())
        {
            return false;
        }
    }
    return true;
}

Strawberry::Strawberry(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, EntityID gid)
    : pr_Winged(false), pr_Golden(false), pr_Moon(false), ReturnHomeWhenLost(true), WaitingOnSeeds(false), wobble(0)
    , collectTimer(0), collected(false), isGhostBerry(false), flyingAway(false), flapSpeed(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->ID = gid;
    this->Position = (this->start = data->Position + offset);
    this->set_Winged((data->Bool(u"winged", false) || data->Name == u"memorialTextController"));
    this->set_Golden((data->Name == u"memorialTextController" || data->Name == u"goldenBerry"));
    this->set_Moon(data->Bool(u"moon", false));
    this->isGhostBerry = SaveData::Instance->CheckStrawberry(this->ID);
    Monocle::Entity::set_Depth(-100);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(14.f, 14.f, -7.f, -7.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Strawberry::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(System::MakeObject<MirrorReflection>());
    Monocle::Entity::Add(this->Follower = System::MakeObject<Celeste::Follower>(this->ID, static_cast<System::Action<>>(nullptr), static_cast<System::Action<>>(System::Delegate<void()>(&Strawberry::OnLoseLeader, this))));
    this->Follower->FollowDelay = 0.3f;
    if (this->get_Winged())
    {
        Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<DashListener>(); tmp_0->OnDash = System::Delegate<void(Microsoft::Xna::Framework::Vector2)>(&Strawberry::OnDash, this); return tmp_0; }());
    }
    if (data->Nodes != nullptr && data->Nodes->get_Length() != 0)
    {
        this->Seeds = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<StrawberrySeed>>>();
        for (int32_t i = 0; i < data->Nodes->get_Length(); i++)
        {
            this->Seeds->Add(System::MakeObject<StrawberrySeed>(System::MakeSharedPtr(this), offset + data->Nodes[i], i, this->isGhostBerry));
        }
    }
}

void Strawberry::_anonymous_method_0(System::SharedPtr<Strawberry> self, float v)
{
    this->sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + v * 0.35f);
}

void Strawberry::_anonymous_method_1(System::SharedPtr<Strawberry> self, float v)
{
    this->sprite->Rotation = v * 30.f * 0.017453292f;
}

void Strawberry::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    if (SaveData::Instance->CheckStrawberry(this->ID))
    {
        if (this->get_Moon())
        {
            this->sprite = GFX::SpriteBank->Create(u"moonghostberry");
        }
        else if (this->get_Golden())
        {
            this->sprite = GFX::SpriteBank->Create(u"goldghostberry");
        }
        else
        {
            this->sprite = GFX::SpriteBank->Create(u"ghostberry");
        }
        this->sprite->Color = Microsoft::Xna::Framework::Color::get_White() * 0.8f;
    }
    else if (this->get_Moon())
    {
        this->sprite = GFX::SpriteBank->Create(u"moonberry");
    }
    else if (this->get_Golden())
    {
        this->sprite = GFX::SpriteBank->Create(u"goldberry");
    }
    else
    {
        this->sprite = GFX::SpriteBank->Create(u"strawberry");
    }
    Monocle::Entity::Add(this->sprite);
    if (this->get_Winged())
    {
        this->sprite->Play(u"flap", false, false);
    }
    this->sprite->OnFrameChange = System::Delegate<void(System::String)>(&Strawberry::OnAnimate, this);
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.4f, 4.f, static_cast<System::Action<float>>(std::bind(&Strawberry::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    Monocle::Entity::Add(this->rotateWiggler = Wiggler::Create(0.5f, 4.f, static_cast<System::Action<float>>(std::bind(&Strawberry::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>((this->get_Golden() || this->get_Moon() || this->isGhostBerry) ? 0.5f : 1.f, 12.f));
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_White(), 1.f, 16, 24));
    Monocle::Entity::Add(this->lightTween = this->light->CreatePulseTween());
    if (this->Seeds != nullptr && this->Seeds->get_Count() > 0 && !(System::AsCast<Celeste::Level>(scene))->Session->GetFlag(this->get_gotSeedFlag()))
    {
        
        {
            auto entity_enumerator = (this->Seeds)->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                scene->Add(entity);
            }
        }
        this->Visible = false;
        this->Collidable = false;
        this->WaitingOnSeeds = true;
        this->bloom->Visible = (this->light->Visible = false);
    }
    if ((System::AsCast<Celeste::Level>(scene))->Session->BloomBaseAdd > 0.1f)
    {
        this->bloom->Alpha *= 0.5f;
    }
}

void Strawberry::Update()
{
    if (this->WaitingOnSeeds)
    {
        return;
    }
    if (!this->collected)
    {
        if (!this->get_Winged())
        {
            this->wobble += Engine::get_DeltaTime() * 4.f;
            this->sprite->set_Y((System::setter_wrap(static_cast<BloomPoint*>(this->bloom.GetPointer()), &BloomPoint::set_Y, (System::setter_wrap(static_cast<VertexLight*>(this->light.GetPointer()), &VertexLight::set_Y, (float)System::Math::Sin((double)this->wobble) * 2.f)))));
        }
        int32_t followIndex = this->Follower->get_FollowIndex();
        if (this->Follower->Leader != nullptr && this->Follower->DelayTimer <= 0.f && this->get_IsFirstStrawberry())
        {
            System::SharedPtr<Player> player = System::AsCast<Celeste::Player>(this->Follower->Leader->get_Entity());
            bool flag = false;
            if (player != nullptr && player->get_Scene() != nullptr && !player->StrawberriesBlocked)
            {
                if (this->get_Golden())
                {
                    if (player->CollideCheck<System::SharedPtr<GoldBerryCollectTrigger> >() || (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Completed)
                    {
                        flag = true;
                    }
                }
                else if (player->get_OnSafeGround() && (!this->get_Moon() || player->StateMachine->get_State() != 13))
                {
                    flag = true;
                }
            }
            if (flag)
            {
                this->collectTimer += Engine::get_DeltaTime();
                if (this->collectTimer > 0.15f)
                {
                    this->OnCollect();
                }
            }
            else
            {
                this->collectTimer = System::Math::Min(this->collectTimer, 0.f);
            }
        }
        else
        {
            if (followIndex > 0)
            {
                this->collectTimer = -0.15f;
            }
            if (this->get_Winged())
            {
                System::setter_add_wrap(static_cast<Entity*>(this), &Entity::get_Y, &Entity::set_Y, this->flapSpeed * Engine::get_DeltaTime());
                if (this->flyingAway)
                {
                    if (Monocle::Entity::get_Y() < (float)(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->get_Bounds().get_Top() - 16))
                    {
                        Monocle::Entity::RemoveSelf();
                    }
                }
                else
                {
                    this->flapSpeed = Calc::Approach(this->flapSpeed, 20.f, 170.f * Engine::get_DeltaTime());
                    if (Monocle::Entity::get_Y() < this->start.Y - 5.f)
                    {
                        Monocle::Entity::set_Y(this->start.Y - 5.f);
                    }
                    else if (Monocle::Entity::get_Y() > this->start.Y + 5.f)
                    {
                        Monocle::Entity::set_Y(this->start.Y + 5.f);
                    }
                }
            }
        }
    }
    Monocle::Entity::Update();
    if (this->Follower->Leader != nullptr && Monocle::Entity::get_Scene()->OnInterval(0.08f))
    {
        System::SharedPtr<ParticleType> type;
        if (this->isGhostBerry)
        {
            type = Strawberry::P_GhostGlow;
        }
        else if (this->get_Golden())
        {
            type = Strawberry::P_GoldGlow;
        }
        else if (this->get_Moon())
        {
            type = Strawberry::P_MoonGlow;
        }
        else
        {
            type = Strawberry::P_Glow;
        }
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesFG->Emit(type, this->Position + Calc::Range(Calc::Random, -Microsoft::Xna::Framework::Vector2::get_One() * 6.f, Microsoft::Xna::Framework::Vector2::get_One() * 6.f));
    }
}

void Strawberry::OnDash(Microsoft::Xna::Framework::Vector2 dir)
{
    if (!this->flyingAway && this->get_Winged() && !this->WaitingOnSeeds)
    {
        Monocle::Entity::set_Depth(-1000000);
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->FlyAwayRoutine(), true));
        this->flyingAway = true;
    }
}

void Strawberry::OnAnimate(System::String id)
{
    if (!this->flyingAway && id == u"flap" && this->sprite->get_CurrentAnimationFrame() % 9 == 4)
    {
        Audio::Play(u"event:/game/general/strawberry_wingflap", this->Position);
        this->flapSpeed = -50.f;
    }
    int32_t num;
    if (id == u"flap")
    {
        num = 25;
    }
    else if (this->get_Golden())
    {
        num = 30;
    }
    else if (this->get_Moon())
    {
        num = 30;
    }
    else
    {
        num = 35;
    }
    if (this->sprite->get_CurrentAnimationFrame() == num)
    {
        this->lightTween->Start();
        if (!this->collected && (Monocle::Entity::CollideCheck<System::SharedPtr<FakeWall> >() || Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >()))
        {
            Audio::Play(u"event:/game/general/strawberry_pulse", this->Position);
            Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Displacement->AddBurst(this->Position, 0.6f, 4.f, 28.f, 0.1f, nullptr, nullptr);
            return;
        }
        Audio::Play(u"event:/game/general/strawberry_pulse", this->Position);
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Displacement->AddBurst(this->Position, 0.6f, 4.f, 28.f, 0.2f, nullptr, nullptr);
    }
}

void Strawberry::OnPlayer(System::SharedPtr<Player> player)
{
    if (this->Follower->Leader == nullptr && !this->collected && !this->WaitingOnSeeds)
    {
        this->ReturnHomeWhenLost = true;
        if (this->get_Winged())
        {
            System::Details::LambdaCaptureHolder<System::SharedPtr<Level>> _lch_level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
            System::SharedPtr<Level> &level = _lch_level.GetCapture();
            this->set_Winged(false);
            this->sprite->Rate = 0.f;
            auto self = System::SharedPtr<Strawberry>(this);
            Alarm::Set(System::MakeSharedPtr(this), this->Follower->FollowDelay, static_cast<System::Action<>>(static_cast<std::function<void()>>([_lch_level, &level, self]() -> void
            {
                self->sprite->Rate = 1.f;
                self->sprite->Play(u"idle", false, false);
                level->Particles->Emit(Strawberry::P_WingsBurst, 8, self->Position + Microsoft::Xna::Framework::Vector2(8.f, 0.f), Microsoft::Xna::Framework::Vector2(4.f, 2.f));
                level->Particles->Emit(Strawberry::P_WingsBurst, 8, self->Position - Microsoft::Xna::Framework::Vector2(8.f, 0.f), Microsoft::Xna::Framework::Vector2(4.f, 2.f));
            })).template AddHeldVariable<System::Action<>>("level", level).template AddHeldVariable<System::Action<>>("self", self), Monocle::Alarm::AlarmMode::Oneshot);
        }
        if (this->get_Golden())
        {
            (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Session->GrabbedGolden = true;
        }
        Audio::Play(this->isGhostBerry ? System::String(u"event:/game/general/strawberry_blue_touch") : System::String(u"event:/game/general/strawberry_touch"), this->Position);
        player->Leader->GainFollower(this->Follower);
        this->wiggler->Start();
        Monocle::Entity::set_Depth(-1000000);
    }
}

void Strawberry::OnCollect()
{
    if (this->collected)
    {
        return;
    }
    int32_t collectIndex = 0;
    this->collected = true;
    if (this->Follower->Leader != nullptr)
    {
        System::SharedPtr<Player> player = System::AsCast<Celeste::Player>(this->Follower->Leader->get_Entity());
        collectIndex = player->StrawberryCollectIndex;
        player->StrawberryCollectIndex++;
        player->StrawberryCollectResetTimer = 2.5f;
        this->Follower->Leader->LoseFollower(this->Follower);
    }
    if (this->get_Moon())
    {
        Achievements::Register(Celeste::Achievement::WOW);
    }
    SaveData::Instance->AddStrawberry(this->ID, this->get_Golden());
    System::SharedPtr<Session> session = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Session;
    session->DoNotLoad->TryAdd(this->ID);
    session->Strawberries->TryAdd(this->ID);
    session->UpdateLevelStartDashes();
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->CollectRoutine(collectIndex), true));
}

void Strawberry::_anonymous_method_2(System::SharedPtr<Strawberry> self, System::SharedPtr<Monocle::Tween> t)
{
    this->flapSpeed = Microsoft::Xna::Framework::MathHelper::Lerp(-200.f, 0.f, t->get_Eased());
}

void Strawberry::_anonymous_method_3(System::SharedPtr<Strawberry> self, System::SharedPtr<Monocle::Tween> t)
{
    this->flapSpeed = Microsoft::Xna::Framework::MathHelper::Lerp(0.f, -200.f, t->get_Eased());
}

System::SharedPtr<System::Collections::IEnumerator> Strawberry::FlyAwayRoutine()
{
    this->rotateWiggler->Start();
    this->flapSpeed = -200.f;
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::CubeOut, 0.25f, true);
    tween->OnUpdate = std::bind(&Strawberry::_anonymous_method_2, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::Add(tween);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    Audio::Play(u"event:/game/general/strawberry_laugh", this->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    if (!this->Follower->get_HasLeader())
    {
        Audio::Play(u"event:/game/general/strawberry_flyaway", this->Position);
    }
    tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, static_cast<Ease::Easer>(nullptr), 0.5f, true);
    tween->OnUpdate = std::bind(&Strawberry::_anonymous_method_3, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::Add(tween);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Strawberry::CollectRoutine(int32_t collectIndex)
{
    System::SharedPtr<Monocle::Scene> scene = Monocle::Entity::get_Scene();
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    Monocle::Entity::set_Depth(-2000010);
    int32_t num = 0;
    if (this->get_Moon())
    {
        num = 3;
    }
    else if (this->isGhostBerry)
    {
        num = 1;
    }
    else if (this->get_Golden())
    {
        num = 2;
    }
    Audio::Play(u"event:/game/general/strawberry_get", this->Position, u"colour", (float)num, u"count", (float)collectIndex);
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    this->sprite->Play(u"collect", false, false);
    while (this->sprite->get_Animating())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Monocle::Entity::get_Scene()->Add(System::MakeObject<StrawberryPoints>(this->Position, this->isGhostBerry, collectIndex, this->get_Moon()));
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Strawberry::_anonymous_method_5(System::SharedPtr<Strawberry> self, System::SharedPtr<Monocle::Tween> f)
{
    Monocle::Entity::set_Depth(0);
}

void Strawberry::_anonymous_method_4(System::SharedPtr<Strawberry> self)
{
    Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize((this->start - this->Position));
    float num = Microsoft::Xna::Framework::Vector2::Distance(this->Position, this->start);
    float scaleFactor = Calc::ClampedMap(num, 16.f, 120.f, 16.f, 96.f);
    Microsoft::Xna::Framework::Vector2 control = this->start + vector * 16.f + Calc::Perpendicular(vector) * scaleFactor * (float)Calc::Choose(Calc::Random, 1, -1);
    System::Details::LambdaCaptureHolder<SimpleCurve> _lch_curve(this->Position, this->start, control);
    SimpleCurve &curve = _lch_curve.GetCapture();
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::SineOut, Microsoft::Xna::Framework::MathHelper::Max(num / 100.f, 0.4f), true);
    auto self = System::SharedPtr<Strawberry>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> f)>>([_lch_curve, &curve, self](System::SharedPtr<Tween> f) -> void
    {
        self->Position = curve.GetPoint(f->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("curve", curve).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    tween->OnComplete = std::bind(&Strawberry::_anonymous_method_5, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::Add(tween);
}

void Strawberry::OnLoseLeader()
{
    if (!this->collected && this->ReturnHomeWhenLost)
    {
        Alarm::Set(System::MakeSharedPtr(this), 0.15f, static_cast<System::Action<>>(std::bind(&Strawberry::_anonymous_method_4, this, System::MakeSharedPtr(this))), Monocle::Alarm::AlarmMode::Oneshot);
    }
}

void Strawberry::CollectedSeeds()
{
    this->WaitingOnSeeds = false;
    this->Visible = true;
    this->Collidable = true;
    this->bloom->Visible = (this->light->Visible = true);
    (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Session->SetFlag(this->get_gotSeedFlag(), true);
}

Strawberry::~Strawberry()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Strawberry::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Strawberry::ID", this->ID);
    result.Add("Celeste::Strawberry::Follower", this->Follower);
    result.Add("Celeste::Strawberry::Seeds", this->Seeds);
    result.Add("Celeste::Strawberry::sprite", this->sprite);
    result.Add("Celeste::Strawberry::wiggler", this->wiggler);
    result.Add("Celeste::Strawberry::rotateWiggler", this->rotateWiggler);
    result.Add("Celeste::Strawberry::bloom", this->bloom);
    result.Add("Celeste::Strawberry::light", this->light);
    result.Add("Celeste::Strawberry::lightTween", this->lightTween);
    result.Add("Celeste::Strawberry::start", this->start);
}
#endif

} // namespace Celeste
