#include "FlyFeather.h"

#include <system/string.h>
#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "VertexLight.h"
#include "SlashFx.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SineWave.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "BloomPoint.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3281468025u, ::Celeste::FlyFeather, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> FlyFeather::P_Collect;
System::SharedPtr<Monocle::ParticleType> FlyFeather::P_Boost;
System::SharedPtr<Monocle::ParticleType> FlyFeather::P_Flying;
System::SharedPtr<Monocle::ParticleType> FlyFeather::P_Respawn;
const float FlyFeather::RespawnTime = 3.f;

void FlyFeather::_anonymous_method_0(System::SharedPtr<FlyFeather> self, float v)
{
    this->sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + v * 0.2f);
}

FlyFeather::FlyFeather(Microsoft::Xna::Framework::Vector2 position, bool shielded, bool singleUse) : Entity(position)
    , shielded(false), singleUse(false), respawnTimer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->shielded = shielded;
    this->singleUse = singleUse;
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(20.f, 20.f, -10.f, -10.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&FlyFeather::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"flyFeather"));
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(1.f, 4.f, static_cast<System::Action<float>>(std::bind(&FlyFeather::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(0.5f, 20.f));
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_White(), 1.f, 16, 48));
    Monocle::Entity::Add(this->sine = System::MakeObject<SineWave>(0.6f, 0.f)->Randomize());
    Monocle::Entity::Add(this->outline = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/flyFeather/outline")));
    this->outline->CenterOrigin();
    this->outline->Visible = false;
    this->shieldRadiusWiggle = Wiggler::Create(0.5f, 4.f, static_cast<System::Action<float>>(nullptr), false, false);
    Monocle::Entity::Add(this->shieldRadiusWiggle);
    this->moveWiggle = Wiggler::Create(0.8f, 2.f, static_cast<System::Action<float>>(nullptr), false, false);
    this->moveWiggle->StartZero = true;
    Monocle::Entity::Add(this->moveWiggle);
    this->UpdateY();
}

FlyFeather::FlyFeather(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : FlyFeather(data->Position + offset, data->Bool(u"shielded", false), data->Bool(u"singleUse", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void FlyFeather::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
}

void FlyFeather::Update()
{
    Monocle::Entity::Update();
    if (this->respawnTimer > 0.f)
    {
        this->respawnTimer -= Engine::get_DeltaTime();
        if (this->respawnTimer <= 0.f)
        {
            this->Respawn();
        }
    }
    this->UpdateY();
    this->light->Alpha = Calc::Approach(this->light->Alpha, this->sprite->Visible ? 1.f : 0.f, 4.f * Engine::get_DeltaTime());
    this->bloom->Alpha = this->light->Alpha * 0.8f;
}

void FlyFeather::Render()
{
    Monocle::Entity::Render();
    if (this->shielded && this->sprite->Visible)
    {
        Draw::Circle(this->Position + this->sprite->Position, 10.f - this->shieldRadiusWiggle->get_Value() * 2.f, Microsoft::Xna::Framework::Color::get_White(), 3);
    }
}

void FlyFeather::Respawn()
{
    if (!this->Collidable)
    {
        this->outline->Visible = false;
        this->Collidable = true;
        this->sprite->Visible = true;
        this->wiggler->Start();
        Audio::Play(u"event:/game/06_reflection/feather_reappear", this->Position);
        this->level->ParticlesFG->Emit(FlyFeather::P_Respawn, 16, this->Position, Microsoft::Xna::Framework::Vector2::get_One() * 2.f);
    }
}

void FlyFeather::UpdateY()
{
    this->sprite->set_X(0.f);
    this->sprite->set_Y((System::setter_wrap(static_cast<BloomPoint*>(this->bloom.GetPointer()), &BloomPoint::set_Y, this->sine->get_Value() * 2.f)));
    this->sprite->Position += this->moveWiggleDir * this->moveWiggle->get_Value() * -8.f;
}

void FlyFeather::OnPlayer(System::SharedPtr<Player> player)
{
    Microsoft::Xna::Framework::Vector2 speed = player->Speed;
    if (this->shielded && !player->get_DashAttacking())
    {
        player->PointBounce(Monocle::Entity::get_Center());
        this->moveWiggle->Start();
        this->shieldRadiusWiggle->Start();
        this->moveWiggleDir = Calc::SafeNormalize((Monocle::Entity::get_Center() - player->get_Center()), Microsoft::Xna::Framework::Vector2::get_UnitY());
        Audio::Play(u"event:/game/06_reflection/feather_bubble_bounce", this->Position);
        Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
        return;
    }
    bool flag = player->StateMachine->get_State() == 19;
    if (player->StartStarFly())
    {
        if (!flag)
        {
            Audio::Play(this->shielded ? System::String(u"event:/game/06_reflection/feather_bubble_get") : System::String(u"event:/game/06_reflection/feather_get"), this->Position);
        }
        else
        {
            Audio::Play(this->shielded ? System::String(u"event:/game/06_reflection/feather_bubble_renew") : System::String(u"event:/game/06_reflection/feather_renew"), this->Position);
        }
        this->Collidable = false;
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->CollectRoutine(player, speed), true));
        if (!this->singleUse)
        {
            this->outline->Visible = true;
            this->respawnTimer = 3.f;
        }
    }
}

System::SharedPtr<System::Collections::IEnumerator> FlyFeather::CollectRoutine(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 playerSpeed)
{
    this->level->Shake(0.3f);
    this->sprite->Visible = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.05f;
    
    float direction;
    if (playerSpeed != Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        direction = Calc::Angle(playerSpeed);
    }
    else
    {
        direction = Calc::Angle((this->Position - player->get_Center()));
    }
    this->level->ParticlesFG->Emit(FlyFeather::P_Collect, 10, this->Position, Microsoft::Xna::Framework::Vector2::get_One() * 6.f);
    SlashFx::Burst(this->Position, direction);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

FlyFeather::~FlyFeather()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FlyFeather::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::FlyFeather::sprite", this->sprite);
    result.Add("Celeste::FlyFeather::outline", this->outline);
    result.Add("Celeste::FlyFeather::wiggler", this->wiggler);
    result.Add("Celeste::FlyFeather::bloom", this->bloom);
    result.Add("Celeste::FlyFeather::light", this->light);
    result.Add("Celeste::FlyFeather::level", this->level);
    result.Add("Celeste::FlyFeather::sine", this->sine);
    result.Add("Celeste::FlyFeather::shieldRadiusWiggle", this->shieldRadiusWiggle);
    result.Add("Celeste::FlyFeather::moveWiggle", this->moveWiggle);
    result.Add("Celeste::FlyFeather::moveWiggleDir", this->moveWiggleDir);
}
#endif

} // namespace Celeste
