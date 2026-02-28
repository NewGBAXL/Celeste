#include "FinalBossShot.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <system/action.h>
#include <cstdint>

#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SineWave.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "GFX.h"
#include "FinalBoss.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1590715476u, ::Celeste::FinalBossShot, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> FinalBossShot::P_Trail;
const float FinalBossShot::MoveSpeed = 100.f;
const float FinalBossShot::CantKillTime = 0.15f;
const float FinalBossShot::AppearTime = 0.1f;

FinalBossShot::FinalBossShot() : Entity(Microsoft::Xna::Framework::Vector2::get_Zero()), particleDir(0)
    , angleOffset(0), dead(false), cantKillTimer(0), appearTimer(0), hasBeenInCamera(false), sineMult(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"badeline_projectile"));
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(4.f, 4.f, -2.f, -2.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&FinalBossShot::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::set_Depth(-1000000);
    Monocle::Entity::Add(this->sine = System::MakeObject<SineWave>(1.4f, 0.f));
}

System::SharedPtr<FinalBossShot> FinalBossShot::Init(System::SharedPtr<FinalBoss> boss, System::SharedPtr<Player> target, float angleOffset /* = 0.f*/)
{
    this->boss = boss;
    this->anchor = (this->Position = boss->get_Center());
    this->target = target;
    this->angleOffset = angleOffset;
    this->dead = (this->hasBeenInCamera = false);
    this->cantKillTimer = 0.15f;
    this->appearTimer = 0.1f;
    this->sine->Reset();
    this->sineMult = 0.f;
    this->sprite->Play(u"charge", true, false);
    this->InitSpeed();
    return System::MakeSharedPtr(this);
}

System::SharedPtr<FinalBossShot> FinalBossShot::Init(System::SharedPtr<FinalBoss> boss, Microsoft::Xna::Framework::Vector2 target)
{
    this->boss = boss;
    this->anchor = (this->Position = boss->get_Center());
    this->target.reset();
    this->angleOffset = 0.f;
    this->targetPt = target;
    this->dead = (this->hasBeenInCamera = false);
    this->cantKillTimer = 0.15f;
    this->appearTimer = 0.1f;
    this->sine->Reset();
    this->sineMult = 0.f;
    this->sprite->Play(u"charge", true, false);
    this->InitSpeed();
    return System::MakeSharedPtr(this);
}

void FinalBossShot::InitSpeed()
{
    if (this->target != nullptr)
    {
        this->speed = Calc::SafeNormalize((this->target->get_Center() - Monocle::Entity::get_Center()), 100.f);
    }
    else
    {
        this->speed = Calc::SafeNormalize((this->targetPt - Monocle::Entity::get_Center()), 100.f);
    }
    if (this->angleOffset != 0.f)
    {
        this->speed = Calc::Rotate(this->speed, this->angleOffset);
    }
    this->perp = Calc::SafeNormalize(Calc::Perpendicular(this->speed));
    this->particleDir = Calc::Angle((-this->speed));
}

void FinalBossShot::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    if (this->boss->Moving)
    {
        Monocle::Entity::RemoveSelf();
    }
}

void FinalBossShot::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Removed(scene);
    this->level.reset();
}

void FinalBossShot::Update()
{
    Monocle::Entity::Update();
    if (this->appearTimer > 0.f)
    {
        this->Position = (this->anchor = this->boss->get_ShotOrigin());
        this->appearTimer -= Engine::get_DeltaTime();
        return;
    }
    if (this->cantKillTimer > 0.f)
    {
        this->cantKillTimer -= Engine::get_DeltaTime();
    }
    this->anchor += this->speed * Engine::get_DeltaTime();
    this->Position = this->anchor + this->perp * this->sineMult * this->sine->get_Value() * 3.f;
    this->sineMult = Calc::Approach(this->sineMult, 1.f, 2.f * Engine::get_DeltaTime());
    if (!this->dead)
    {
        bool flag = this->level->IsInCamera(this->Position, 8.f);
        if (flag && !this->hasBeenInCamera)
        {
            this->hasBeenInCamera = true;
        }
        else if (!flag && this->hasBeenInCamera)
        {
            this->Destroy();
        }
        if (Monocle::Entity::get_Scene()->OnInterval(0.04f))
        {
            this->level->ParticlesFG->Emit(FinalBossShot::P_Trail, 1, Monocle::Entity::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 2.f, this->particleDir);
        }
    }
}

void FinalBossShot::Render()
{
    Microsoft::Xna::Framework::Color color = this->sprite->Color;
    Microsoft::Xna::Framework::Vector2 position = this->sprite->Position;
    this->sprite->Color = Microsoft::Xna::Framework::Color::get_Black();
    this->sprite->Position = position + Microsoft::Xna::Framework::Vector2(-1.f, 0.f);
    this->sprite->Render();
    this->sprite->Position = position + Microsoft::Xna::Framework::Vector2(1.f, 0.f);
    this->sprite->Render();
    this->sprite->Position = position + Microsoft::Xna::Framework::Vector2(0.f, -1.f);
    this->sprite->Render();
    this->sprite->Position = position + Microsoft::Xna::Framework::Vector2(0.f, 1.f);
    this->sprite->Render();
    this->sprite->Color = color;
    this->sprite->Position = position;
    Monocle::Entity::Render();
}

void FinalBossShot::Destroy()
{
    this->dead = true;
    Monocle::Entity::RemoveSelf();
}

void FinalBossShot::OnPlayer(System::SharedPtr<Player> player)
{
    if (!this->dead)
    {
        if (this->cantKillTimer > 0.f)
        {
            this->Destroy();
            return;
        }
        player->Die(Calc::SafeNormalize((player->get_Center() - this->Position)), false, true);
    }
}

FinalBossShot::~FinalBossShot()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FinalBossShot::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::FinalBossShot::boss", this->boss);
    result.Add("Celeste::FinalBossShot::level", this->level);
    result.Add("Celeste::FinalBossShot::speed", this->speed);
    result.Add("Celeste::FinalBossShot::anchor", this->anchor);
    result.Add("Celeste::FinalBossShot::perp", this->perp);
    result.Add("Celeste::FinalBossShot::target", this->target);
    result.Add("Celeste::FinalBossShot::targetPt", this->targetPt);
    result.Add("Celeste::FinalBossShot::sine", this->sine);
    result.Add("Celeste::FinalBossShot::sprite", this->sprite);
}
#endif

} // namespace Celeste
