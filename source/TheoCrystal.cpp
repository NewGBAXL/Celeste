#include "TheoCrystal.h"

#include <system/scope_guard.h>
#include <functional>

#include "VertexLight.h"
#include "TempleGate.h"
#include "Tags.h"
#include "SwapBlock.h"
#include "Spring.h"
#include "Solid.h"
#include "SlashFx.h"
#include "Seeker.h"
#include "SaveData.h"
#include "PlayerDeadBody.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "MirrorReflection.h"
#include "Level.h"
#include "Language.h"
#include "HoldableCollider.h"
#include "Holdable.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "EntityData.h"
#include "Dialog.h"
#include "DeathEffect.h"
#include "DashSwitch.h"
#include "DashCollisionResults.h"
#include "BloomPoint.h"
#include "BirdTutorialGui.h"
#include "Audio.h"
#include "Assists.h"

namespace Celeste
{
using DashCollision = System::MulticastDelegate<Celeste::DashCollisionResults(System::SharedPtr<Celeste::Player>, Microsoft::Xna::Framework::Vector2)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(897365871u, ::Celeste::TheoCrystal, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> TheoCrystal::P_Impact;

TheoCrystal::TheoCrystal(Microsoft::Xna::Framework::Vector2 position) : Actor(position), OnPedestal(false)
    , dead(false), noGravityTimer(0), swatTimer(0), shattering(false), hardVerticalHitSoundCooldown(0)
    , tutorialTimer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->previousPosition = position;
    Celeste::Actor::set_Depth(100);
    Celeste::Actor::set_Collider(System::MakeObject<Hitbox>(8.f, 10.f, -4.f, -10.f));
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"theo_crystal"));
    this->sprite->Scale.X = -1.f;
    Monocle::Entity::Add(this->Hold = System::MakeObject<Holdable>(0.1f));
    this->Hold->PickupCollider = System::MakeObject<Hitbox>(16.f, 22.f, -8.f, -16.f);
    this->Hold->SlowFall = false;
    this->Hold->SlowRun = true;
    this->Hold->OnPickup = System::Delegate<void()>(&TheoCrystal::OnPickup, this);
    this->Hold->OnRelease = System::Delegate<void(Microsoft::Xna::Framework::Vector2)>(&TheoCrystal::OnRelease, this);
    this->Hold->DangerousCheck = System::Delegate<bool(System::SharedPtr<HoldableCollider>)>(&TheoCrystal::Dangerous, this);
    this->Hold->OnHitSeeker = System::Delegate<void(System::SharedPtr<Seeker>)>(&TheoCrystal::HitSeeker, this);
    this->Hold->OnSwat = System::Delegate<void(System::SharedPtr<HoldableCollider>, int32_t)>(&TheoCrystal::Swat, this);
    this->Hold->OnHitSpring = System::Delegate<bool(System::SharedPtr<Spring>)>(&TheoCrystal::HitSpring, this);
    this->Hold->OnHitSpinner = System::Delegate<void(System::SharedPtr<Entity>)>(&TheoCrystal::HitSpinner, this);
    auto self = System::SharedPtr<TheoCrystal>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    this->Hold->SpeedGetter = System::Func<Microsoft::Xna::Framework::Vector2>((static_cast<std::function<Microsoft::Xna::Framework::Vector2()>>([self]() -> Microsoft::Xna::Framework::Vector2
    {
        return self->Speed;
    }))).template AddHeldVariable<System::Func<Microsoft::Xna::Framework::Vector2>>("self", self);
    this->onCollideH = System::Delegate<void(CollisionData)>(&TheoCrystal::OnCollideH, this);
    this->onCollideV = System::Delegate<void(CollisionData)>(&TheoCrystal::OnCollideV, this);
    this->LiftSpeedGraceTime = 0.1f;
    Monocle::Entity::Add(System::MakeObject<VertexLight>(Celeste::Actor::get_Collider()->get_Center(), Microsoft::Xna::Framework::Color::get_White(), 1.f, 32, 64));
    Celeste::Actor::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    Monocle::Entity::Add(System::MakeObject<MirrorReflection>());
}

TheoCrystal::TheoCrystal(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 offset)
    : TheoCrystal(e->Position + offset)
{
}

void TheoCrystal::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->Level = Monocle::Entity::SceneAs<System::SharedPtr<Celeste::Level> >();
    
    {
        auto entity_enumerator = (this->Level->get_Tracker()->GetEntities<System::SharedPtr<TheoCrystal> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<TheoCrystal> theoCrystal = System::ExplicitCast<Celeste::TheoCrystal>(entity);
            if (theoCrystal != this && theoCrystal->Hold->get_IsHeld())
            {
                Monocle::Entity::RemoveSelf();
            }
        }
    }
    if (this->Level->Session->Level == u"e-00")
    {
        this->tutorialGui = System::MakeObject<BirdTutorialGui>(System::MakeSharedPtr(this), Microsoft::Xna::Framework::Vector2(0.f, -24.f), System::ExplicitCast<System::Object>(Dialog::Clean(u"tutorial_carry", nullptr)), System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(Dialog::Clean(u"tutorial_hold", nullptr)), System::ExplicitCast<System::Object>(Celeste::BirdTutorialGui::ButtonPrompt::Grab)}));
        this->tutorialGui->Open = false;
        Celeste::Actor::get_Scene()->Add(this->tutorialGui);
    }
}

void TheoCrystal::Update()
{
    Celeste::Actor::Update();
    if (this->shattering || this->dead)
    {
        return;
    }
    if (this->swatTimer > 0.f)
    {
        this->swatTimer -= Engine::get_DeltaTime();
    }
    this->hardVerticalHitSoundCooldown -= Engine::get_DeltaTime();
    if (this->OnPedestal)
    {
        Celeste::Actor::set_Depth(8999);
        return;
    }
    Celeste::Actor::set_Depth(100);
    if (this->Hold->get_IsHeld())
    {
        this->prevLiftSpeed = Microsoft::Xna::Framework::Vector2::get_Zero();
    }
    else
    {
        if (Celeste::Actor::OnGround(1))
        {
            float target;
            if (!Celeste::Actor::OnGround(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * 3.f, 1))
            {
                target = 20.f;
            }
            else if (!Celeste::Actor::OnGround(this->Position - Microsoft::Xna::Framework::Vector2::get_UnitX() * 3.f, 1))
            {
                target = -20.f;
            }
            else
            {
                target = 0.f;
            }
            this->Speed.X = Calc::Approach(this->Speed.X, target, 800.f * Engine::get_DeltaTime());
            Microsoft::Xna::Framework::Vector2 liftSpeed = Celeste::Actor::get_LiftSpeed();
            if (liftSpeed == Microsoft::Xna::Framework::Vector2::get_Zero() && this->prevLiftSpeed != Microsoft::Xna::Framework::Vector2::get_Zero())
            {
                this->Speed = this->prevLiftSpeed;
                this->prevLiftSpeed = Microsoft::Xna::Framework::Vector2::get_Zero();
                this->Speed.Y = System::Math::Min(this->Speed.Y * 0.6f, 0.f);
                if (this->Speed.X != 0.f && this->Speed.Y == 0.f)
                {
                    this->Speed.Y = -60.f;
                }
                if (this->Speed.Y < 0.f)
                {
                    this->noGravityTimer = 0.15f;
                }
            }
            else
            {
                this->prevLiftSpeed = liftSpeed;
                if (liftSpeed.Y < 0.f && this->Speed.Y < 0.f)
                {
                    this->Speed.Y = 0.f;
                }
            }
        }
        else if (this->Hold->get_ShouldHaveGravity())
        {
            float num = 800.f;
            if (System::Math::Abs(this->Speed.Y) <= 30.f)
            {
                num *= 0.5f;
            }
            float num2 = 350.f;
            if (this->Speed.Y < 0.f)
            {
                num2 *= 0.5f;
            }
            this->Speed.X = Calc::Approach(this->Speed.X, 0.f, num2 * Engine::get_DeltaTime());
            if (this->noGravityTimer > 0.f)
            {
                this->noGravityTimer -= Engine::get_DeltaTime();
            }
            else
            {
                this->Speed.Y = Calc::Approach(this->Speed.Y, 200.f, num * Engine::get_DeltaTime());
            }
        }
        this->previousPosition = Celeste::Actor::get_ExactPosition();
        Celeste::Actor::MoveH(this->Speed.X * Engine::get_DeltaTime(), this->onCollideH, nullptr);
        Celeste::Actor::MoveV(this->Speed.Y * Engine::get_DeltaTime(), this->onCollideV, nullptr);
        if (Celeste::Actor::get_Center().X > (float)this->Level->get_Bounds().get_Right())
        {
            Celeste::Actor::MoveH(32.f * Engine::get_DeltaTime(), static_cast<Collision>(nullptr), nullptr);
            if (Celeste::Actor::get_Left() - 8.f > (float)this->Level->get_Bounds().get_Right())
            {
                Monocle::Entity::RemoveSelf();
            }
        }
        else if (Celeste::Actor::get_Left() < (float)this->Level->get_Bounds().get_Left())
        {
            Celeste::Actor::set_Left((float)this->Level->get_Bounds().get_Left());
            this->Speed.X = this->Speed.X * -0.4f;
        }
        else if (Celeste::Actor::get_Top() < (float)(this->Level->get_Bounds().get_Top() - 4))
        {
            Celeste::Actor::set_Top((float)(this->Level->get_Bounds().get_Top() + 4));
            this->Speed.Y = 0.f;
        }
        else if (Celeste::Actor::get_Bottom() > (float)this->Level->get_Bounds().get_Bottom() && SaveData::Instance->Assists.Invincible)
        {
            Celeste::Actor::set_Bottom((float)this->Level->get_Bounds().get_Bottom());
            this->Speed.Y = -300.f;
            Audio::Play(u"event:/game/general/assist_screenbottom", this->Position);
        }
        else if (Celeste::Actor::get_Top() > (float)this->Level->get_Bounds().get_Bottom())
        {
            this->Die();
        }
        if (Celeste::Actor::get_X() < (float)(this->Level->get_Bounds().get_Left() + 10))
        {
            Celeste::Actor::MoveH(32.f * Engine::get_DeltaTime(), static_cast<Collision>(nullptr), nullptr);
        }
        System::SharedPtr<Player> entity = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        System::SharedPtr<TempleGate> templeGate = Monocle::Entity::CollideFirst<System::SharedPtr<TempleGate> >();
        if (templeGate != nullptr && entity != nullptr)
        {
            templeGate->Collidable = false;
            Celeste::Actor::MoveH((float)(System::Math::Sign(entity->get_X() - Celeste::Actor::get_X()) * 32) * Engine::get_DeltaTime(), static_cast<Collision>(nullptr), nullptr);
            templeGate->Collidable = true;
        }
    }
    if (!this->dead)
    {
        this->Hold->CheckAgainstColliders();
    }
    if (this->hitSeeker != nullptr && this->swatTimer <= 0.f && !this->hitSeeker->Check(this->Hold))
    {
        this->hitSeeker.reset();
    }
    if (this->tutorialGui != nullptr)
    {
        if (!this->OnPedestal && !this->Hold->get_IsHeld() && Celeste::Actor::OnGround(1) && this->Level->Session->GetFlag(u"foundTheoInCrystal"))
        {
            this->tutorialTimer += Engine::get_DeltaTime();
        }
        else
        {
            this->tutorialTimer = 0.f;
        }
        this->tutorialGui->Open = (this->tutorialTimer > 0.25f);
    }
}

System::SharedPtr<System::Collections::IEnumerator> TheoCrystal::Shatter()
{
    this->shattering = true;
    System::SharedPtr<BloomPoint> bloom = System::MakeObject<BloomPoint>(0.f, 32.f);
    System::SharedPtr<VertexLight> light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_AliceBlue(), 0.f, 64, 200);
    Monocle::Entity::Add(bloom);
    Monocle::Entity::Add(light);
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime())
    {
        this->Position += this->Speed * (1.f - p) * Engine::get_DeltaTime();
        this->Level->ZoomFocusPoint = Celeste::Actor::get_TopCenter() - this->Level->Camera->Position;
        light->Alpha = p;
        bloom->Alpha = p;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->Level->Shake(0.3f);
    this->sprite->Play(u"shatter", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->Level->Shake(0.3f);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void TheoCrystal::ExplodeLaunch(Microsoft::Xna::Framework::Vector2 from)
{
    if (!this->Hold->get_IsHeld())
    {
        this->Speed = Calc::SafeNormalize((Celeste::Actor::get_Center() - from), 120.f);
        SlashFx::Burst(Celeste::Actor::get_Center(), Calc::Angle(this->Speed));
    }
}

void TheoCrystal::Swat(System::SharedPtr<HoldableCollider> hc, int32_t dir)
{
    if (this->Hold->get_IsHeld() && this->hitSeeker == nullptr)
    {
        this->swatTimer = 0.1f;
        this->hitSeeker = hc;
        this->Hold->get_Holder()->Swat(dir);
    }
}

bool TheoCrystal::Dangerous(System::SharedPtr<HoldableCollider> holdableCollider)
{
    return !this->Hold->get_IsHeld() && this->Speed != Microsoft::Xna::Framework::Vector2::get_Zero() && this->hitSeeker != holdableCollider;
}

void TheoCrystal::HitSeeker(System::SharedPtr<Seeker> seeker)
{
    if (!this->Hold->get_IsHeld())
    {
        this->Speed = Calc::SafeNormalize((Celeste::Actor::get_Center() - seeker->get_Center()), 120.f);
    }
    Audio::Play(u"event:/game/05_mirror_temple/crystaltheo_hit_side", this->Position);
}

void TheoCrystal::HitSpinner(System::SharedPtr<Monocle::Entity> spinner)
{
    if (!this->Hold->get_IsHeld() && this->Speed.Length() < 0.01f && Celeste::Actor::get_LiftSpeed().Length() < 0.01f && (this->previousPosition - Celeste::Actor::get_ExactPosition()).Length() < 0.01f && Celeste::Actor::OnGround(1))
    {
        int32_t num = System::Math::Sign(Celeste::Actor::get_X() - spinner->get_X());
        if (num == 0)
        {
            num = 1;
        }
        this->Speed.X = (float)num * 120.f;
        this->Speed.Y = -30.f;
    }
}

bool TheoCrystal::HitSpring(System::SharedPtr<Spring> spring)
{
    if (!this->Hold->get_IsHeld())
    {
        if (spring->Orientation == Celeste::Spring::Orientations::Floor && this->Speed.Y >= 0.f)
        {
            this->Speed.X = this->Speed.X * 0.5f;
            this->Speed.Y = -160.f;
            this->noGravityTimer = 0.15f;
            return true;
        }
        if (spring->Orientation == Celeste::Spring::Orientations::WallLeft && this->Speed.X <= 0.f)
        {
            Celeste::Actor::MoveTowardsY(spring->get_CenterY() + 5.f, 4.f, static_cast<Collision>(nullptr));
            this->Speed.X = 220.f;
            this->Speed.Y = -80.f;
            this->noGravityTimer = 0.1f;
            return true;
        }
        if (spring->Orientation == Celeste::Spring::Orientations::WallRight && this->Speed.X >= 0.f)
        {
            Celeste::Actor::MoveTowardsY(spring->get_CenterY() + 5.f, 4.f, static_cast<Collision>(nullptr));
            this->Speed.X = -220.f;
            this->Speed.Y = -80.f;
            this->noGravityTimer = 0.1f;
            return true;
        }
    }
    return false;
}

void TheoCrystal::OnCollideH(CollisionData data)
{
    if (System::ObjectExt::Is<DashSwitch>(data.Hit))
    {
        (System::AsCast<Celeste::DashSwitch>(data.Hit))->OnDashCollide(nullptr, Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)System::Math::Sign(this->Speed.X));
    }
    Audio::Play(u"event:/game/05_mirror_temple/crystaltheo_hit_side", this->Position);
    if (System::Math::Abs(this->Speed.X) > 100.f)
    {
        this->ImpactParticles(data.Direction);
    }
    this->Speed.X = this->Speed.X * -0.4f;
}

void TheoCrystal::OnCollideV(CollisionData data)
{
    if (System::ObjectExt::Is<DashSwitch>(data.Hit))
    {
        (System::AsCast<Celeste::DashSwitch>(data.Hit))->OnDashCollide(nullptr, Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)System::Math::Sign(this->Speed.Y));
    }
    if (this->Speed.Y > 0.f)
    {
        if (this->hardVerticalHitSoundCooldown <= 0.f)
        {
            Audio::Play(u"event:/game/05_mirror_temple/crystaltheo_hit_ground", this->Position, u"crystal_velocity", Calc::ClampedMap(this->Speed.Y, 0.f, 200.f, 0.f, 1.f));
            this->hardVerticalHitSoundCooldown = 0.5f;
        }
        else
        {
            Audio::Play(u"event:/game/05_mirror_temple/crystaltheo_hit_ground", this->Position, u"crystal_velocity", 0.f);
        }
    }
    if (this->Speed.Y > 160.f)
    {
        this->ImpactParticles(data.Direction);
    }
    if (this->Speed.Y > 140.f && !(System::ObjectExt::Is<SwapBlock>(data.Hit)) && !(System::ObjectExt::Is<DashSwitch>(data.Hit)))
    {
        this->Speed.Y = this->Speed.Y * -0.6f;
        return;
    }
    this->Speed.Y = 0.f;
}

void TheoCrystal::ImpactParticles(Microsoft::Xna::Framework::Vector2 dir)
{
    float direction;
    Microsoft::Xna::Framework::Vector2 position;
    Microsoft::Xna::Framework::Vector2 positionRange;
    if (dir.X > 0.f)
    {
        direction = 3.1415927f;
        position = Microsoft::Xna::Framework::Vector2(Celeste::Actor::get_Right(), Celeste::Actor::get_Y() - 4.f);
        positionRange = Microsoft::Xna::Framework::Vector2::get_UnitY() * 6.f;
    }
    else if (dir.X < 0.f)
    {
        direction = 0.f;
        position = Microsoft::Xna::Framework::Vector2(Celeste::Actor::get_Left(), Celeste::Actor::get_Y() - 4.f);
        positionRange = Microsoft::Xna::Framework::Vector2::get_UnitY() * 6.f;
    }
    else if (dir.Y > 0.f)
    {
        direction = -1.5707964f;
        position = Microsoft::Xna::Framework::Vector2(Celeste::Actor::get_X(), Celeste::Actor::get_Bottom());
        positionRange = Microsoft::Xna::Framework::Vector2::get_UnitX() * 6.f;
    }
    else
    {
        direction = 1.5707964f;
        position = Microsoft::Xna::Framework::Vector2(Celeste::Actor::get_X(), Celeste::Actor::get_Top());
        positionRange = Microsoft::Xna::Framework::Vector2::get_UnitX() * 6.f;
    }
    this->Level->Particles->Emit(TheoCrystal::P_Impact, 12, position, positionRange, direction);
}

bool TheoCrystal::IsRiding(System::SharedPtr<Solid> solid)
{
    return this->Speed.Y == 0.f && Celeste::Actor::IsRiding(solid);
}

void TheoCrystal::OnSquish(CollisionData data)
{
    if (!Celeste::Actor::TrySquishWiggle(data, 3, 3) && !SaveData::Instance->Assists.Invincible)
    {
        this->Die();
    }
}

void TheoCrystal::OnPickup()
{
    this->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    Monocle::Entity::AddTag(BitTag::to_Int32(Tags::Persistent));
}

void TheoCrystal::OnRelease(Microsoft::Xna::Framework::Vector2 force)
{
    Monocle::Entity::RemoveTag(BitTag::to_Int32(Tags::Persistent));
    if (force.X != 0.f && force.Y == 0.f)
    {
        force.Y = -0.4f;
    }
    this->Speed = force * 200.f;
    if (this->Speed != Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        this->noGravityTimer = 0.1f;
    }
}

void TheoCrystal::Die()
{
    if (!this->dead)
    {
        this->dead = true;
        System::SharedPtr<Player> entity = this->Level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr)
        {
            entity->Die(-Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)entity->Facing, false, true);
        }
        Audio::Play(u"event:/char/madeline/death", this->Position);
        Monocle::Entity::Add(System::MakeObject<DeathEffect>(Microsoft::Xna::Framework::Color::get_ForestGreen(), System::Nullable<Microsoft::Xna::Framework::Vector2>(Celeste::Actor::get_Center() - this->Position)));
        this->sprite->Visible = false;
        Celeste::Actor::set_Depth(-1000000);
        this->AllowPushing = false;
    }
}

TheoCrystal::~TheoCrystal()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TheoCrystal::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Actor::GetSharedMembers(result);
    
    result.Add("Celeste::TheoCrystal::Speed", this->Speed);
    result.Add("Celeste::TheoCrystal::Hold", this->Hold);
    result.Add("Celeste::TheoCrystal::sprite", this->sprite);
    result.Add("Celeste::TheoCrystal::Level", this->Level);
    result.Add("Celeste::TheoCrystal::onCollideH", this->onCollideH);
    result.Add("Celeste::TheoCrystal::onCollideV", this->onCollideV);
    result.Add("Celeste::TheoCrystal::prevLiftSpeed", this->prevLiftSpeed);
    result.Add("Celeste::TheoCrystal::previousPosition", this->previousPosition);
    result.Add("Celeste::TheoCrystal::hitSeeker", this->hitSeeker);
    result.Add("Celeste::TheoCrystal::tutorialGui", this->tutorialGui);
}
#endif

} // namespace Celeste
