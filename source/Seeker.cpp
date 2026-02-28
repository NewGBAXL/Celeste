#include "Seeker.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/details/lambda_capture_holder.h>
#include <functional>

#include "VertexLight.h"
#include "TrailManager.h"
#include "TouchSwitch.h"
#include "TheoCrystal.h"
#include "TempleCrackedBlock.h"
#include "SoundSource.h"
#include "Solid.h"
#include "SeekerCollider.h"
#include "SeekerBarrier.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SineWave.h"
#include "Monocle/Shaker.h"
#include "Monocle/Scene.h"
#include "Monocle/Pooler.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Component.h"
#include "Monocle/Collider.h"
#include "Monocle/Circle.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "MirrorReflection.h"
#include "Level.h"
#include "Input.h"
#include "HoldableCollider.h"
#include "Holdable.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "DeathEffect.h"
#include "DashSwitch.h"
#include "DashCollisionResults.h"
#include "Celeste.h"
#include "Audio.h"

namespace Celeste
{
using DashCollision = System::MulticastDelegate<Celeste::DashCollisionResults(System::SharedPtr<Celeste::Player>, Microsoft::Xna::Framework::Vector2)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3876886422u, ::Celeste::Seeker::PatrolPoint, ThisTypeBaseTypesInfo);

Seeker::PatrolPoint::PatrolPoint() : Distance(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Seeker::PatrolPoint::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Seeker::PatrolPoint::Point", this->Point);
}
#endif

RTTI_INFO_IMPL_HASH(184926210u, ::Celeste::Seeker::RecoverBlast, ThisTypeBaseTypesInfo);

void Seeker::RecoverBlast::_anonymous_method_3(System::SharedPtr<Seeker::RecoverBlast> self, System::String a)
{
    Monocle::Entity::RemoveSelf();
}

void Seeker::RecoverBlast::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    Monocle::Entity::set_Depth(-199);
    if (this->sprite == nullptr)
    {
        Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"seekerShockWave"));
        this->sprite->OnLastFrame = std::bind(&Seeker::RecoverBlast::_anonymous_method_3, this, System::MakeSharedPtr(this), std::placeholders::_1);
    }
    this->sprite->Play(u"shockwave", true, false);
}

void Seeker::RecoverBlast::Spawn(Microsoft::Xna::Framework::Vector2 position)
{
    System::SharedPtr<Seeker::RecoverBlast> recoverBlast = Engine::get_Pooler()->Create<System::SharedPtr<Seeker::RecoverBlast> >();
    recoverBlast->Position = position;
    Engine::get_Scene()->Add(recoverBlast);
}

Seeker::RecoverBlast::~RecoverBlast()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Seeker::RecoverBlast::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Seeker::RecoverBlast::sprite", this->sprite);
}
#endif


RTTI_INFO_IMPL_HASH(2246097966u, ::Celeste::Seeker, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> Seeker::P_Attack;
System::SharedPtr<Monocle::ParticleType> Seeker::P_HitWall;
System::SharedPtr<Monocle::ParticleType> Seeker::P_Stomp;
System::SharedPtr<Monocle::ParticleType> Seeker::P_Regen;
System::SharedPtr<Monocle::ParticleType> Seeker::P_BreakOut;
Microsoft::Xna::Framework::Color Seeker::TrailColor;
const int32_t Seeker::StIdle = 0;
const int32_t Seeker::StPatrol = 1;
const int32_t Seeker::StSpotted = 2;
const int32_t Seeker::StAttack = 3;
const int32_t Seeker::StStunned = 4;
const int32_t Seeker::StSkidding = 5;
const int32_t Seeker::StRegenerate = 6;
const int32_t Seeker::StReturned = 7;
const int32_t Seeker::size = 12;
const int32_t Seeker::bounceWidth = 16;
const int32_t Seeker::bounceHeight = 4;
const float Seeker::Accel = 600.f;
const float Seeker::WallCollideStunThreshold = 100.f;
const float Seeker::StunXSpeed = 100.f;
const float Seeker::BounceSpeed = 200.f;
const float Seeker::SightDistSq = 25600.f;
const float Seeker::ExplodeRadius = 40.f;
const float Seeker::FarDistSq = 12544.f;
const float Seeker::IdleAccel = 200.f;
const float Seeker::IdleSpeed = 50.f;
const float Seeker::PatrolSpeed = 25.f;
const int32_t Seeker::PatrolChoices = 3;
const float Seeker::PatrolWaitTime = 0.4f;
System::ArrayPtr<Seeker::PatrolPoint> Seeker::patrolChoices;
const float Seeker::SpottedTargetSpeed = 60.f;
const float Seeker::SpottedFarSpeed = 90.f;
const float Seeker::SpottedMaxYDist = 24.f;
const float Seeker::AttackMinXDist = 16.f;
const float Seeker::SpottedLosePlayerTime = 0.6f;
const float Seeker::SpottedMinAttackTime = 0.2f;
const float Seeker::AttackWindUpSpeed = -60.f;
const float Seeker::AttackWindUpTime = 0.3f;
const float Seeker::AttackStartSpeed = 180.f;
const float Seeker::AttackTargetSpeed = 260.f;
const float Seeker::AttackAccel = 300.f;
const float Seeker::DirectionDotThreshold = 0.4f;
const int32_t Seeker::AttackTargetUpShift = 2;
const float Seeker::AttackMaxRotateRadians = 0.61086524f;
const float Seeker::StunnedAccel = 150.f;
const float Seeker::StunTime = 0.8f;
const float Seeker::SkiddingAccel = 200.f;
const float Seeker::StrongSkiddingAccel = 400.f;
const float Seeker::StrongSkiddingTime = 0.08f;

Seeker::__StaticConstructor__ Seeker::s_constructor__;

bool Seeker::get_Attacking()
{
    return this->State->get_State() == 3 && !this->attackWindUp;
}

bool Seeker::get_Spotted()
{
    return this->State->get_State() == 3 || this->State->get_State() == 2;
}

bool Seeker::get_Regenerating()
{
    return this->State->get_State() == 6;
}

Microsoft::Xna::Framework::Vector2 Seeker::get_FollowTarget()
{
    return this->lastSpottedAt - Microsoft::Xna::Framework::Vector2::get_UnitY() * 2.f;
}

void Seeker::_anonymous_method_0(System::SharedPtr<Seeker> self, System::String f)
{
    if (this->flipAnimations->Contains(f) && this->spriteFacing != this->facing)
    {
        this->spriteFacing = this->facing;
        if (this->nextSprite != nullptr)
        {
            this->sprite->Play(this->nextSprite, false, false);
            this->nextSprite.reset();
        }
    }
}

void Seeker::_anonymous_method_1(System::SharedPtr<Seeker> self, System::String last, System::String next)
{
    this->nextSprite.reset();
    this->sprite->OnLastFrame(last);
}

void Seeker::_anonymous_method_2(System::SharedPtr<Seeker> self, CollisionData d)
{
    if (!this->dead && !Celeste::Actor::TrySquishWiggle(d, 3, 3))
    {
        System::Details::LambdaCaptureHolder<System::SharedPtr<Entity>> _lch_entity = System::MakeObject<Entity>(this->Position);
        System::SharedPtr<Entity> &entity = _lch_entity.GetCapture();
        System::SharedPtr<DeathEffect> deathEffect = System::MakeObject<DeathEffect>(Microsoft::Xna::Framework::Color::get_HotPink(), System::Nullable<Microsoft::Xna::Framework::Vector2>(Celeste::Actor::get_Center() - this->Position));
        deathEffect->OnEnd = System::Action<>(static_cast<std::function<void()>>([_lch_entity, &entity]() -> void
        {
            entity->RemoveSelf();
        })).template AddHeldVariable<System::Action<>>("entity", entity);
        entity->Add(deathEffect);
        entity->set_Depth(-1000000);
        Celeste::Actor::get_Scene()->Add(entity);
        Audio::Play(u"event:/game/05_mirror_temple/seeker_death", this->Position);
        Monocle::Entity::RemoveSelf();
        this->dead = true;
    }
}

Seeker::Seeker(Microsoft::Xna::Framework::Vector2 position, System::ArrayPtr<Microsoft::Xna::Framework::Vector2> patrolPoints)
    : Actor(position), spotted(false), canSeePlayer(false), lastPathFound(false), pathIndex(0), dead(false), facing(1)
    , spriteFacing(1), patrolWaitTimer(0), spottedLosePlayerTimer(0), spottedTurnDelay(0), attackSpeed(0)
    , attackWindUp(false), strongSkid(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->flipAnimations = [&]
    {
        auto collection_0 = System::MakeObject<System::Collections::Generic::HashSet<System::String>>();
        collection_0->Add(u"flipMouth");
        collection_0->Add(u"flipEyes");
        collection_0->Add(u"skid");
        return collection_0;
    }();
    
    Celeste::Actor::set_Depth(-200);
    this->patrolPoints = patrolPoints;
    this->lastPosition = position;
    Celeste::Actor::set_Collider((this->physicsHitbox = System::MakeObject<Hitbox>(6.f, 6.f, -3.f, -3.f)));
    this->breakWallsHitbox = System::MakeObject<Hitbox>(6.f, 14.f, -3.f, -7.f);
    this->attackHitbox = System::MakeObject<Hitbox>(12.f, 8.f, -6.f, -2.f);
    this->bounceHitbox = System::MakeObject<Hitbox>(16.f, 6.f, -8.f, -8.f);
    this->pushRadius = System::MakeObject<Circle>(40.f, 0.f, 0.f);
    this->breakWallsRadius = System::MakeObject<Circle>(16.f, 0.f, 0.f);
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Seeker::OnAttackPlayer, this)), this->attackHitbox, nullptr));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Seeker::OnBouncePlayer, this)), this->bounceHitbox, nullptr));
    Monocle::Entity::Add(this->shaker = System::MakeObject<Shaker>(false, static_cast<System::Action<Microsoft::Xna::Framework::Vector2>>(nullptr)));
    Monocle::Entity::Add(this->State = System::MakeObject<StateMachine>(10));
    this->State->SetCallbacks(0, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Seeker::IdleUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Seeker::IdleCoroutine, this)), static_cast<System::Action<>>(nullptr), static_cast<System::Action<>>(nullptr));
    this->State->SetCallbacks(1, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Seeker::PatrolUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(nullptr), static_cast<System::Action<>>(System::Delegate<void()>(&Seeker::PatrolBegin, this)), static_cast<System::Action<>>(nullptr));
    this->State->SetCallbacks(2, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Seeker::SpottedUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Seeker::SpottedCoroutine, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Seeker::SpottedBegin, this)), static_cast<System::Action<>>(nullptr));
    this->State->SetCallbacks(3, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Seeker::AttackUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Seeker::AttackCoroutine, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Seeker::AttackBegin, this)), static_cast<System::Action<>>(nullptr));
    this->State->SetCallbacks(4, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Seeker::StunnedUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Seeker::StunnedCoroutine, this)), static_cast<System::Action<>>(nullptr), static_cast<System::Action<>>(nullptr));
    this->State->SetCallbacks(5, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Seeker::SkiddingUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Seeker::SkiddingCoroutine, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Seeker::SkiddingBegin, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Seeker::SkiddingEnd, this)));
    this->State->SetCallbacks(6, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Seeker::RegenerateUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Seeker::RegenerateCoroutine, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Seeker::RegenerateBegin, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Seeker::RegenerateEnd, this)));
    this->State->SetCallbacks(7, static_cast<System::Func<int32_t>>(nullptr), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Seeker::ReturnedCoroutine, this)), static_cast<System::Action<>>(nullptr), static_cast<System::Action<>>(nullptr));
    this->onCollideH = System::Delegate<void(CollisionData)>(&Seeker::OnCollideH, this);
    this->onCollideV = System::Delegate<void(CollisionData)>(&Seeker::OnCollideV, this);
    Monocle::Entity::Add(this->idleSineX = System::MakeObject<SineWave>(0.5f, 0.f));
    Monocle::Entity::Add(this->idleSineY = System::MakeObject<SineWave>(0.7f, 0.f));
    Monocle::Entity::Add(this->Light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_White(), 1.f, 32, 64));
    Monocle::Entity::Add(this->theo = System::MakeObject<HoldableCollider>(static_cast<System::Action<System::SharedPtr<Holdable>>>(System::Delegate<void(System::SharedPtr<Holdable>)>(&Seeker::OnHoldable, this)), this->attackHitbox));
    Monocle::Entity::Add(System::MakeObject<MirrorReflection>());
    this->path = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>();
    this->IgnoreJumpThrus = true;
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"seeker"));
    this->sprite->OnLastFrame = std::bind(&Seeker::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    this->sprite->OnChange = std::bind(&Seeker::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1, std::placeholders::_2);
    this->SquishCallback = std::bind(&Seeker::_anonymous_method_2, this, System::MakeSharedPtr(this), std::placeholders::_1);
    this->scaleWiggler = Wiggler::Create(0.8f, 2.f, static_cast<System::Action<float>>(nullptr), false, false);
    Monocle::Entity::Add(this->scaleWiggler);
    Monocle::Entity::Add(this->boopedSfx = System::MakeObject<SoundSource>());
    Monocle::Entity::Add(this->aggroSfx = System::MakeObject<SoundSource>());
    Monocle::Entity::Add(this->reviveSfx = System::MakeObject<SoundSource>());
}

Seeker::Seeker(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Seeker(data->Position + offset, data->NodesOffset(offset))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void Seeker::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->random = System::MakeObject<System::Random>(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->LevelData->LoadSeed);
}

void Seeker::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    System::SharedPtr<Player> entity = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity == nullptr || Celeste::Actor::get_X() == entity->get_X())
    {
        this->SnapFacing(1.f);
        return;
    }
    this->SnapFacing((float)System::Math::Sign(entity->get_X() - Celeste::Actor::get_X()));
}

bool Seeker::IsRiding(System::SharedPtr<JumpThru> jumpThru)
{
    return false;
}

bool Seeker::IsRiding(System::SharedPtr<Solid> solid)
{
    return false;
}

void Seeker::OnAttackPlayer(System::SharedPtr<Player> player)
{
    if (this->State->get_State() != 4)
    {
        player->Die(Calc::SafeNormalize((player->get_Center() - this->Position)), false, true);
        return;
    }
    System::SharedPtr<Monocle::Collider> collider = Celeste::Actor::get_Collider();
    Celeste::Actor::set_Collider(this->bounceHitbox);
    player->PointBounce(Celeste::Actor::get_Center());
    this->Speed = Calc::SafeNormalize((Celeste::Actor::get_Center() - player->get_Center()), 100.f);
    this->scaleWiggler->Start();
    Celeste::Actor::set_Collider(collider);
}

void Seeker::OnBouncePlayer(System::SharedPtr<Player> player)
{
    System::SharedPtr<Monocle::Collider> collider = Celeste::Actor::get_Collider();
    Celeste::Actor::set_Collider(this->attackHitbox);
    if (Monocle::Entity::CollideCheck(player))
    {
        this->OnAttackPlayer(player);
    }
    else
    {
        player->Bounce(Celeste::Actor::get_Top());
        this->GotBouncedOn(player);
    }
    Celeste::Actor::set_Collider(collider);
}

void Seeker::GotBouncedOn(System::SharedPtr<Monocle::Entity> entity)
{
    Celeste::Celeste::Freeze(0.15f);
    this->Speed = Calc::SafeNormalize((Celeste::Actor::get_Center() - entity->get_Center()), 200.f);
    this->State->set_State(6);
    this->sprite->Scale = Microsoft::Xna::Framework::Vector2(1.4f, 0.6f);
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(Seeker::P_Stomp, 8, Celeste::Actor::get_Center() - Microsoft::Xna::Framework::Vector2::get_UnitY() * 5.f, Microsoft::Xna::Framework::Vector2(6.f, 3.f));
}

void Seeker::HitSpring()
{
    this->Speed.Y = -150.f;
}

bool Seeker::CanSeePlayer(System::SharedPtr<Player> player)
{
    if (player == nullptr)
    {
        return false;
    }
    if (this->State->get_State() != 2 && !Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->InsideCamera(Celeste::Actor::get_Center(), 0.f) && Microsoft::Xna::Framework::Vector2::DistanceSquared(Celeste::Actor::get_Center(), player->get_Center()) > 25600.f)
    {
        return false;
    }
    Microsoft::Xna::Framework::Vector2 value = Calc::SafeNormalize(Calc::Perpendicular((player->get_Center() - Celeste::Actor::get_Center())), 2.f);
    return !Celeste::Actor::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Celeste::Actor::get_Center() + value, player->get_Center() + value) && !Celeste::Actor::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Celeste::Actor::get_Center() - value, player->get_Center() - value);
}

void Seeker::Update()
{
    this->Light->Alpha = Calc::Approach(this->Light->Alpha, 1.f, Engine::get_DeltaTime() * 2.f);
    
    {
        auto entity_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<SeekerBarrier> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            entity->Collidable = true;
        }
    }
    this->sprite->Scale.X = Calc::Approach(this->sprite->Scale.X, 1.f, 2.f * Engine::get_DeltaTime());
    this->sprite->Scale.Y = Calc::Approach(this->sprite->Scale.Y, 1.f, 2.f * Engine::get_DeltaTime());
    if (this->State->get_State() == 6)
    {
        this->canSeePlayer = false;
    }
    else
    {
        System::SharedPtr<Player> entity2 = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        this->canSeePlayer = this->CanSeePlayer(entity2);
        if (this->canSeePlayer)
        {
            this->spotted = true;
            this->lastSpottedAt = entity2->get_Center();
        }
    }
    if (this->lastPathTo != this->lastSpottedAt)
    {
        this->lastPathTo = this->lastSpottedAt;
        this->pathIndex = 0;
        this->lastPathFound = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Pathfinder->Find(this->path, Celeste::Actor::get_Center(), this->get_FollowTarget(), true, false);
    }
    Celeste::Actor::Update();
    this->lastPosition = this->Position;
    Celeste::Actor::MoveH(this->Speed.X * Engine::get_DeltaTime(), this->onCollideH, nullptr);
    Celeste::Actor::MoveV(this->Speed.Y * Engine::get_DeltaTime(), this->onCollideV, nullptr);
    System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    if (Celeste::Actor::get_Left() < (float)level->get_Bounds().get_Left() && this->Speed.X < 0.f)
    {
        Celeste::Actor::set_Left((float)level->get_Bounds().get_Left());
        this->onCollideH(CollisionData::Empty);
    }
    else if (Celeste::Actor::get_Right() > (float)level->get_Bounds().get_Right() && this->Speed.X > 0.f)
    {
        Celeste::Actor::set_Right((float)level->get_Bounds().get_Right());
        this->onCollideH(CollisionData::Empty);
    }
    if (Celeste::Actor::get_Top() < (float)(level->get_Bounds().get_Top() + -8) && this->Speed.Y < 0.f)
    {
        Celeste::Actor::set_Top((float)(level->get_Bounds().get_Top() + -8));
        this->onCollideV(CollisionData::Empty);
    }
    else if (Celeste::Actor::get_Bottom() > (float)level->get_Bounds().get_Bottom() && this->Speed.Y > 0.f)
    {
        Celeste::Actor::set_Bottom((float)level->get_Bounds().get_Bottom());
        this->onCollideV(CollisionData::Empty);
    }
    
    {
        auto component_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<SeekerCollider> >())->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            (System::ExplicitCast<Celeste::SeekerCollider>(component))->Check(System::MakeSharedPtr(this));
        }
    }
    if (this->State->get_State() == 3 && this->Speed.X > 0.f)
    {
        this->bounceHitbox->set_Width(16.f);
        this->bounceHitbox->Position.X = -10.f;
    }
    else if (this->State->get_State() == 3 && this->Speed.Y < 0.f)
    {
        this->bounceHitbox->set_Width(16.f);
        this->bounceHitbox->Position.X = -6.f;
    }
    else
    {
        this->bounceHitbox->set_Width(12.f);
        this->bounceHitbox->Position.X = -6.f;
    }
    
    {
        auto entity3_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<SeekerBarrier> >())->GetEnumerator();
        while (entity3_enumerator->MoveNext())
        {
            auto&& entity3 = entity3_enumerator->get_Current();
            
            entity3->Collidable = false;
        }
    }
}

void Seeker::TurnFacing(float dir, System::String gotoSprite /* = nullptr*/)
{
    if (dir != 0.f)
    {
        this->facing = System::Math::Sign(dir);
    }
    if (this->spriteFacing != this->facing)
    {
        if (this->State->get_State() == 5)
        {
            this->sprite->Play(u"skid", false, false);
        }
        else if (this->State->get_State() == 3 || this->State->get_State() == 2)
        {
            this->sprite->Play(u"flipMouth", false, false);
        }
        else
        {
            this->sprite->Play(u"flipEyes", false, false);
        }
        this->nextSprite = gotoSprite;
        return;
    }
    if (gotoSprite != nullptr)
    {
        this->sprite->Play(gotoSprite, false, false);
    }
}

void Seeker::SnapFacing(float dir)
{
    if (dir != 0.f)
    {
        this->spriteFacing = (this->facing = System::Math::Sign(dir));
    }
}

void Seeker::OnHoldable(System::SharedPtr<Holdable> holdable)
{
    if (this->State->get_State() != 6 && holdable->Dangerous(this->theo))
    {
        holdable->HitSeeker(System::MakeSharedPtr(this));
        this->State->set_State(4);
        this->Speed = Calc::SafeNormalize((Celeste::Actor::get_Center() - holdable->get_Entity()->get_Center()), 120.f);
        this->scaleWiggler->Start();
        return;
    }
    if ((this->State->get_State() == 3 || this->State->get_State() == 5) && holdable->get_IsHeld())
    {
        holdable->Swat(this->theo, System::Math::Sign(this->Speed.X));
        this->State->set_State(4);
        this->Speed = Calc::SafeNormalize((Celeste::Actor::get_Center() - holdable->get_Entity()->get_Center()), 120.f);
        this->scaleWiggler->Start();
    }
}

void Seeker::Render()
{
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    this->Position += this->shaker->Value;
    Microsoft::Xna::Framework::Vector2 scale = this->sprite->Scale;
    this->sprite->Scale *= 1.f - 0.3f * this->scaleWiggler->get_Value();
    System::SharedPtr<Sprite> sprite = this->sprite;
    sprite->Scale.X = sprite->Scale.X * (float)this->spriteFacing;
    Monocle::Entity::Render();
    this->Position = position;
    this->sprite->Scale = scale;
}

void Seeker::DebugRender(System::SharedPtr<Monocle::Camera> camera)
{
    System::SharedPtr<Monocle::Collider> collider = Celeste::Actor::get_Collider();
    Celeste::Actor::set_Collider(this->attackHitbox);
    this->attackHitbox->Render(camera, Microsoft::Xna::Framework::Color::get_Red());
    Celeste::Actor::set_Collider(this->bounceHitbox);
    this->bounceHitbox->Render(camera, Microsoft::Xna::Framework::Color::get_Aqua());
    Celeste::Actor::set_Collider(collider);
}

void Seeker::SlammedIntoWall(CollisionData data)
{
    float direction;
    float x;
    if (data.Direction.X > 0.f)
    {
        direction = 3.1415927f;
        x = Celeste::Actor::get_Right();
    }
    else
    {
        direction = 0.f;
        x = Celeste::Actor::get_Left();
    }
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(Seeker::P_HitWall, 12, Microsoft::Xna::Framework::Vector2(x, Celeste::Actor::get_Y()), Microsoft::Xna::Framework::Vector2::get_UnitY() * 4.f, direction);
    if (System::ObjectExt::Is<DashSwitch>(data.Hit))
    {
        (System::AsCast<Celeste::DashSwitch>(data.Hit))->OnDashCollide(nullptr, Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)System::Math::Sign(this->Speed.X));
    }
    Celeste::Actor::set_Collider(this->breakWallsHitbox);
    
    {
        auto entity_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<TempleCrackedBlock> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<TempleCrackedBlock> templeCrackedBlock = System::ExplicitCast<Celeste::TempleCrackedBlock>(entity);
            if (Monocle::Entity::CollideCheck(templeCrackedBlock, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)System::Math::Sign(this->Speed.X)))
            {
                templeCrackedBlock->Break(Celeste::Actor::get_Center());
            }
        }
    }
    Celeste::Actor::set_Collider(this->physicsHitbox);
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->DirectionalShake(Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)System::Math::Sign(this->Speed.X), 0.3f);
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    this->Speed.X = (float)System::Math::Sign(this->Speed.X) * -100.f;
    this->Speed.Y = this->Speed.Y * 0.4f;
    this->sprite->Scale.X = 0.6f;
    this->sprite->Scale.Y = 1.4f;
    this->shaker->ShakeFor(0.5f, false);
    this->scaleWiggler->Start();
    this->State->set_State(4);
    if (System::ObjectExt::Is<SeekerBarrier>(data.Hit))
    {
        (System::AsCast<Celeste::SeekerBarrier>(data.Hit))->OnReflectSeeker();
        Audio::Play(u"event:/game/05_mirror_temple/seeker_hit_lightwall", this->Position);
        return;
    }
    Audio::Play(u"event:/game/05_mirror_temple/seeker_hit_normal", this->Position);
}

void Seeker::OnCollideH(CollisionData data)
{
    if (this->State->get_State() == 3 && data.Hit != nullptr)
    {
        int32_t num = System::Math::Sign(this->Speed.X);
        if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2((float)num, 4.f)) && !Celeste::Actor::MoveVExact(4, static_cast<Collision>(nullptr), nullptr))
        {
            return;
        }
        if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2((float)num, -4.f)) && !Celeste::Actor::MoveVExact(-4, static_cast<Collision>(nullptr), nullptr))
        {
            return;
        }
    }
    if ((this->State->get_State() == 3 || this->State->get_State() == 5) && System::Math::Abs(this->Speed.X) >= 100.f)
    {
        this->SlammedIntoWall(data);
        return;
    }
    this->Speed.X = this->Speed.X * -0.2f;
}

void Seeker::OnCollideV(CollisionData data)
{
    if (this->State->get_State() == 3)
    {
        this->Speed.Y = this->Speed.Y * -0.6f;
        return;
    }
    this->Speed.Y = this->Speed.Y * -0.2f;
}

void Seeker::CreateTrail()
{
    Microsoft::Xna::Framework::Vector2 scale = this->sprite->Scale;
    this->sprite->Scale *= 1.f - 0.3f * this->scaleWiggler->get_Value();
    System::SharedPtr<Sprite> sprite = this->sprite;
    sprite->Scale.X = sprite->Scale.X * (float)this->spriteFacing;
    TrailManager::Add(System::MakeSharedPtr(this), Seeker::TrailColor, 0.5f, false, false);
    this->sprite->Scale = scale;
}

int32_t Seeker::IdleUpdate()
{
    if (this->canSeePlayer)
    {
        return 2;
    }
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2::get_Zero();
    if (this->spotted && Microsoft::Xna::Framework::Vector2::DistanceSquared(Celeste::Actor::get_Center(), this->get_FollowTarget()) > 64.f)
    {
        float speedMagnitude = this->GetSpeedMagnitude(50.f);
        if (this->lastPathFound)
        {
            vector = this->GetPathSpeed(speedMagnitude);
        }
        else
        {
            vector = Calc::SafeNormalize((this->get_FollowTarget() - Celeste::Actor::get_Center()), speedMagnitude);
        }
    }
    if (vector == Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        vector.X = this->idleSineX->get_Value() * 6.f;
        vector.Y = this->idleSineY->get_Value() * 6.f;
    }
    this->Speed = Calc::Approach(this->Speed, vector, 200.f * Engine::get_DeltaTime());
    if (this->Speed.LengthSquared() > 400.f)
    {
        this->TurnFacing(this->Speed.X, nullptr);
    }
    if (this->spriteFacing == this->facing)
    {
        this->sprite->Play(u"idle", false, false);
    }
    return 0;
}

System::SharedPtr<System::Collections::IEnumerator> Seeker::IdleCoroutine()
{
    if (this->patrolPoints != nullptr && this->patrolPoints->get_Length() != 0 && this->spotted)
    {
        while (Microsoft::Xna::Framework::Vector2::DistanceSquared(Celeste::Actor::get_Center(), this->get_FollowTarget()) > 64.f)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.3f;
        
        this->State->set_State(1);
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

Microsoft::Xna::Framework::Vector2 Seeker::GetPathSpeed(float magnitude)
{
    if (this->pathIndex >= this->path->get_Count())
    {
        return Microsoft::Xna::Framework::Vector2::get_Zero();
    }
    if (Microsoft::Xna::Framework::Vector2::DistanceSquared(Celeste::Actor::get_Center(), this->path->idx_get(this->pathIndex)) < 36.f)
    {
        this->pathIndex++;
        return this->GetPathSpeed(magnitude);
    }
    return Calc::SafeNormalize((this->path->idx_get(this->pathIndex) - Celeste::Actor::get_Center()), magnitude);
}

float Seeker::GetSpeedMagnitude(float baseMagnitude)
{
    System::SharedPtr<Player> entity = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity == nullptr)
    {
        return baseMagnitude;
    }
    if (Microsoft::Xna::Framework::Vector2::DistanceSquared(Celeste::Actor::get_Center(), entity->get_Center()) > 12544.f)
    {
        return baseMagnitude * 3.f;
    }
    return baseMagnitude * 1.5f;
}

void Seeker::PatrolBegin()
{
    this->State->set_State(this->ChoosePatrolTarget());
    this->patrolWaitTimer = 0.f;
}

int32_t Seeker::PatrolUpdate()
{
    if (this->canSeePlayer)
    {
        return 2;
    }
    if (this->patrolWaitTimer > 0.f)
    {
        this->patrolWaitTimer -= Engine::get_DeltaTime();
        if (this->patrolWaitTimer <= 0.f)
        {
            return this->ChoosePatrolTarget();
        }
    }
    else if (Microsoft::Xna::Framework::Vector2::DistanceSquared(Celeste::Actor::get_Center(), this->lastSpottedAt) < 144.f)
    {
        this->patrolWaitTimer = 0.4f;
    }
    float speedMagnitude = this->GetSpeedMagnitude(25.f);
    Microsoft::Xna::Framework::Vector2 target;
    if (this->lastPathFound)
    {
        target = this->GetPathSpeed(speedMagnitude);
    }
    else
    {
        target = Calc::SafeNormalize((this->get_FollowTarget() - Celeste::Actor::get_Center()), speedMagnitude);
    }
    this->Speed = Calc::Approach(this->Speed, target, 600.f * Engine::get_DeltaTime());
    if (this->Speed.LengthSquared() > 100.f)
    {
        this->TurnFacing(this->Speed.X, nullptr);
    }
    if (this->spriteFacing == this->facing)
    {
        this->sprite->Play(u"search", false, false);
    }
    return 1;
}

int32_t Seeker::ChoosePatrolTarget()
{
    System::SharedPtr<Player> entity = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity == nullptr)
    {
        return 0;
    }
    for (int32_t i = 0; i < 3; i++)
    {
        Seeker::patrolChoices[i].Distance = 0.f;
    }
    int32_t num = 0;
    
    {
        for (Microsoft::Xna::Framework::Vector2 vector : this->patrolPoints)
        {
            if (Microsoft::Xna::Framework::Vector2::DistanceSquared(Celeste::Actor::get_Center(), vector) >= 576.f)
            {
                float num2 = Microsoft::Xna::Framework::Vector2::DistanceSquared(vector, entity->get_Center());
                for (int32_t k = 0; k < 3; k++)
                {
                    if (num2 < Seeker::patrolChoices[k].Distance || Seeker::patrolChoices[k].Distance <= 0.f)
                    {
                        num++;
                        for (int32_t l = 2; l > k; l--)
                        {
                            Seeker::patrolChoices[l].Distance = Seeker::patrolChoices[l - 1].Distance;
                            Seeker::patrolChoices[l].Point = Seeker::patrolChoices[l - 1].Point;
                        }
                        Seeker::patrolChoices[k].Distance = num2;
                        Seeker::patrolChoices[k].Point = vector;
                        break;
                    }
                }
            }
        }
        
    }
    if (num <= 0)
    {
        return 0;
    }
    this->lastSpottedAt = Seeker::patrolChoices[this->random->Next(System::Math::Min(3, num))].Point;
    this->lastPathTo = this->lastSpottedAt;
    this->pathIndex = 0;
    this->lastPathFound = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Pathfinder->Find(this->path, Celeste::Actor::get_Center(), this->get_FollowTarget(), true, false);
    return 1;
}

void Seeker::SpottedBegin()
{
    this->aggroSfx->Play(u"event:/game/05_mirror_temple/seeker_aggro", nullptr, 0.f);
    System::SharedPtr<Player> entity = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        this->TurnFacing(entity->get_X() - Celeste::Actor::get_X(), u"spot");
    }
    this->spottedLosePlayerTimer = 0.6f;
    this->spottedTurnDelay = 1.f;
}

int32_t Seeker::SpottedUpdate()
{
    if (!this->canSeePlayer)
    {
        this->spottedLosePlayerTimer -= Engine::get_DeltaTime();
        if (this->spottedLosePlayerTimer < 0.f)
        {
            return 0;
        }
    }
    else
    {
        this->spottedLosePlayerTimer = 0.6f;
    }
    float speedMagnitude = this->GetSpeedMagnitude(60.f);
    Microsoft::Xna::Framework::Vector2 vector;
    if (this->lastPathFound)
    {
        vector = this->GetPathSpeed(speedMagnitude);
    }
    else
    {
        vector = Calc::SafeNormalize((this->get_FollowTarget() - Celeste::Actor::get_Center()), speedMagnitude);
    }
    if (Microsoft::Xna::Framework::Vector2::DistanceSquared(Celeste::Actor::get_Center(), this->get_FollowTarget()) < 2500.f && Celeste::Actor::get_Y() < this->get_FollowTarget().Y)
    {
        float num = Calc::Angle(vector);
        if (Celeste::Actor::get_Y() < this->get_FollowTarget().Y - 2.f)
        {
            num = Calc::AngleLerp(num, 1.5707964f, 0.5f);
        }
        else if (Celeste::Actor::get_Y() > this->get_FollowTarget().Y + 2.f)
        {
            num = Calc::AngleLerp(num, -1.5707964f, 0.5f);
        }
        vector = Calc::AngleToVector(num, 60.f);
        Microsoft::Xna::Framework::Vector2 value = Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)System::Math::Sign(Celeste::Actor::get_X() - this->lastSpottedAt.X) * 48.f;
        if (System::Math::Abs(Celeste::Actor::get_X() - this->lastSpottedAt.X) < 36.f && !Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + value) && !Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->lastSpottedAt + value))
        {
            vector.X = (float)(System::Math::Sign(Celeste::Actor::get_X() - this->lastSpottedAt.X) * 60);
        }
    }
    this->Speed = Calc::Approach(this->Speed, vector, 600.f * Engine::get_DeltaTime());
    this->spottedTurnDelay -= Engine::get_DeltaTime();
    if (this->spottedTurnDelay <= 0.f)
    {
        this->TurnFacing(this->Speed.X, u"spotted");
    }
    return 2;
}

System::SharedPtr<System::Collections::IEnumerator> Seeker::SpottedCoroutine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    while (!this->CanAttack())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->State->set_State(3);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

bool Seeker::CanAttack()
{
    if (System::Math::Abs(Celeste::Actor::get_Y() - this->lastSpottedAt.Y) > 24.f)
    {
        return false;
    }
    if (System::Math::Abs(Celeste::Actor::get_X() - this->lastSpottedAt.X) < 16.f)
    {
        return false;
    }
    Microsoft::Xna::Framework::Vector2 value = Calc::SafeNormalize((this->get_FollowTarget() - Celeste::Actor::get_Center()));
    return Microsoft::Xna::Framework::Vector2::Dot(-Microsoft::Xna::Framework::Vector2::get_UnitY(), value) <= 0.5f && Microsoft::Xna::Framework::Vector2::Dot(Microsoft::Xna::Framework::Vector2::get_UnitY(), value) <= 0.5f && !Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)System::Math::Sign(this->lastSpottedAt.X - Celeste::Actor::get_X()) * 24.f);
}

void Seeker::AttackBegin()
{
    Audio::Play(u"event:/game/05_mirror_temple/seeker_dash", this->Position);
    this->attackWindUp = true;
    this->attackSpeed = -60.f;
    this->Speed = Calc::SafeNormalize((this->get_FollowTarget() - Celeste::Actor::get_Center()), -60.f);
}

int32_t Seeker::AttackUpdate()
{
    if (!this->attackWindUp)
    {
        Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize((this->get_FollowTarget() - Celeste::Actor::get_Center()));
        if (Microsoft::Xna::Framework::Vector2::Dot(Calc::SafeNormalize(this->Speed), vector) < 0.4f)
        {
            return 5;
        }
        this->attackSpeed = Calc::Approach(this->attackSpeed, 260.f, 300.f * Engine::get_DeltaTime());
        this->Speed = Calc::SafeNormalize(Calc::RotateTowards(this->Speed, Calc::Angle(vector), 0.61086524f * Engine::get_DeltaTime()), this->attackSpeed);
        if (Celeste::Actor::get_Scene()->OnInterval(0.04f))
        {
            Microsoft::Xna::Framework::Vector2 vector2 = Calc::SafeNormalize((-this->Speed));
            Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(Seeker::P_Attack, 2, this->Position + vector2 * 4.f, Microsoft::Xna::Framework::Vector2::get_One() * 4.f, Calc::Angle(vector2));
        }
        if (Celeste::Actor::get_Scene()->OnInterval(0.06f))
        {
            this->CreateTrail();
        }
    }
    return 3;
}

System::SharedPtr<System::Collections::IEnumerator> Seeker::AttackCoroutine()
{
    this->TurnFacing(this->lastSpottedAt.X - Celeste::Actor::get_X(), u"windUp");
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    this->attackWindUp = false;
    this->attackSpeed = 180.f;
    this->Speed = Calc::SafeNormalize((this->lastSpottedAt - Microsoft::Xna::Framework::Vector2::get_UnitY() * 2.f - Celeste::Actor::get_Center()), 180.f);
    this->SnapFacing(this->Speed.X);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

int32_t Seeker::StunnedUpdate()
{
    this->Speed = Calc::Approach(this->Speed, Microsoft::Xna::Framework::Vector2::get_Zero(), 150.f * Engine::get_DeltaTime());
    return 4;
}

System::SharedPtr<System::Collections::IEnumerator> Seeker::StunnedCoroutine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    this->State->set_State(0);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Seeker::SkiddingBegin()
{
    Audio::Play(u"event:/game/05_mirror_temple/seeker_dash_turn", this->Position);
    this->strongSkid = false;
    this->TurnFacing((float)(-(float)this->facing), nullptr);
}

int32_t Seeker::SkiddingUpdate()
{
    this->Speed = Calc::Approach(this->Speed, Microsoft::Xna::Framework::Vector2::get_Zero(), (this->strongSkid ? 400.f : 200.f) * Engine::get_DeltaTime());
    if (this->Speed.LengthSquared() >= 400.f)
    {
        return 5;
    }
    if (this->canSeePlayer)
    {
        return 2;
    }
    return 0;
}

System::SharedPtr<System::Collections::IEnumerator> Seeker::SkiddingCoroutine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.08f;
    
    this->strongSkid = true;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Seeker::SkiddingEnd()
{
    this->spriteFacing = this->facing;
}

void Seeker::RegenerateBegin()
{
    Audio::Play(u"event:/game/general/thing_booped", this->Position);
    this->boopedSfx->Play(u"event:/game/05_mirror_temple/seeker_booped", nullptr, 0.f);
    this->sprite->Play(u"takeHit", false, false);
    this->Collidable = false;
    this->State->Locked = true;
    this->Light->set_StartRadius(16.f);
    this->Light->set_EndRadius(32.f);
}

void Seeker::RegenerateEnd()
{
    this->reviveSfx->Play(u"event:/game/05_mirror_temple/seeker_revive", nullptr, 0.f);
    this->Collidable = true;
    this->Light->set_StartRadius(32.f);
    this->Light->set_EndRadius(64.f);
}

int32_t Seeker::RegenerateUpdate()
{
    this->Speed.X = Calc::Approach(this->Speed.X, 0.f, 150.f * Engine::get_DeltaTime());
    this->Speed = Calc::Approach(this->Speed, Microsoft::Xna::Framework::Vector2::get_Zero(), 150.f * Engine::get_DeltaTime());
    return 6;
}

System::SharedPtr<System::Collections::IEnumerator> Seeker::RegenerateCoroutine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->shaker->set_On(true);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->sprite->Play(u"pulse", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->sprite->Play(u"recover", false, false);
    Seeker::RecoverBlast::Spawn(this->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.15f;
    
    Celeste::Actor::set_Collider(this->pushRadius);
    System::SharedPtr<Player> player = Monocle::Entity::CollideFirst<System::SharedPtr<Player> >();
    if (player != nullptr && !Celeste::Actor::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(this->Position, player->get_Center()))
    {
        player->ExplodeLaunch(this->Position, true, false);
    }
    System::SharedPtr<TheoCrystal> theoCrystal = Monocle::Entity::CollideFirst<System::SharedPtr<TheoCrystal> >();
    if (theoCrystal != nullptr && !Celeste::Actor::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(this->Position, theoCrystal->get_Center()))
    {
        theoCrystal->ExplodeLaunch(this->Position);
    }
    
    {
        auto entity_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<TempleCrackedBlock> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<TempleCrackedBlock> templeCrackedBlock = System::ExplicitCast<Celeste::TempleCrackedBlock>(entity);
            if (Monocle::Entity::CollideCheck(templeCrackedBlock))
            {
                templeCrackedBlock->Break(this->Position);
            }
        }
    }
    
    {
        auto entity2_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<TouchSwitch> >())->GetEnumerator();
        while (entity2_enumerator->MoveNext())
        {
            auto&& entity2 = entity2_enumerator->get_Current();
            
            System::SharedPtr<TouchSwitch> touchSwitch = System::ExplicitCast<Celeste::TouchSwitch>(entity2);
            if (Monocle::Entity::CollideCheck(touchSwitch))
            {
                touchSwitch->TurnOn();
            }
        }
    }
    Celeste::Actor::set_Collider(this->physicsHitbox);
    System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    level->Displacement->AddBurst(this->Position, 0.4f, 12.f, 36.f, 0.5f, nullptr, nullptr);
    level->Displacement->AddBurst(this->Position, 0.4f, 24.f, 48.f, 0.5f, nullptr, nullptr);
    level->Displacement->AddBurst(this->Position, 0.4f, 36.f, 60.f, 0.5f, nullptr, nullptr);
    for (float num = 0.f; num < 6.2831855f; num += 0.17453292f)
    {
        Microsoft::Xna::Framework::Vector2 position = Celeste::Actor::get_Center() + Calc::AngleToVector(num + Calc::Range(Calc::Random, -0.034906585f, 0.034906585f), (float)Calc::Range(Calc::Random, 12, 18));
        level->Particles->Emit(Seeker::P_Regen, position, num);
    }
    this->shaker->set_On(false);
    this->State->Locked = false;
    this->State->set_State(7);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Seeker::ReturnedCoroutine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    this->State->set_State(0);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

Seeker::__StaticConstructor__::__StaticConstructor__()
{
    TrailColor = Calc::HexToColor(u"99e550");
    patrolChoices = System::MakeArray<Celeste::Seeker::PatrolPoint>(3);
}

Seeker::~Seeker()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Seeker::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Actor::GetSharedMembers(result);
    
    result.Add("Celeste::Seeker::Light", this->Light);
    result.Add("Celeste::Seeker::Speed", this->Speed);
    result.Add("Celeste::Seeker::physicsHitbox", this->physicsHitbox);
    result.Add("Celeste::Seeker::breakWallsHitbox", this->breakWallsHitbox);
    result.Add("Celeste::Seeker::attackHitbox", this->attackHitbox);
    result.Add("Celeste::Seeker::bounceHitbox", this->bounceHitbox);
    result.Add("Celeste::Seeker::pushRadius", this->pushRadius);
    result.Add("Celeste::Seeker::breakWallsRadius", this->breakWallsRadius);
    result.Add("Celeste::Seeker::State", this->State);
    result.Add("Celeste::Seeker::lastSpottedAt", this->lastSpottedAt);
    result.Add("Celeste::Seeker::lastPathTo", this->lastPathTo);
    result.Add("Celeste::Seeker::onCollideH", this->onCollideH);
    result.Add("Celeste::Seeker::onCollideV", this->onCollideV);
    result.Add("Celeste::Seeker::random", this->random);
    result.Add("Celeste::Seeker::lastPosition", this->lastPosition);
    result.Add("Celeste::Seeker::shaker", this->shaker);
    result.Add("Celeste::Seeker::scaleWiggler", this->scaleWiggler);
    result.Add("Celeste::Seeker::path", this->path);
    result.Add("Celeste::Seeker::patrolPoints", this->patrolPoints);
    result.Add("Celeste::Seeker::idleSineX", this->idleSineX);
    result.Add("Celeste::Seeker::idleSineY", this->idleSineY);
    result.Add("Celeste::Seeker::boopedSfx", this->boopedSfx);
    result.Add("Celeste::Seeker::aggroSfx", this->aggroSfx);
    result.Add("Celeste::Seeker::reviveSfx", this->reviveSfx);
    result.Add("Celeste::Seeker::sprite", this->sprite);
    result.Add("Celeste::Seeker::theo", this->theo);
    result.Add("Celeste::Seeker::flipAnimations", this->flipAnimations);
}
#endif

} // namespace Celeste
