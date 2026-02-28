#include "FakeHeart.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/math.h>
#include <system/action.h>
#include <functional>

#include "VertexLight.h"
#include "SlashFx.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "MirrorReflection.h"
#include "Level.h"
#include "Input.h"
#include "HoldableCollider.h"
#include "Holdable.h"
#include "HeartGem.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Celeste.h"
#include "BloomPoint.h"
#include "Audio.h"
#include "AreaMode.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2627618920u, ::Celeste::FakeHeart, ThisTypeBaseTypesInfo);

const float FakeHeart::RespawnTime = 3.f;

FakeHeart::FakeHeart(Microsoft::Xna::Framework::Vector2 position) : Entity(position), timer(0), bounceSfxDelay(0)
    , respawnTimer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->crystalCollider = System::MakeObject<HoldableCollider>(static_cast<System::Action<System::SharedPtr<Holdable>>>(System::Delegate<void(System::SharedPtr<Holdable>)>(&FakeHeart::OnHoldable, this)), nullptr));
    Monocle::Entity::Add(System::MakeObject<MirrorReflection>());
}

FakeHeart::FakeHeart(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : FakeHeart(data->Position + offset)
{
}

void FakeHeart::_anonymous_method_0(System::SharedPtr<FakeHeart> self, System::String anim)
{
    if (this->Visible && anim == u"spin")
    {
        Audio::Play(u"event:/game/general/crystalheart_pulse", this->Position);
        this->ScaleWiggler->Start();
        (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Displacement->AddBurst(this->Position, 0.35f, 8.f, 48.f, 0.25f, nullptr, nullptr);
    }
}

void FakeHeart::_anonymous_method_1(System::SharedPtr<FakeHeart> self, float f)
{
    this->sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + f * 0.25f);
}

void FakeHeart::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    AreaMode areaMode = Calc::Choose(Calc::Random, Celeste::AreaMode::Normal, Celeste::AreaMode::BSide, Celeste::AreaMode::CSide);
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(System::String(u"heartgem") + (int32_t)areaMode));
    this->sprite->Play(u"spin", false, false);
    this->sprite->OnLoop = std::bind(&FakeHeart::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(16.f, 16.f, -8.f, -8.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&FakeHeart::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(this->ScaleWiggler = Wiggler::Create(0.5f, 4.f, static_cast<System::Action<float>>(std::bind(&FakeHeart::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(0.75f, 16.f));
    Microsoft::Xna::Framework::Color color;
    if (areaMode == Celeste::AreaMode::Normal)
    {
        color = Microsoft::Xna::Framework::Color::get_Aqua();
        this->shineParticle = HeartGem::P_BlueShine;
    }
    else if (areaMode == Celeste::AreaMode::BSide)
    {
        color = Microsoft::Xna::Framework::Color::get_Red();
        this->shineParticle = HeartGem::P_RedShine;
    }
    else
    {
        color = Microsoft::Xna::Framework::Color::get_Gold();
        this->shineParticle = HeartGem::P_GoldShine;
    }
    color = Microsoft::Xna::Framework::Color::Lerp(color, Microsoft::Xna::Framework::Color::get_White(), 0.5f);
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(color, 1.f, 32, 64));
    this->moveWiggler = Wiggler::Create(0.8f, 2.f, static_cast<System::Action<float>>(nullptr), false, false);
    this->moveWiggler->StartZero = true;
    Monocle::Entity::Add(this->moveWiggler);
}

void FakeHeart::Update()
{
    this->bounceSfxDelay -= Engine::get_DeltaTime();
    this->timer += Engine::get_DeltaTime();
    this->sprite->Position = Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)System::Math::Sin((double)(this->timer * 2.f)) * 2.f + this->moveWiggleDir * this->moveWiggler->get_Value() * -8.f;
    if (this->respawnTimer > 0.f)
    {
        this->respawnTimer -= Engine::get_DeltaTime();
        if (this->respawnTimer <= 0.f)
        {
            this->Collidable = (this->Visible = true);
            this->ScaleWiggler->Start();
        }
    }
    Monocle::Entity::Update();
    if (this->Visible && Monocle::Entity::get_Scene()->OnInterval(0.1f))
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(this->shineParticle, 1, Monocle::Entity::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 8.f);
    }
}

void FakeHeart::OnHoldable(System::SharedPtr<Holdable> h)
{
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (this->Visible && h->Dangerous(this->crystalCollider))
    {
        this->Collect(entity, Calc::Angle(h->GetSpeed()));
    }
}

void FakeHeart::OnPlayer(System::SharedPtr<Player> player)
{
    if (this->Visible && !(System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Frozen)
    {
        if (player->get_DashAttacking())
        {
            Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
            this->Collect(player, Calc::Angle(player->Speed));
            return;
        }
        if (this->bounceSfxDelay <= 0.f)
        {
            Audio::Play(u"event:/game/general/crystalheart_bounce", this->Position);
            this->bounceSfxDelay = 0.1f;
        }
        player->PointBounce(Monocle::Entity::get_Center());
        this->moveWiggler->Start();
        this->ScaleWiggler->Start();
        this->moveWiggleDir = Calc::SafeNormalize((Monocle::Entity::get_Center() - player->get_Center()), Microsoft::Xna::Framework::Vector2::get_UnitY());
        Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    }
}

void FakeHeart::Collect(System::SharedPtr<Player> player, float angle)
{
    if (this->Collidable)
    {
        this->Collidable = (this->Visible = false);
        this->respawnTimer = 3.f;
        Celeste::Celeste::Freeze(0.05f);
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Shake(0.3f);
        SlashFx::Burst(this->Position, angle);
        if (player != nullptr)
        {
            player->RefillDash();
        }
    }
}

FakeHeart::~FakeHeart()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FakeHeart::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::FakeHeart::ScaleWiggler", this->ScaleWiggler);
    result.Add("Celeste::FakeHeart::sprite", this->sprite);
    result.Add("Celeste::FakeHeart::shineParticle", this->shineParticle);
    result.Add("Celeste::FakeHeart::moveWiggler", this->moveWiggler);
    result.Add("Celeste::FakeHeart::moveWiggleDir", this->moveWiggleDir);
    result.Add("Celeste::FakeHeart::bloom", this->bloom);
    result.Add("Celeste::FakeHeart::light", this->light);
    result.Add("Celeste::FakeHeart::crystalCollider", this->crystalCollider);
}
#endif

} // namespace Celeste
