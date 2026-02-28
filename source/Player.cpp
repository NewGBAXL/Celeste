#include "Player.h"

#include <system/details/lambda_capture_holder.h>
#include <functional>

#include "WindMover.h"
#include "WaterInteraction.h"
#include "Water.h"
#include "WallBooster.h"
#include "VertexLight.h"
#include "Trigger.h"
#include "TrailManager.h"
#include "TalkComponent.h"
#include "Tags.h"
#include "SwapBlock.h"
#include "SurfaceIndex.h"
#include "StrawberrySeed.h"
#include "Strawberry.h"
#include "Stats.h"
#include "Stat.h"
#include "Spikes.h"
#include "SpeedRing.h"
#include "SpawnFacingTrigger.h"
#include "SoundSource.h"
#include "SolidTiles.h"
#include "Solid.h"
#include "SlashFx.h"
#include "SFX.h"
#include "Session.h"
#include "SaveData.h"
#include "SafeGroundBlocker.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerSprite.h"
#include "PlayerInventory.h"
#include "PlayerHair.h"
#include "PlayerDeadBody.h"
#include "PlayerDashAssist.h"
#include "PlayerCollider.h"
#include "Platform.h"
#include "ParticleTypes.h"
#include "NegaBlock.h"
#include "Monocle/VirtualJoystick.h"
#include "Monocle/VirtualIntegerAxis.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Pooler.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Hitbox.h"
#include "Monocle/GraphicsComponent.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Component.h"
#include "Monocle/Collider.h"
#include "Monocle/Chooser.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Monocle/Alarm.h"
#include "MirrorReflection.h"
#include "Lookout.h"
#include "LevelExit.h"
#include "Level.h"
#include "LedgeBlocker.h"
#include "Leader.h"
#include "Killbox.h"
#include "JumpThru.h"
#include "Input.h"
#include "Holdable.h"
#include "HiresSnow.h"
#include "GFX.h"
#include "Follower.h"
#include "FMOD/Studio/EventInstance.h"
#include "FMOD/RESULT.h"
#include "FlyFeather.h"
#include "FlingBird.h"
#include "FallEffects.h"
#include "Facings.h"
#include "EntityID.h"
#include "Dust.h"
#include "DreamBlock.h"
#include "DisplacementRenderer.h"
#include "DeathEffect.h"
#include "DashListener.h"
#include "DashCollisionResults.h"
#include "CrystalStaticSpinner.h"
#include "ClimbBlocker.h"
#include "Celeste.h"
#include "CameraLocker.h"
#include "Booster.h"
#include "BloomPoint.h"
#include "BlockField.h"
#include "BadelineOldsite.h"
#include "BadelineBoost.h"
#include "Audio.h"
#include "Assists.h"
#include "AreaKey.h"

namespace Celeste
{
using DashCollision = System::MulticastDelegate<Celeste::DashCollisionResults(System::SharedPtr<Celeste::Player>, Microsoft::Xna::Framework::Vector2)>;
} // namespace Celeste


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3617395116u, ::Celeste::Player::ChaserStateSound, ThisTypeBaseTypesInfo);

Player::ChaserStateSound::ChaserStateSound() : ParameterValue(0)
    , Action(((Celeste::Player::ChaserStateSound::Actions)0))
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Player::ChaserStateSound::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Player::ChaserStateSound::Action", this->Action);
}
#endif

RTTI_INFO_IMPL_HASH(474553251u, ::Celeste::Player::ChaserState, ThisTypeBaseTypesInfo);

Player::ChaserState::ChaserState(System::SharedPtr<Player> player) : TimeStamp(0), Facing(((Celeste::Facings)0))
    , OnGround(false), Depth(0), Sounds(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    (*this).Position = player->Position;
    (*this).TimeStamp = player->get_Scene()->TimeActive;
    (*this).Animation = player->Sprite->get_CurrentAnimationID();
    (*this).Facing = player->Facing;
    (*this).OnGround = player->onGround;
    (*this).HairColor = player->Hair->Color;
    (*this).Depth = player->get_Depth();
    (*this).Scale = Microsoft::Xna::Framework::Vector2(System::Math::Abs(player->Sprite->Scale.X) * (float)player->Facing, player->Sprite->Scale.Y);
    (*this).DashDirection = player->DashDir;
    System::SharedPtr<System::Collections::Generic::List<Player::ChaserStateSound>> activeSounds = player->activeSounds;
    (*this).Sounds = System::Math::Min(5, activeSounds->get_Count());
    (*this).sound0 = (((*this).Sounds > 0) ? activeSounds->idx_get(0) : System::Default<Player::ChaserStateSound>());
    (*this).sound1 = (((*this).Sounds > 1) ? activeSounds->idx_get(1) : System::Default<Player::ChaserStateSound>());
    (*this).sound2 = (((*this).Sounds > 2) ? activeSounds->idx_get(2) : System::Default<Player::ChaserStateSound>());
    (*this).sound3 = (((*this).Sounds > 3) ? activeSounds->idx_get(3) : System::Default<Player::ChaserStateSound>());
    (*this).sound4 = (((*this).Sounds > 4) ? activeSounds->idx_get(4) : System::Default<Player::ChaserStateSound>());
}

Player::ChaserStateSound Player::ChaserState::idx_get(int32_t index)
{
    switch (index)
    {
        case 0:
            return (*this).sound0;
        
        case 1:
            return (*this).sound1;
        
        case 2:
            return (*this).sound2;
        
        case 3:
            return (*this).sound3;
        
        case 4:
            return (*this).sound4;
        
        default: 
            return System::Default<Player::ChaserStateSound>();
        
    }
}

Player::ChaserState::ChaserState() : TimeStamp(0), Facing(((Celeste::Facings)0)), OnGround(false), Depth(0), Sounds(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Player::ChaserState::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Player::ChaserState::Position", this->Position);
    result.Add("Celeste::Player::ChaserState::Facing", this->Facing);
    result.Add("Celeste::Player::ChaserState::HairColor", this->HairColor);
    result.Add("Celeste::Player::ChaserState::Scale", this->Scale);
    result.Add("Celeste::Player::ChaserState::DashDirection", this->DashDirection);
    result.Add("Celeste::Player::ChaserState::sound0", this->sound0);
    result.Add("Celeste::Player::ChaserState::sound1", this->sound1);
    result.Add("Celeste::Player::ChaserState::sound2", this->sound2);
    result.Add("Celeste::Player::ChaserState::sound3", this->sound3);
    result.Add("Celeste::Player::ChaserState::sound4", this->sound4);
}
#endif


RTTI_INFO_IMPL_HASH(1805371274u, ::Celeste::Player, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> Player::P_DashA;
System::SharedPtr<Monocle::ParticleType> Player::P_DashB;
System::SharedPtr<Monocle::ParticleType> Player::P_DashBadB;
System::SharedPtr<Monocle::ParticleType> Player::P_CassetteFly;
System::SharedPtr<Monocle::ParticleType> Player::P_Split;
System::SharedPtr<Monocle::ParticleType> Player::P_SummitLandA;
System::SharedPtr<Monocle::ParticleType> Player::P_SummitLandB;
System::SharedPtr<Monocle::ParticleType> Player::P_SummitLandC;
const float Player::MaxFall = 160.f;
const float Player::Gravity = 900.f;
const float Player::HalfGravThreshold = 40.f;
const float Player::FastMaxFall = 240.f;
const float Player::FastMaxAccel = 300.f;
const float Player::MaxRun = 90.f;
const float Player::RunAccel = 1000.f;
const float Player::RunReduce = 400.f;
const float Player::AirMult = 0.65f;
const float Player::HoldingMaxRun = 70.f;
const float Player::HoldMinTime = 0.35f;
const float Player::BounceAutoJumpTime = 0.1f;
const float Player::DuckFriction = 500.f;
const int32_t Player::DuckCorrectCheck = 4;
const float Player::DuckCorrectSlide = 50.f;
const float Player::DodgeSlideSpeedMult = 1.2f;
const float Player::DuckSuperJumpXMult = 1.25f;
const float Player::DuckSuperJumpYMult = 0.5f;
const float Player::JumpGraceTime = 0.1f;
const float Player::JumpSpeed = -105.f;
const float Player::JumpHBoost = 40.f;
const float Player::VarJumpTime = 0.2f;
const float Player::CeilingVarJumpGrace = 0.05f;
const int32_t Player::UpwardCornerCorrection = 4;
const int32_t Player::DashingUpwardCornerCorrection = 5;
const float Player::WallSpeedRetentionTime = 0.06f;
const int32_t Player::WallJumpCheckDist = 3;
const int32_t Player::SuperWallJumpCheckDist = 5;
const float Player::WallJumpForceTime = 0.16f;
const float Player::WallJumpHSpeed = 130.f;
const float Player::WallSlideStartMax = 20.f;
const float Player::WallSlideTime = 1.2f;
const float Player::BounceVarJumpTime = 0.2f;
const float Player::BounceSpeed = -140.f;
const float Player::SuperBounceVarJumpTime = 0.2f;
const float Player::SuperBounceSpeed = -185.f;
const float Player::SuperJumpSpeed = -105.f;
const float Player::SuperJumpH = 260.f;
const float Player::SuperWallJumpSpeed = -160.f;
const float Player::SuperWallJumpVarTime = 0.25f;
const float Player::SuperWallJumpForceTime = 0.2f;
const float Player::SuperWallJumpH = 170.f;
const float Player::DashSpeed = 240.f;
const float Player::EndDashSpeed = 160.f;
const float Player::EndDashUpMult = 0.75f;
const float Player::DashTime = 0.15f;
const float Player::SuperDashTime = 0.3f;
const float Player::DashCooldown = 0.2f;
const float Player::DashRefillCooldown = 0.1f;
const int32_t Player::DashHJumpThruNudge = 6;
const int32_t Player::DashCornerCorrection = 4;
const int32_t Player::DashVFloorSnapDist = 3;
const float Player::DashAttackTime = 0.3f;
const float Player::BoostMoveSpeed = 80.f;
const float Player::BoostTime = 0.25f;
const float Player::DuckWindMult = 0.f;
const int32_t Player::WindWallDistance = 3;
const float Player::ReboundSpeedX = 120.f;
const float Player::ReboundSpeedY = -120.f;
const float Player::ReboundVarJumpTime = 0.15f;
const float Player::ReflectBoundSpeed = 220.f;
const float Player::DreamDashSpeed = 240.f;
const int32_t Player::DreamDashEndWiggle = 5;
const float Player::DreamDashMinTime = 0.1f;
const float Player::ClimbMaxStamina = 110.f;
const float Player::ClimbUpCost = 45.454544f;
const float Player::ClimbStillCost = 10.f;
const float Player::ClimbJumpCost = 27.5f;
const int32_t Player::ClimbCheckDist = 2;
const int32_t Player::ClimbUpCheckDist = 2;
const float Player::ClimbNoMoveTime = 0.1f;
const float Player::ClimbTiredThreshold = 20.f;
const float Player::ClimbUpSpeed = -45.f;
const float Player::ClimbDownSpeed = 80.f;
const float Player::ClimbSlipSpeed = 30.f;
const float Player::ClimbAccel = 900.f;
const float Player::ClimbGrabYMult = 0.2f;
const float Player::ClimbHopY = -120.f;
const float Player::ClimbHopX = 100.f;
const float Player::ClimbHopForceTime = 0.2f;
const float Player::ClimbJumpBoostTime = 0.2f;
const float Player::ClimbHopNoWindTime = 0.3f;
const float Player::LaunchSpeed = 280.f;
const float Player::LaunchCancelThreshold = 220.f;
const float Player::LiftYCap = -130.f;
const float Player::LiftXCap = 250.f;
const float Player::JumpThruAssistSpeed = -40.f;
const float Player::FlyPowerFlashTime = 0.5f;
const float Player::ThrowRecoil = 80.f;
Microsoft::Xna::Framework::Vector2 Player::CarryOffsetTarget = Microsoft::Xna::Framework::Vector2(0.f, -12.f);
const float Player::ChaserStateMaxTime = 4.f;
const float Player::WalkSpeed = 64.f;
const float Player::LowFrictionMult = 0.35f;
const float Player::LowFrictionAirMult = 0.5f;
const float Player::LowFrictionStopTime = 0.15f;
const float Player::HiccupTimeMin = 1.2f;
const float Player::HiccupTimeMax = 1.8f;
const float Player::HiccupDuckMult = 0.5f;
const float Player::HiccupAirBoost = -60.f;
const float Player::HiccupAirVarTime = 0.15f;
const float Player::GliderMaxFall = 40.f;
const float Player::GliderWindMaxFall = 0.f;
const float Player::GliderWindUpFall = -32.f;
const float Player::GliderFastFall = 120.f;
const float Player::GliderSlowFall = 24.f;
const float Player::GliderGravMult = 0.5f;
const float Player::GliderMaxRun = 108.00001f;
const float Player::GliderRunMult = 0.5f;
const float Player::GliderUpMinPickupSpeed = -105.f;
const float Player::GliderDashMinPickupSpeed = -240.f;
const float Player::GliderWallJumpForceTime = 0.26f;
const float Player::DashGliderBoostTime = 0.55f;
const int32_t Player::StNormal = 0;
const int32_t Player::StClimb = 1;
const int32_t Player::StDash = 2;
const int32_t Player::StSwim = 3;
const int32_t Player::StBoost = 4;
const int32_t Player::StRedDash = 5;
const int32_t Player::StHitSquash = 6;
const int32_t Player::StLaunch = 7;
const int32_t Player::StPickup = 8;
const int32_t Player::StDreamDash = 9;
const int32_t Player::StSummitLaunch = 10;
const int32_t Player::StDummy = 11;
const int32_t Player::StIntroWalk = 12;
const int32_t Player::StIntroJump = 13;
const int32_t Player::StIntroRespawn = 14;
const int32_t Player::StIntroWakeUp = 15;
const int32_t Player::StBirdDashTutorial = 16;
const int32_t Player::StFrozen = 17;
const int32_t Player::StReflectionFall = 18;
const int32_t Player::StStarFly = 19;
const int32_t Player::StTempleFall = 20;
const int32_t Player::StCassetteFly = 21;
const int32_t Player::StAttract = 22;
const int32_t Player::StIntroMoonJump = 23;
const int32_t Player::StFlingBird = 24;
const int32_t Player::StIntroThinkForABit = 25;
const System::String Player::TalkSfx = u"player_talk";
System::SharedPtr<Monocle::Chooser<System::String>> Player::idleColdOptions;
System::SharedPtr<Monocle::Chooser<System::String>> Player::idleNoBackpackOptions;
System::SharedPtr<Monocle::Chooser<System::String>> Player::idleWarmOptions;
Microsoft::Xna::Framework::Color Player::NormalHairColor;
Microsoft::Xna::Framework::Color Player::FlyPowerHairColor;
Microsoft::Xna::Framework::Color Player::UsedHairColor;
Microsoft::Xna::Framework::Color Player::FlashHairColor = Microsoft::Xna::Framework::Color::get_White();
Microsoft::Xna::Framework::Color Player::TwoDashesHairColor;
Microsoft::Xna::Framework::Color Player::NormalBadelineHairColor = BadelineOldsite::HairColor;
Microsoft::Xna::Framework::Color Player::UsedBadelineHairColor;
Microsoft::Xna::Framework::Color Player::TwoDashesBadelineHairColor;
const float Player::LaunchedBoostCheckSpeedSq = 10000.f;
const float Player::LaunchedJumpCheckSpeedSq = 48400.f;
const float Player::LaunchedMinSpeedSq = 19600.f;
const float Player::LaunchedDoubleSpeedSq = 22500.f;
const float Player::SideBounceSpeed = 240.f;
const float Player::SideBounceThreshold = 240.f;
const float Player::SideBounceForceMoveXTime = 0.3f;
const float Player::SpacePhysicsMult = 0.6f;
const float Player::WallBoosterSpeed = -160.f;
const float Player::WallBoosterLiftSpeed = -80.f;
const float Player::WallBoosterAccel = 600.f;
const float Player::WallBoostingHopHSpeed = 100.f;
const float Player::WallBoosterOverTopSpeed = -180.f;
const float Player::IceBoosterSpeed = 40.f;
const float Player::IceBoosterAccel = 300.f;
const float Player::SwimYSpeedMult = 0.5f;
const float Player::SwimMaxRise = -60.f;
const float Player::SwimVDeccel = 600.f;
const float Player::SwimMax = 80.f;
const float Player::SwimUnderwaterMax = 60.f;
const float Player::SwimAccel = 600.f;
const float Player::SwimReduce = 400.f;
const float Player::SwimDashSpeedMult = 0.75f;
const float Player::HitSquashNoMoveTime = 0.1f;
const float Player::HitSquashFriction = 800.f;
const float Player::StarFlyTransformDeccel = 1000.f;
const float Player::StarFlyTime = 2.f;
const float Player::StarFlyStartSpeed = 250.f;
const float Player::StarFlyTargetSpeed = 140.f;
const float Player::StarFlyMaxSpeed = 190.f;
const float Player::StarFlyMaxLerpTime = 1.f;
const float Player::StarFlySlowSpeed = 91.f;
const float Player::StarFlyAccel = 1000.f;
const float Player::StarFlyRotateSpeed = 5.5850534f;
const float Player::StarFlyEndX = 160.f;
const float Player::StarFlyEndXVarJumpTime = 0.1f;
const float Player::StarFlyEndFlashDuration = 0.5f;
const float Player::StarFlyEndNoBounceTime = 0.2f;
const float Player::StarFlyWallBounce = -0.5f;
const float Player::StarFlyMaxExitY = 0.f;
const float Player::StarFlyMaxExitX = 140.f;
const float Player::StarFlyExitUp = -100.f;

Player::__StaticConstructor__ Player::s_constructor__;

bool Player::get_Dead()
{
    return pr_Dead;
}

void Player::set_Dead(bool value)
{
    pr_Dead = value;
}

Microsoft::Xna::Framework::Vector2 Player::get_CameraTarget()
{
    Microsoft::Xna::Framework::Vector2 vector = System::Default<Microsoft::Xna::Framework::Vector2>();
    Microsoft::Xna::Framework::Vector2 vector2(Celeste::Actor::get_X() - 160.f, Celeste::Actor::get_Y() - 90.f);
    if (this->StateMachine->get_State() != 18)
    {
        vector2 += Microsoft::Xna::Framework::Vector2(this->level->CameraOffset->X, this->level->CameraOffset->Y);
    }
    if (this->StateMachine->get_State() == 19)
    {
        vector2.X += 0.2f * this->Speed.X;
        vector2.Y += 0.2f * this->Speed.Y;
    }
    else if (this->StateMachine->get_State() == 5)
    {
        vector2.X += (float)(48 * System::Math::Sign(this->Speed.X));
        vector2.Y += (float)(48 * System::Math::Sign(this->Speed.Y));
    }
    else if (this->StateMachine->get_State() == 10)
    {
        vector2.Y -= 64.f;
    }
    else if (this->StateMachine->get_State() == 18)
    {
        vector2.Y += 32.f;
    }
    if (this->CameraAnchorLerp.Length() > 0.f)
    {
        if (this->CameraAnchorIgnoreX && !this->CameraAnchorIgnoreY)
        {
            vector2.Y = Microsoft::Xna::Framework::MathHelper::Lerp(vector2.Y, this->CameraAnchor.Y, this->CameraAnchorLerp.Y);
        }
        else if (!this->CameraAnchorIgnoreX && this->CameraAnchorIgnoreY)
        {
            vector2.X = Microsoft::Xna::Framework::MathHelper::Lerp(vector2.X, this->CameraAnchor.X, this->CameraAnchorLerp.X);
        }
        else if (this->CameraAnchorLerp.X == this->CameraAnchorLerp.Y)
        {
            vector2 = Microsoft::Xna::Framework::Vector2::Lerp(vector2, this->CameraAnchor, this->CameraAnchorLerp.X);
        }
        else
        {
            vector2.X = Microsoft::Xna::Framework::MathHelper::Lerp(vector2.X, this->CameraAnchor.X, this->CameraAnchorLerp.X);
            vector2.Y = Microsoft::Xna::Framework::MathHelper::Lerp(vector2.Y, this->CameraAnchor.Y, this->CameraAnchorLerp.Y);
        }
    }
    if (this->EnforceLevelBounds)
    {
        vector.X = Microsoft::Xna::Framework::MathHelper::Clamp(vector2.X, (float)this->level->get_Bounds().get_Left(), (float)(this->level->get_Bounds().get_Right() - 320));
        vector.Y = Microsoft::Xna::Framework::MathHelper::Clamp(vector2.Y, (float)this->level->get_Bounds().get_Top(), (float)(this->level->get_Bounds().get_Bottom() - 180));
    }
    else
    {
        vector = vector2;
    }
    if (this->level->CameraLockMode != Level::CameraLockModes->None)
    {
        System::SharedPtr<CameraLocker> component = Celeste::Actor::get_Scene()->get_Tracker()->GetComponent<System::SharedPtr<CameraLocker> >();
        if (this->level->CameraLockMode != Level::CameraLockModes->BoostSequence)
        {
            vector.X = System::Math::Max(vector.X, this->level->Camera->X);
            if (component != nullptr)
            {
                vector.X = System::Math::Min(vector.X, System::Math::Max((float)this->level->get_Bounds().get_Left(), component->get_Entity()->get_X() - component->MaxXOffset));
            }
        }
        if (this->level->CameraLockMode == Level::CameraLockModes->FinalBoss)
        {
            vector.Y = System::Math::Max(vector.Y, this->level->Camera->Y);
            if (component != nullptr)
            {
                vector.Y = System::Math::Min(vector.Y, System::Math::Max((float)this->level->get_Bounds().get_Top(), component->get_Entity()->get_Y() - component->MaxYOffset));
            }
        }
        else if (this->level->CameraLockMode == Level::CameraLockModes->BoostSequence)
        {
            this->level->CameraUpwardMaxY = System::Math::Min(this->level->Camera->Y + 180.f, this->level->CameraUpwardMaxY);
            vector.Y = System::Math::Min(vector.Y, this->level->CameraUpwardMaxY);
            if (component != nullptr)
            {
                vector.Y = System::Math::Max(vector.Y, System::Math::Min((float)(this->level->get_Bounds().get_Bottom() - 180), component->get_Entity()->get_Y() - component->MaxYOffset));
            }
        }
    }
    
    {
        auto entity_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<Killbox> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            if (entity->Collidable && Celeste::Actor::get_Top() < entity->get_Bottom() && Celeste::Actor::get_Right() > entity->get_Left() && Celeste::Actor::get_Left() < entity->get_Right())
            {
                vector.Y = System::Math::Min(vector.Y, entity->get_Top() - 180.f);
            }
        }
    }
    return vector;
}

bool Player::get_CanRetry()
{
    int32_t state = this->StateMachine->get_State();
    return state - 12 > 3 && state != 18 && state != 25;
}

bool Player::get_TimePaused()
{
    if (this->get_Dead())
    {
        return true;
    }
    int32_t state = this->StateMachine->get_State();
    return state == 10 || state - 12 <= 3 || state == 25;
}

bool Player::get_InControl()
{
    switch (this->StateMachine->get_State())
    {
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 23:
        case 25:
            return false;
        
        default: 
            return true;
        
    }
}

PlayerInventory Player::get_Inventory()
{
    if (this->level != nullptr && this->level->Session != nullptr)
    {
        return this->level->Session->Inventory;
    }
    return PlayerInventory::Default;
}

bool Player::get_OnSafeGround()
{
    return pr_OnSafeGround;
}

void Player::set_OnSafeGround(bool value)
{
    pr_OnSafeGround = value;
}

bool Player::get_LoseShards()
{
    return this->onGround;
}

int32_t Player::get_MaxDashes()
{
    if (SaveData::Instance->Assists.DashMode != Celeste::Assists::DashModes::Normal && !this->level->InCutscene)
    {
        return 2;
    }
    return this->get_Inventory().Dashes;
}

Microsoft::Xna::Framework::Vector2 Player::get_LiftBoost()
{
    Microsoft::Xna::Framework::Vector2 liftSpeed = Celeste::Actor::get_LiftSpeed();
    if (System::Math::Abs(liftSpeed.X) > 250.f)
    {
        liftSpeed.X = 250.f * (float)System::Math::Sign(liftSpeed.X);
    }
    if (liftSpeed.Y > 0.f)
    {
        liftSpeed.Y = 0.f;
    }
    else if (liftSpeed.Y < -130.f)
    {
        liftSpeed.Y = -130.f;
    }
    return liftSpeed;
}

bool Player::get_Ducking()
{
    return Celeste::Actor::get_Collider() == this->duckHitbox || Celeste::Actor::get_Collider() == this->duckHurtbox;
}

void Player::set_Ducking(bool value)
{
    if (value)
    {
        Celeste::Actor::set_Collider(this->duckHitbox);
        this->hurtbox = this->duckHurtbox;
        return;
    }
    Celeste::Actor::set_Collider(this->normalHitbox);
    this->hurtbox = this->normalHurtbox;
}

bool Player::get_CanUnDuck()
{
    if (!this->get_Ducking())
    {
        return true;
    }
    System::SharedPtr<Monocle::Collider> collider = Celeste::Actor::get_Collider();
    Celeste::Actor::set_Collider(this->normalHitbox);
    bool result = !Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >();
    Celeste::Actor::set_Collider(collider);
    return result;
}

System::SharedPtr<Holdable> Player::get_Holding()
{
    return pr_Holding;
}

void Player::set_Holding(System::SharedPtr<Holdable> value)
{
    pr_Holding = value;
}

bool Player::get_IsTired()
{
    return this->get_CheckStamina() < 20.f;
}

float Player::get_CheckStamina()
{
    if (this->wallBoostTimer > 0.f)
    {
        return this->Stamina + 27.5f;
    }
    return this->Stamina;
}

bool Player::get_DashAttacking()
{
    return this->dashAttackTimer > 0.f || this->StateMachine->get_State() == 5;
}

bool Player::get_CanDash()
{
    return (Input::get_CrouchDashPressed() || Input::get_DashPressed()) && this->dashCooldownTimer <= 0.f && this->Dashes > 0 && (TalkComponent::PlayerOver == nullptr || !Input::Talk->get_Pressed()) && (this->LastBooster == nullptr || !this->LastBooster->Ch9HubTransition || !this->LastBooster->get_BoostingPlayer());
}

bool Player::get_StartedDashing()
{
    return pr_StartedDashing;
}

void Player::set_StartedDashing(bool value)
{
    pr_StartedDashing = value;
}

bool Player::get_SuperWallJumpAngleCheck()
{
    return System::Math::Abs(this->DashDir.X) <= 0.2f && this->DashDir.Y <= -0.75f;
}

bool Player::get_AtAttractTarget()
{
    return this->StateMachine->get_State() == 22 && Celeste::Actor::get_ExactPosition() == this->attractTo;
}

void Player::_anonymous_method_0(System::SharedPtr<Player> self, System::String anim)
{
    if (Celeste::Actor::get_Scene() != nullptr && !this->get_Dead() && this->Sprite->Visible)
    {
        int32_t currentAnimationFrame = this->Sprite->get_CurrentAnimationFrame();
        if ((System::ObjectExt::Equals(anim, u"runSlow_carry") && (currentAnimationFrame == 0 || currentAnimationFrame == 6)) || (System::ObjectExt::Equals(anim, u"runFast") && (currentAnimationFrame == 0 || currentAnimationFrame == 6)) || (System::ObjectExt::Equals(anim, u"runSlow") && (currentAnimationFrame == 0 || currentAnimationFrame == 6)) || (System::ObjectExt::Equals(anim, u"walk") && (currentAnimationFrame == 0 || currentAnimationFrame == 6)) || (System::ObjectExt::Equals(anim, u"runStumble") && currentAnimationFrame == 6) || (System::ObjectExt::Equals(anim, u"flip") && currentAnimationFrame == 4) || (System::ObjectExt::Equals(anim, u"runWind") && (currentAnimationFrame == 0 || currentAnimationFrame == 6)) || (System::ObjectExt::Equals(anim, u"idleC") && this->Sprite->get_Mode() == Celeste::PlayerSpriteMode::MadelineNoBackpack && (currentAnimationFrame == 3 || currentAnimationFrame == 6 || currentAnimationFrame == 8 || currentAnimationFrame == 11)) || (System::ObjectExt::Equals(anim, u"carryTheoWalk") && (currentAnimationFrame == 0 || currentAnimationFrame == 6)) || (System::ObjectExt::Equals(anim, u"push") && (currentAnimationFrame == 8 || currentAnimationFrame == 15)))
        {
            System::SharedPtr<Platform> platformByPriority = SurfaceIndex::GetPlatformByPriority(Monocle::Entity::CollideAll<System::SharedPtr<Platform> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY(), this->temp));
            if (platformByPriority != nullptr)
            {
                this->Play(u"event:/char/madeline/footstep", u"surface_index", (float)platformByPriority->GetStepSoundIndex(System::MakeSharedPtr(this)));
            }
        }
        else if ((System::ObjectExt::Equals(anim, u"climbUp") && currentAnimationFrame == 5) || (System::ObjectExt::Equals(anim, u"climbDown") && currentAnimationFrame == 5))
        {
            System::SharedPtr<Platform> platformByPriority2 = SurfaceIndex::GetPlatformByPriority(Monocle::Entity::CollideAll<System::SharedPtr<Solid> >(Celeste::Actor::get_Center() + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->Facing, this->temp));
            if (platformByPriority2 != nullptr)
            {
                this->Play(u"event:/char/madeline/handhold", u"surface_index", (float)platformByPriority2->GetWallSoundIndex(System::MakeSharedPtr(this), (int32_t)this->Facing));
            }
        }
        else if (System::ObjectExt::Equals(anim, u"wakeUp") && currentAnimationFrame == 19)
        {
            this->Play(u"event:/char/madeline/campfire_stand", nullptr, 0.f);
        }
        else if (System::ObjectExt::Equals(anim, u"sitDown") && currentAnimationFrame == 12)
        {
            this->Play(u"event:/char/madeline/summit_sit", nullptr, 0.f);
        }
        if (System::ObjectExt::Equals(anim, u"push") && (currentAnimationFrame == 8 || currentAnimationFrame == 15))
        {
            Dust::BurstFG(this->Position + Microsoft::Xna::Framework::Vector2((float)(-this->Facing * (Facings)5), -1.f), Calc::Angle(Microsoft::Xna::Framework::Vector2((float)(-(float)this->Facing), -0.5f)), 1, 0.f, nullptr);
        }
    }
}

void Player::_anonymous_method_1(System::SharedPtr<Player> self, System::String anim)
{
    if (Celeste::Actor::get_Scene() != nullptr && !this->get_Dead() && this->Sprite->get_CurrentAnimationID() == u"idle" && !this->level->InCutscene && this->idleTimer > 3.f && Calc::Chance(Calc::Random, 0.2f))
    {
        System::String text;
        if (this->Sprite->get_Mode() == Celeste::PlayerSpriteMode::Madeline)
        {
            text = ((static_cast<Session::CoreModes>(this->level->CoreMode) == Celeste::Session::CoreModes::Hot) ? Player::idleWarmOptions : Player::idleColdOptions)->Choose();
        }
        else
        {
            text = Player::idleNoBackpackOptions->Choose();
        }
        if (!System::String::IsNullOrEmpty(text) && this->Sprite->Has(text))
        {
            this->Sprite->Play(text, false, false);
            if (this->Sprite->get_Mode() == Celeste::PlayerSpriteMode::Madeline)
            {
                if (text == u"idleB")
                {
                    this->idleSfx = this->Play(u"event:/char/madeline/idle_scratch", nullptr, 0.f);
                    return;
                }
                if (text == u"idleC")
                {
                    this->idleSfx = this->Play(u"event:/char/madeline/idle_sneeze", nullptr, 0.f);
                    return;
                }
            }
            else if (text == u"idleA")
            {
                this->idleSfx = this->Play(u"event:/char/madeline/idle_crackknuckles", nullptr, 0.f);
            }
        }
    }
}

void Player::_anonymous_method_2(System::SharedPtr<Player> self, System::String last, System::String next)
{
    if ((last == u"idleB" || last == u"idleC") && next != nullptr && !next.StartsWith(u"idle") && this->idleSfx != nullptr)
    {
        Audio::Stop(this->idleSfx, true);
    }
}

Player::Player(Microsoft::Xna::Framework::Vector2 position, PlayerSpriteMode spriteMode)
    : Actor(Microsoft::Xna::Framework::Vector2((float)((int32_t)position.X), (float)((int32_t)position.Y)))
    , pr_Dead(false), pr_OnSafeGround(false), pr_StartedDashing(false), Facing(((Celeste::Facings)0))
    , CameraAnchorIgnoreX(false), CameraAnchorIgnoreY(false), ForceCameraUpdate(false), Dashes(0), Stamina(110.f)
    , StrawberriesBlocked(false), DummyAutoAnimate(true), FlipInReflection(false), JustRespawned(false)
    , EnforceLevelBounds(true), StrawberryCollectIndex(0), StrawberryCollectResetTimer(0), AutoJump(false)
    , AutoJumpTimer(0), MuffleLanding(false), IntroType(((Celeste::Player::IntroTypes)0))
    , DefaultSpriteMode(((Celeste::PlayerSpriteMode)0)), DummyMoving(false), DummyGravity(true), DummyFriction(true)
    , DummyMaxspeed(true), onGround(false), wasOnGround(false), moveX(0), flash(false), wasDucking(false)
    , climbTriggerDir(0), holdCannotDuck(false), windMovedUp(false), idleTimer(0), jumpGraceTimer(0), varJumpSpeed(0)
    , varJumpTimer(0), forceMoveX(0), forceMoveXTimer(0), hopWaitX(0), hopWaitXSpeed(0), dashCooldownTimer(0)
    , dashRefillCooldownTimer(0), wallSlideTimer(1.2f), wallSlideDir(0), climbNoMoveTimer(0), introEase(0)
    , wallSpeedRetentionTimer(0), wallSpeedRetained(0), wallBoostDir(0), wallBoostTimer(0), maxFall(0)
    , dashAttackTimer(0), gliderBoostTimer(0), wasTired(false), highestAirY(0), dashStartedOnGround(false)
    , fastJump(false), lastClimbMove(0), noWindTimer(0), dreamDashCanEndTimer(0), playFootstepOnLand(0)
    , minHoldTimer(0), calledDashEvents(false), lastDashes(0), startHairCount(0), launched(false), launchedTimer(0)
    , dashTrailTimer(0), dashTrailCounter(0), canCurveDash(false), lowFrictionStopTimer(0), hiccupTimer(0)
    , activeSounds(System::MakeObject<System::Collections::Generic::List<Player::ChaserStateSound>>())
    , explodeLaunchBoostTimer(0), explodeLaunchBoostSpeed(0), demoDashed(false)
    , normalHitbox(System::MakeObject<Hitbox>(8.f, 11.f, -4.f, -11.f))
    , duckHitbox(System::MakeObject<Hitbox>(8.f, 6.f, -4.f, -6.f))
    , normalHurtbox(System::MakeObject<Hitbox>(8.f, 9.f, -4.f, -11.f))
    , duckHurtbox(System::MakeObject<Hitbox>(8.f, 4.f, -4.f, -6.f))
    , starFlyHitbox(System::MakeObject<Hitbox>(8.f, 8.f, -4.f, -10.f))
    , starFlyHurtbox(System::MakeObject<Hitbox>(6.f, 6.f, -3.f, -9.f))
    , normalLightOffset(Microsoft::Xna::Framework::Vector2(0.f, -8.f))
    , duckingLightOffset(Microsoft::Xna::Framework::Vector2(0.f, -3.f))
    , temp(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Entity>>>()), hairFlashTimer(0)
    , startHairCalled(false), windTimeout(0), windHairTimer(0), wallBoosting(false), wasDashB(false), boostRed(false)
    , hitSquashNoMoveTimer(0), summitLaunchTargetX(0), summitLaunchParticleTimer(0), dreamJump(false), starFlyTimer(0)
    , starFlyTransforming(false), starFlySpeedLerp(0), cassetteFlyLerp(0), IntroWalkDirection(((Celeste::Facings)0))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->starFlyColor = Calc::HexToColor(u"ffd65c");
    
    Input::ResetGrab();
    this->DefaultSpriteMode = spriteMode;
    Celeste::Actor::set_Depth(0);
    Celeste::Actor::set_Tag(BitTag::to_Int32(Tags::Persistent));
    if (SaveData::Instance != nullptr && SaveData::Instance->Assists.PlayAsBadeline)
    {
        spriteMode = Celeste::PlayerSpriteMode::MadelineAsBadeline;
    }
    this->Sprite = System::MakeObject<PlayerSprite>(spriteMode);
    Monocle::Entity::Add(this->Hair = System::MakeObject<PlayerHair>(this->Sprite));
    Monocle::Entity::Add(this->Sprite);
    if (spriteMode == Celeste::PlayerSpriteMode::MadelineAsBadeline)
    {
        this->Hair->Color = Player::NormalBadelineHairColor;
    }
    else
    {
        this->Hair->Color = Player::NormalHairColor;
    }
    this->startHairCount = this->Sprite->HairCount;
    this->sweatSprite = GFX::SpriteBank->Create(u"player_sweat");
    Monocle::Entity::Add(this->sweatSprite);
    Celeste::Actor::set_Collider(this->normalHitbox);
    this->hurtbox = this->normalHurtbox;
    this->onCollideH = System::Delegate<void(CollisionData)>(&Player::OnCollideH, this);
    this->onCollideV = System::Delegate<void(CollisionData)>(&Player::OnCollideV, this);
    this->StateMachine = System::MakeObject<Monocle::StateMachine>(26);
    this->StateMachine->SetCallbacks(0, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::NormalUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(nullptr), static_cast<System::Action<>>(System::Delegate<void()>(&Player::NormalBegin, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::NormalEnd, this)));
    this->StateMachine->SetCallbacks(1, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::ClimbUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(nullptr), static_cast<System::Action<>>(System::Delegate<void()>(&Player::ClimbBegin, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::ClimbEnd, this)));
    this->StateMachine->SetCallbacks(2, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::DashUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Player::DashCoroutine, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::DashBegin, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::DashEnd, this)));
    this->StateMachine->SetCallbacks(3, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::SwimUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(nullptr), static_cast<System::Action<>>(System::Delegate<void()>(&Player::SwimBegin, this)), static_cast<System::Action<>>(nullptr));
    this->StateMachine->SetCallbacks(4, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::BoostUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Player::BoostCoroutine, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::BoostBegin, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::BoostEnd, this)));
    this->StateMachine->SetCallbacks(5, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::RedDashUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Player::RedDashCoroutine, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::RedDashBegin, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::RedDashEnd, this)));
    this->StateMachine->SetCallbacks(6, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::HitSquashUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(nullptr), static_cast<System::Action<>>(System::Delegate<void()>(&Player::HitSquashBegin, this)), static_cast<System::Action<>>(nullptr));
    this->StateMachine->SetCallbacks(7, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::LaunchUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(nullptr), static_cast<System::Action<>>(System::Delegate<void()>(&Player::LaunchBegin, this)), static_cast<System::Action<>>(nullptr));
    this->StateMachine->SetCallbacks(8, static_cast<System::Func<int32_t>>(nullptr), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Player::PickupCoroutine, this)), static_cast<System::Action<>>(nullptr), static_cast<System::Action<>>(nullptr));
    this->StateMachine->SetCallbacks(9, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::DreamDashUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(nullptr), static_cast<System::Action<>>(System::Delegate<void()>(&Player::DreamDashBegin, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::DreamDashEnd, this)));
    this->StateMachine->SetCallbacks(10, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::SummitLaunchUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(nullptr), static_cast<System::Action<>>(System::Delegate<void()>(&Player::SummitLaunchBegin, this)), static_cast<System::Action<>>(nullptr));
    this->StateMachine->SetCallbacks(11, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::DummyUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(nullptr), static_cast<System::Action<>>(System::Delegate<void()>(&Player::DummyBegin, this)), static_cast<System::Action<>>(nullptr));
    this->StateMachine->SetCallbacks(12, static_cast<System::Func<int32_t>>(nullptr), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Player::IntroWalkCoroutine, this)), static_cast<System::Action<>>(nullptr), static_cast<System::Action<>>(nullptr));
    this->StateMachine->SetCallbacks(13, static_cast<System::Func<int32_t>>(nullptr), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Player::IntroJumpCoroutine, this)), static_cast<System::Action<>>(nullptr), static_cast<System::Action<>>(nullptr));
    this->StateMachine->SetCallbacks(14, static_cast<System::Func<int32_t>>(nullptr), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(nullptr), static_cast<System::Action<>>(System::Delegate<void()>(&Player::IntroRespawnBegin, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::IntroRespawnEnd, this)));
    this->StateMachine->SetCallbacks(15, static_cast<System::Func<int32_t>>(nullptr), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Player::IntroWakeUpCoroutine, this)), static_cast<System::Action<>>(nullptr), static_cast<System::Action<>>(nullptr));
    this->StateMachine->SetCallbacks(20, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::TempleFallUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Player::TempleFallCoroutine, this)), static_cast<System::Action<>>(nullptr), static_cast<System::Action<>>(nullptr));
    this->StateMachine->SetCallbacks(18, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::ReflectionFallUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Player::ReflectionFallCoroutine, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::ReflectionFallBegin, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::ReflectionFallEnd, this)));
    this->StateMachine->SetCallbacks(16, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::BirdDashTutorialUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Player::BirdDashTutorialCoroutine, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::BirdDashTutorialBegin, this)), static_cast<System::Action<>>(nullptr));
    this->StateMachine->SetCallbacks(17, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::FrozenUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(nullptr), static_cast<System::Action<>>(nullptr), static_cast<System::Action<>>(nullptr));
    this->StateMachine->SetCallbacks(19, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::StarFlyUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Player::StarFlyCoroutine, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::StarFlyBegin, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::StarFlyEnd, this)));
    this->StateMachine->SetCallbacks(21, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::CassetteFlyUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Player::CassetteFlyCoroutine, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::CassetteFlyBegin, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::CassetteFlyEnd, this)));
    this->StateMachine->SetCallbacks(22, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::AttractUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(nullptr), static_cast<System::Action<>>(System::Delegate<void()>(&Player::AttractBegin, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::AttractEnd, this)));
    this->StateMachine->SetCallbacks(23, static_cast<System::Func<int32_t>>(nullptr), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Player::IntroMoonJumpCoroutine, this)), static_cast<System::Action<>>(nullptr), static_cast<System::Action<>>(nullptr));
    this->StateMachine->SetCallbacks(24, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&Player::FlingBirdUpdate, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Player::FlingBirdCoroutine, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::FlingBirdBegin, this)), static_cast<System::Action<>>(System::Delegate<void()>(&Player::FlingBirdEnd, this)));
    this->StateMachine->SetCallbacks(25, static_cast<System::Func<int32_t>>(nullptr), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&Player::IntroThinkForABitCoroutine, this)), static_cast<System::Action<>>(nullptr), static_cast<System::Action<>>(nullptr));
    Monocle::Entity::Add(this->StateMachine);
    Monocle::Entity::Add(this->Leader = System::MakeObject<Celeste::Leader>(Microsoft::Xna::Framework::Vector2(0.f, -8.f)));
    this->lastAim = Microsoft::Xna::Framework::Vector2::get_UnitX();
    this->Facing = Celeste::Facings::Right;
    this->ChaserStates = System::MakeObject<System::Collections::Generic::List<Player::ChaserState>>();
    this->triggersInside = System::MakeObject<System::Collections::Generic::HashSet<System::SharedPtr<Trigger>>>();
    Monocle::Entity::Add(this->Light = System::MakeObject<VertexLight>(this->normalLightOffset, Microsoft::Xna::Framework::Color::get_White(), 1.f, 32, 64));
    auto self = System::SharedPtr<Player>(this);
    Monocle::Entity::Add(System::MakeObject<WaterInteraction>(static_cast<System::Func<bool>>(static_cast<std::function<bool()>>([self]() -> bool
    {
        return self->StateMachine->get_State() == 2 || self->StateMachine->get_State() == 18;
    })).template AddHeldVariable<System::Func<bool>>("self", self)));
    Monocle::Entity::Add(System::MakeObject<WindMover>(static_cast<System::Action<Microsoft::Xna::Framework::Vector2>>(System::Delegate<void(Microsoft::Xna::Framework::Vector2)>(&Player::WindMove, this))));
    Monocle::Entity::Add(this->wallSlideSfx = System::MakeObject<SoundSource>());
    Monocle::Entity::Add(this->swimSurfaceLoopSfx = System::MakeObject<SoundSource>());
    this->Sprite->OnFrameChange = std::bind(&Player::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    this->Sprite->OnLastFrame = std::bind(&Player::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1);
    this->Sprite->OnChange = std::bind(&Player::_anonymous_method_2, this, System::MakeSharedPtr(this), std::placeholders::_1, std::placeholders::_2);
    Monocle::Entity::Add(this->reflection = System::MakeObject<MirrorReflection>());
}

void Player::ResetSpriteNextFrame(PlayerSpriteMode mode)
{
    this->nextSpriteMode = System::Nullable<PlayerSpriteMode>(mode);
}

void Player::ResetSprite(PlayerSpriteMode mode)
{
    System::String currentAnimationID = this->Sprite->get_CurrentAnimationID();
    int32_t currentAnimationFrame = this->Sprite->get_CurrentAnimationFrame();
    this->Sprite->RemoveSelf();
    Monocle::Entity::Add(this->Sprite = System::MakeObject<PlayerSprite>(mode));
    if (this->Sprite->Has(currentAnimationID))
    {
        this->Sprite->Play(currentAnimationID, false, false);
        if (currentAnimationFrame < this->Sprite->get_CurrentAnimationTotalFrames())
        {
            this->Sprite->SetAnimationFrame(currentAnimationFrame);
        }
    }
    this->Hair->Sprite = this->Sprite;
}

void Player::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    this->lastDashes = (this->Dashes = this->get_MaxDashes());
    System::SharedPtr<SpawnFacingTrigger> spawnFacingTrigger = Monocle::Entity::CollideFirst<System::SharedPtr<SpawnFacingTrigger> >();
    if (spawnFacingTrigger != nullptr)
    {
        this->Facing = spawnFacingTrigger->Facing;
    }
    else if (Celeste::Actor::get_X() > (float)this->level->get_Bounds().get_Center().X && this->IntroType != Celeste::Player::IntroTypes::None)
    {
        this->Facing = Celeste::Facings::Left;
    }
    switch (this->IntroType)
    {
        case Celeste::Player::IntroTypes::Respawn:
            this->StateMachine->set_State(14);
            this->JustRespawned = true;
            break;
        
        case Celeste::Player::IntroTypes::WalkInRight:
            this->IntroWalkDirection = Celeste::Facings::Right;
            this->StateMachine->set_State(12);
            break;
        
        case Celeste::Player::IntroTypes::WalkInLeft:
            this->IntroWalkDirection = Celeste::Facings::Left;
            this->StateMachine->set_State(12);
            break;
        
        case Celeste::Player::IntroTypes::Jump:
            this->StateMachine->set_State(13);
            break;
        
        case Celeste::Player::IntroTypes::WakeUp:
            this->Sprite->Play(u"asleep", false, false);
            this->Facing = Celeste::Facings::Right;
            this->StateMachine->set_State(15);
            break;
        
        case Celeste::Player::IntroTypes::Fall:
            this->StateMachine->set_State(18);
            break;
        
        case Celeste::Player::IntroTypes::TempleMirrorVoid:
            this->StartTempleMirrorVoidSleep();
            break;
        
        case Celeste::Player::IntroTypes::None:
            this->StateMachine->set_State(0);
            break;
        
        case Celeste::Player::IntroTypes::ThinkForABit:
            this->StateMachine->set_State(25);
            break;
        
        default:
            break;
    }
    this->IntroType = Celeste::Player::IntroTypes::Transition;
    this->StartHair();
    this->PreviousPosition = this->Position;
}

void Player::StartTempleMirrorVoidSleep()
{
    this->Sprite->Play(u"asleep", false, false);
    this->Facing = Celeste::Facings::Right;
    this->StateMachine->set_State(11);
    this->StateMachine->Locked = true;
    this->DummyAutoAnimate = false;
    this->DummyGravity = false;
}

void Player::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Removed(scene);
    this->level.reset();
    Audio::Stop(this->conveyorLoopSfx, true);
    
    {
        auto trigger_enumerator = (this->triggersInside)->GetEnumerator();
        while (trigger_enumerator->MoveNext())
        {
            auto&& trigger = trigger_enumerator->get_Current();
            
            trigger->Triggered = false;
            trigger->OnLeave(System::MakeSharedPtr(this));
        }
    }
    this->triggersInside->Clear();
}

void Player::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::SceneEnd(scene);
    Audio::Stop(this->conveyorLoopSfx, true);
}

void Player::Render()
{
    if (SaveData::Instance->Assists.InvisibleMotion && this->get_InControl())
    {
        if (!this->onGround && this->StateMachine->get_State() != 1 && this->StateMachine->get_State() != 3)
        {
            return;
        }
        if (this->Speed.LengthSquared() > 800.f)
        {
            return;
        }
    }
    Microsoft::Xna::Framework::Vector2 renderPosition = this->Sprite->get_RenderPosition();
    this->Sprite->set_RenderPosition(Calc::Floor(this->Sprite->get_RenderPosition()));
    if (this->StateMachine->get_State() == 14)
    {
        DeathEffect::Draw(Celeste::Actor::get_Center() + this->deadOffset, this->Hair->Color, this->introEase);
    }
    else
    {
        if (this->StateMachine->get_State() != 19)
        {
            if (this->get_IsTired() && this->flash)
            {
                this->Sprite->Color = Microsoft::Xna::Framework::Color::get_Red();
            }
            else
            {
                this->Sprite->Color = Microsoft::Xna::Framework::Color::get_White();
            }
        }
        if (this->reflection->IsRendering && this->FlipInReflection)
        {
            this->Facing = (Facings)-this->Facing;
            this->Hair->Facing = this->Facing;
        }
        System::SharedPtr<PlayerSprite> sprite = this->Sprite;
        sprite->Scale.X = sprite->Scale.X * (float)this->Facing;
        if (this->sweatSprite->get_LastAnimationID() == u"idle")
        {
            this->sweatSprite->Scale = this->Sprite->Scale;
        }
        else
        {
            this->sweatSprite->Scale.Y = this->Sprite->Scale.Y;
            this->sweatSprite->Scale.X = System::Math::Abs(this->Sprite->Scale.X) * (float)System::Math::Sign(this->sweatSprite->Scale.X);
        }
        Monocle::Entity::Render();
        if (this->Sprite->get_CurrentAnimationID() == u"startStarFly")
        {
            float scale = (float)this->Sprite->get_CurrentAnimationFrame() / (float)this->Sprite->get_CurrentAnimationTotalFrames();
            GFX::Game->GetAtlasSubtexturesAt(u"characters/player/startStarFlyWhite", this->Sprite->get_CurrentAnimationFrame())->Draw(this->Sprite->get_RenderPosition(), this->Sprite->Origin, this->starFlyColor * scale, this->Sprite->Scale, this->Sprite->Rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects::None);
        }
        System::SharedPtr<PlayerSprite> sprite2 = this->Sprite;
        sprite2->Scale.X = sprite2->Scale.X * (float)this->Facing;
        if (this->reflection->IsRendering && this->FlipInReflection)
        {
            this->Facing = (Facings)-this->Facing;
            this->Hair->Facing = this->Facing;
        }
    }
    this->Sprite->set_RenderPosition(renderPosition);
}

void Player::DebugRender(System::SharedPtr<Monocle::Camera> camera)
{
    Monocle::Entity::DebugRender(camera);
    System::SharedPtr<Monocle::Collider> collider = Celeste::Actor::get_Collider();
    Celeste::Actor::set_Collider(this->hurtbox);
    Draw::HollowRect(Celeste::Actor::get_Collider(), Microsoft::Xna::Framework::Color::get_Lime());
    Celeste::Actor::set_Collider(collider);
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
void Player::Update()
{
    if (SaveData::Instance->Assists.InfiniteStamina)
    {
        this->Stamina = 110.f;
    }
    this->PreviousPosition = this->Position;
    if (this->nextSpriteMode != nullptr)
    {
        this->ResetSprite(this->nextSpriteMode.get_Value());
        this->nextSpriteMode.reset();
    }
    this->climbTriggerDir = 0;
    if (SaveData::Instance->Assists.Hiccups)
    {
        if (this->hiccupTimer <= 0.f)
        {
            this->hiccupTimer = Calc::Range(this->level->HiccupRandom, 1.2f, 1.8f);
        }
        if (this->get_Ducking())
        {
            this->hiccupTimer -= Engine::get_DeltaTime() * 0.5f;
        }
        else
        {
            this->hiccupTimer -= Engine::get_DeltaTime();
        }
        if (this->hiccupTimer <= 0.f)
        {
            this->HiccupJump();
        }
    }
    if (this->gliderBoostTimer > 0.f)
    {
        this->gliderBoostTimer -= Engine::get_DeltaTime();
    }
    if (this->lowFrictionStopTimer > 0.f)
    {
        this->lowFrictionStopTimer -= Engine::get_DeltaTime();
    }
    if (this->explodeLaunchBoostTimer > 0.f)
    {
        if (Input::MoveX->Value == System::Math::Sign(this->explodeLaunchBoostSpeed))
        {
            this->Speed.X = this->explodeLaunchBoostSpeed;
            this->explodeLaunchBoostTimer = 0.f;
        }
        else
        {
            this->explodeLaunchBoostTimer -= Engine::get_DeltaTime();
        }
    }
    this->StrawberryCollectResetTimer -= Engine::get_DeltaTime();
    if (this->StrawberryCollectResetTimer <= 0.f)
    {
        this->StrawberryCollectIndex = 0;
    }
    this->idleTimer += Engine::get_DeltaTime();
    if (this->level != nullptr && this->level->InCutscene)
    {
        this->idleTimer = -5.f;
    }
    else if (this->Speed.X != 0.f || this->Speed.Y != 0.f)
    {
        this->idleTimer = 0.f;
    }
    if (!this->get_Dead())
    {
        Audio::set_MusicUnderwater(this->UnderwaterMusicCheck());
    }
    if (this->JustRespawned && this->Speed != Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        this->JustRespawned = false;
    }
    if (this->StateMachine->get_State() == 9)
    {
        this->onGround = (System::setter_wrap(static_cast<Player*>(this), &Player::set_OnSafeGround, false));
    }
    else if (this->Speed.Y >= 0.f)
    {
        System::SharedPtr<Platform> platform = Monocle::Entity::CollideFirst<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY());
        if (platform == nullptr)
        {
            platform = Monocle::Entity::CollideFirstOutside<System::SharedPtr<JumpThru> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY());
        }
        if (platform != nullptr)
        {
            this->onGround = true;
            this->set_OnSafeGround(platform->Safe);
        }
        else
        {
            this->onGround = (System::setter_wrap(static_cast<Player*>(this), &Player::set_OnSafeGround, false));
        }
    }
    else
    {
        this->onGround = (System::setter_wrap(static_cast<Player*>(this), &Player::set_OnSafeGround, false));
    }
    if (this->StateMachine->get_State() == 3)
    {
        this->set_OnSafeGround(true);
    }
    if (this->get_OnSafeGround())
    {
        {
            System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator>(Celeste::Actor::get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<SafeGroundBlocker> >()->GetEnumerator());
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
            // ------------------------------------------
            
            try
            {
                while (enumerator->MoveNext())
                {
                    if ((System::ExplicitCast<Celeste::SafeGroundBlocker>(enumerator->get_Current()))->Check(System::MakeSharedPtr(this)))
                    {
                        this->set_OnSafeGround(false);
                        break;
                    }
                }
            }
            catch(...)
            {
                __dispose_guard_0.SetCurrentException(std::current_exception());
            }
        }
    }
    this->playFootstepOnLand -= Engine::get_DeltaTime();
    if (this->onGround)
    {
        this->highestAirY = Celeste::Actor::get_Y();
    }
    else
    {
        this->highestAirY = System::Math::Min(Celeste::Actor::get_Y(), this->highestAirY);
    }
    if (Celeste::Actor::get_Scene()->OnInterval(0.05f))
    {
        this->flash = !this->flash;
    }
    if (this->wallSlideDir != 0)
    {
        this->wallSlideTimer = System::Math::Max(this->wallSlideTimer - Engine::get_DeltaTime(), 0.f);
        this->wallSlideDir = 0;
    }
    if (this->wallBoostTimer > 0.f)
    {
        this->wallBoostTimer -= Engine::get_DeltaTime();
        if (this->moveX == this->wallBoostDir)
        {
            this->Speed.X = 130.f * (float)this->moveX;
            this->Stamina += 27.5f;
            this->wallBoostTimer = 0.f;
            this->sweatSprite->Play(u"idle", false, false);
        }
    }
    if (this->onGround && this->StateMachine->get_State() != 1)
    {
        this->AutoJump = false;
        this->Stamina = 110.f;
        this->wallSlideTimer = 1.2f;
    }
    if (this->dashAttackTimer > 0.f)
    {
        this->dashAttackTimer -= Engine::get_DeltaTime();
    }
    if (this->onGround)
    {
        this->dreamJump = false;
        this->jumpGraceTimer = 0.1f;
    }
    else if (this->jumpGraceTimer > 0.f)
    {
        this->jumpGraceTimer -= Engine::get_DeltaTime();
    }
    if (this->dashCooldownTimer > 0.f)
    {
        this->dashCooldownTimer -= Engine::get_DeltaTime();
    }
    if (this->dashRefillCooldownTimer > 0.f)
    {
        this->dashRefillCooldownTimer -= Engine::get_DeltaTime();
    }
    else if (SaveData::Instance->Assists.DashMode == Celeste::Assists::DashModes::Infinite && !this->level->InCutscene)
    {
        this->RefillDash();
    }
    else if (!this->get_Inventory().NoRefills)
    {
        if (this->StateMachine->get_State() == 3)
        {
            this->RefillDash();
        }
        else if (this->onGround && (Monocle::Entity::CollideCheck<System::SharedPtr<Solid>,System::SharedPtr<NegaBlock> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY()) || Monocle::Entity::CollideCheckOutside<System::SharedPtr<JumpThru> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY())) && (!Monocle::Entity::CollideCheck<System::SharedPtr<Spikes> >(this->Position) || SaveData::Instance->Assists.Invincible))
        {
            this->RefillDash();
        }
    }
    if (this->varJumpTimer > 0.f)
    {
        this->varJumpTimer -= Engine::get_DeltaTime();
    }
    if (this->AutoJumpTimer > 0.f)
    {
        if (this->AutoJump)
        {
            this->AutoJumpTimer -= Engine::get_DeltaTime();
            if (this->AutoJumpTimer <= 0.f)
            {
                this->AutoJump = false;
            }
        }
        else
        {
            this->AutoJumpTimer = 0.f;
        }
    }
    if (this->forceMoveXTimer > 0.f)
    {
        this->forceMoveXTimer -= Engine::get_DeltaTime();
        this->moveX = this->forceMoveX;
    }
    else
    {
        this->moveX = Input::MoveX->Value;
        this->climbHopSolid.reset();
    }
    if (this->climbHopSolid != nullptr && !this->climbHopSolid->Collidable)
    {
        this->climbHopSolid.reset();
    }
    else if (this->climbHopSolid != nullptr && this->climbHopSolid->Position != this->climbHopSolidPosition)
    {
        Microsoft::Xna::Framework::Vector2 vector = this->climbHopSolid->Position - this->climbHopSolidPosition;
        this->climbHopSolidPosition = this->climbHopSolid->Position;
        Celeste::Actor::MoveHExact((int32_t)vector.X, static_cast<Collision>(nullptr), nullptr);
        Celeste::Actor::MoveVExact((int32_t)vector.Y, static_cast<Collision>(nullptr), nullptr);
    }
    if (this->noWindTimer > 0.f)
    {
        this->noWindTimer -= Engine::get_DeltaTime();
    }
    if (this->moveX != 0 && this->get_InControl() && this->StateMachine->get_State() != 1 && this->StateMachine->get_State() != 8 && this->StateMachine->get_State() != 5 && this->StateMachine->get_State() != 6)
    {
        Facings facings = (Facings)this->moveX;
        if (facings != this->Facing && this->get_Ducking())
        {
            this->Sprite->Scale = Microsoft::Xna::Framework::Vector2(0.8f, 1.2f);
        }
        this->Facing = facings;
    }
    this->lastAim = Input::GetAimVector(this->Facing);
    if (this->wallSpeedRetentionTimer > 0.f)
    {
        if (System::Math::Sign(this->Speed.X) == -System::Math::Sign(this->wallSpeedRetained))
        {
            this->wallSpeedRetentionTimer = 0.f;
        }
        else if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)System::Math::Sign(this->wallSpeedRetained)))
        {
            this->Speed.X = this->wallSpeedRetained;
            this->wallSpeedRetentionTimer = 0.f;
        }
        else
        {
            this->wallSpeedRetentionTimer -= Engine::get_DeltaTime();
        }
    }
    if (this->hopWaitX != 0)
    {
        if (System::Math::Sign(this->Speed.X) == -this->hopWaitX || this->Speed.Y > 0.f)
        {
            this->hopWaitX = 0;
        }
        else if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->hopWaitX))
        {
            this->lowFrictionStopTimer = 0.15f;
            this->Speed.X = this->hopWaitXSpeed;
            this->hopWaitX = 0;
        }
    }
    if (this->windTimeout > 0.f)
    {
        this->windTimeout -= Engine::get_DeltaTime();
    }
    Microsoft::Xna::Framework::Vector2 forceStrongWindHair = this->windDirection;
    if (this->ForceStrongWindHair.Length() > 0.f)
    {
        forceStrongWindHair = this->ForceStrongWindHair;
    }
    if (this->windTimeout > 0.f && forceStrongWindHair.X != 0.f)
    {
        this->windHairTimer += Engine::get_DeltaTime() * 8.f;
        this->Hair->StepPerSegment = Microsoft::Xna::Framework::Vector2(forceStrongWindHair.X * 5.f, (float)System::Math::Sin((double)this->windHairTimer));
        this->Hair->StepInFacingPerSegment = 0.f;
        this->Hair->StepApproach = 128.f;
        this->Hair->StepYSinePerSegment = 0.f;
    }
    else if (this->Dashes > 1)
    {
        this->Hair->StepPerSegment = Microsoft::Xna::Framework::Vector2((float)System::Math::Sin((double)(Celeste::Actor::get_Scene()->TimeActive * 2.f)) * 0.7f - (float)(this->Facing * (Facings)3), (float)System::Math::Sin((double)(Celeste::Actor::get_Scene()->TimeActive * 1.f)));
        this->Hair->StepInFacingPerSegment = 0.f;
        this->Hair->StepApproach = 90.f;
        this->Hair->StepYSinePerSegment = 1.f;
        System::SharedPtr<PlayerHair> hair = this->Hair;
        hair->StepPerSegment.Y = hair->StepPerSegment.Y + forceStrongWindHair.Y * 2.f;
    }
    else
    {
        this->Hair->StepPerSegment = Microsoft::Xna::Framework::Vector2(0.f, 2.f);
        this->Hair->StepInFacingPerSegment = 0.5f;
        this->Hair->StepApproach = 64.f;
        this->Hair->StepYSinePerSegment = 0.f;
        System::SharedPtr<PlayerHair> hair2 = this->Hair;
        hair2->StepPerSegment.Y = hair2->StepPerSegment.Y + forceStrongWindHair.Y * 0.5f;
    }
    if (this->StateMachine->get_State() == 5)
    {
        this->Sprite->HairCount = 1;
    }
    else if (this->StateMachine->get_State() != 19)
    {
        this->Sprite->HairCount = ((this->Dashes > 1) ? 5 : this->startHairCount);
    }
    if (this->minHoldTimer > 0.f)
    {
        this->minHoldTimer -= Engine::get_DeltaTime();
    }
    if (this->launched)
    {
        if (this->Speed.LengthSquared() < 19600.f)
        {
            this->launched = false;
        }
        else
        {
            float prevVal = this->launchedTimer;
            this->launchedTimer += Engine::get_DeltaTime();
            if (this->launchedTimer >= 0.5f)
            {
                this->launched = false;
                this->launchedTimer = 0.f;
            }
            else if (Calc::OnInterval(this->launchedTimer, prevVal, 0.15f))
            {
                this->level->Add(Engine::get_Pooler()->Create<System::SharedPtr<SpeedRing> >()->Init(Celeste::Actor::get_Center(), Calc::Angle(this->Speed), Microsoft::Xna::Framework::Color::get_White()));
            }
        }
    }
    else
    {
        this->launchedTimer = 0.f;
    }
    if (this->get_IsTired())
    {
        Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Short);
        if (!this->wasTired)
        {
            this->wasTired = true;
        }
    }
    else
    {
        this->wasTired = false;
    }
    Celeste::Actor::Update();
    if (this->get_Ducking())
    {
        this->Light->set_Position(this->duckingLightOffset);
    }
    else
    {
        this->Light->set_Position(this->normalLightOffset);
    }
    if (!this->onGround && this->Speed.Y <= 0.f && (this->StateMachine->get_State() != 1 || this->lastClimbMove == -1) && Monocle::Entity::CollideCheck<System::SharedPtr<JumpThru> >() && !this->JumpThruBoostBlockedCheck())
    {
        Celeste::Actor::MoveV(-40.f * Engine::get_DeltaTime(), static_cast<Collision>(nullptr), nullptr);
    }
    if (!this->onGround && this->get_DashAttacking() && this->DashDir.Y == 0.f && (Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * 3.f) || Monocle::Entity::CollideCheckOutside<System::SharedPtr<JumpThru> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * 3.f)) && !this->DashCorrectCheck(Microsoft::Xna::Framework::Vector2::get_UnitY() * 3.f))
    {
        Celeste::Actor::MoveVExact(3, static_cast<Collision>(nullptr), nullptr);
    }
    if (this->Speed.Y > 0.f && this->get_CanUnDuck() && Celeste::Actor::get_Collider() != this->starFlyHitbox && !this->onGround && this->jumpGraceTimer <= 0.f)
    {
        this->set_Ducking(false);
    }
    if (this->StateMachine->get_State() != 9 && this->StateMachine->get_State() != 22)
    {
        Celeste::Actor::MoveH(this->Speed.X * Engine::get_DeltaTime(), this->onCollideH, nullptr);
    }
    if (this->StateMachine->get_State() != 9 && this->StateMachine->get_State() != 22)
    {
        Celeste::Actor::MoveV(this->Speed.Y * Engine::get_DeltaTime(), this->onCollideV, nullptr);
    }
    if (this->StateMachine->get_State() == 3)
    {
        if (this->Speed.Y < 0.f && this->Speed.Y >= -60.f)
        {
            while (!this->SwimCheck())
            {
                this->Speed.Y = 0.f;
                if (Celeste::Actor::MoveVExact(1, static_cast<Collision>(nullptr), nullptr))
                {
                    break;
                }
            }
        }
    }
    else if (this->StateMachine->get_State() == 0 && this->SwimCheck())
    {
        this->StateMachine->set_State(3);
    }
    else if (this->StateMachine->get_State() == 1 && this->SwimCheck())
    {
        System::SharedPtr<Water> water = Monocle::Entity::CollideFirst<System::SharedPtr<Water> >(this->Position);
        if (water != nullptr && Celeste::Actor::get_Center().Y < water->get_Center().Y)
        {
            while (this->SwimCheck() && !Celeste::Actor::MoveVExact(-1, static_cast<Collision>(nullptr), nullptr))
            {
            }
            if (this->SwimCheck())
            {
                this->StateMachine->set_State(3);
            }
        }
        else
        {
            this->StateMachine->set_State(3);
        }
    }
    if (this->Sprite->get_CurrentAnimationID() != nullptr && System::ObjectExt::Equals(this->Sprite->get_CurrentAnimationID(), u"wallslide") && this->Speed.Y > 0.f)
    {
        if (!this->wallSlideSfx->get_Playing())
        {
            this->Loop(this->wallSlideSfx, u"event:/char/madeline/wallslide");
        }
        System::SharedPtr<Platform> platformByPriority = SurfaceIndex::GetPlatformByPriority(Monocle::Entity::CollideAll<System::SharedPtr<Solid> >(Celeste::Actor::get_Center() + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->Facing, this->temp));
        if (platformByPriority != nullptr)
        {
            this->wallSlideSfx->Param(u"surface_index", (float)platformByPriority->GetWallSoundIndex(System::MakeSharedPtr(this), (int32_t)this->Facing));
        }
    }
    else
    {
        this->Stop(this->wallSlideSfx);
    }
    this->UpdateSprite();
    this->UpdateCarry();
    if (this->StateMachine->get_State() != 18)
    {
        auto entity_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<Trigger> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<Trigger> trigger = System::ExplicitCast<Celeste::Trigger>(entity);
            if (Monocle::Entity::CollideCheck(trigger))
            {
                if (!trigger->Triggered)
                {
                    trigger->Triggered = true;
                    this->triggersInside->TryAdd(trigger);
                    trigger->OnEnter(System::MakeSharedPtr(this));
                }
                trigger->OnStay(System::MakeSharedPtr(this));
            }
            else if (trigger->Triggered)
            {
                this->triggersInside->Remove(trigger);
                trigger->Triggered = false;
                trigger->OnLeave(System::MakeSharedPtr(this));
            }
        }
    }
    this->StrawberriesBlocked = Monocle::Entity::CollideCheck<System::SharedPtr<BlockField> >();
    if (this->get_InControl() || this->ForceCameraUpdate)
    {
        if (this->StateMachine->get_State() == 18)
        {
            this->level->Camera->Position = this->get_CameraTarget();
        }
        else
        {
            Microsoft::Xna::Framework::Vector2 position = this->level->Camera->Position;
            Microsoft::Xna::Framework::Vector2 cameraTarget = this->get_CameraTarget();
            float num = (this->StateMachine->get_State() == 20) ? 8.f : 1.f;
            this->level->Camera->Position = position + (cameraTarget - position) * (1.f - (float)System::Math::Pow((double)(0.01f / num), (double)Engine::get_DeltaTime()));
        }
    }
    if (!this->get_Dead() && this->StateMachine->get_State() != 21)
    {
        System::SharedPtr<Monocle::Collider> collider = Celeste::Actor::get_Collider();
        Celeste::Actor::set_Collider(this->hurtbox);
        {
            System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator>(Celeste::Actor::get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<PlayerCollider> >()->GetEnumerator());
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_1({ enumerator});
            // ------------------------------------------
            
            try
            {
                while (enumerator->MoveNext())
                {
                    if ((System::ExplicitCast<Celeste::PlayerCollider>(enumerator->get_Current()))->Check(System::MakeSharedPtr(this)) && this->get_Dead())
                    {
                        Celeste::Actor::set_Collider(collider);
                        return;
                    }
                }
            }
            catch(...)
            {
                __dispose_guard_1.SetCurrentException(std::current_exception());
            }
        }
        if (Celeste::Actor::get_Collider() == this->hurtbox)
        {
            Celeste::Actor::set_Collider(collider);
        }
    }
    if (this->get_InControl() && !this->get_Dead() && this->StateMachine->get_State() != 9 && this->EnforceLevelBounds)
    {
        this->level->EnforceBounds(System::MakeSharedPtr(this));
    }
    this->UpdateChaserStates();
    this->UpdateHair(true);
    if (this->wasDucking != this->get_Ducking())
    {
        this->wasDucking = this->get_Ducking();
        if (this->wasDucking)
        {
            this->Play(u"event:/char/madeline/duck", nullptr, 0.f);
        }
        else if (this->onGround)
        {
            this->Play(u"event:/char/madeline/stand", nullptr, 0.f);
        }
    }
    if (this->Speed.X != 0.f && ((this->StateMachine->get_State() == 3 && !this->SwimUnderwaterCheck()) || (this->StateMachine->get_State() == 0 && Monocle::Entity::CollideCheck<System::SharedPtr<Water> >(this->Position))))
    {
        if (!this->swimSurfaceLoopSfx->get_Playing())
        {
            this->swimSurfaceLoopSfx->Play(u"event:/char/madeline/water_move_shallow", nullptr, 0.f);
        }
    }
    else
    {
        this->swimSurfaceLoopSfx->Stop(true);
    }
    this->wasOnGround = this->onGround;
    this->windMovedUp = false;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void Player::CreateTrail()
{
    Microsoft::Xna::Framework::Vector2 scale(System::Math::Abs(this->Sprite->Scale.X) * (float)this->Facing, this->Sprite->Scale.Y);
    if (this->Sprite->get_Mode() == Celeste::PlayerSpriteMode::MadelineAsBadeline)
    {
        TrailManager::Add(System::MakeSharedPtr(this), scale, this->wasDashB ? Player::NormalBadelineHairColor : Player::UsedBadelineHairColor, 1.f);
        return;
    }
    TrailManager::Add(System::MakeSharedPtr(this), scale, this->wasDashB ? Player::NormalHairColor : Player::UsedHairColor, 1.f);
}

void Player::CleanUpTriggers()
{
    if (this->triggersInside->get_Count() > 0)
    {
        
        {
            auto trigger_enumerator = (this->triggersInside)->GetEnumerator();
            while (trigger_enumerator->MoveNext())
            {
                auto&& trigger = trigger_enumerator->get_Current();
                
                trigger->OnLeave(System::MakeSharedPtr(this));
                trigger->Triggered = false;
            }
        }
        this->triggersInside->Clear();
    }
}

void Player::UpdateChaserStates()
{
    while (this->ChaserStates->get_Count() > 0 && Celeste::Actor::get_Scene()->TimeActive - this->ChaserStates->idx_get(0).TimeStamp > 4.f)
    {
        this->ChaserStates->RemoveAt(0);
    }
    this->ChaserStates->Add(Player::ChaserState(System::MakeSharedPtr(this)));
    this->activeSounds->Clear();
}

void Player::StartHair()
{
    if (this->startHairCalled)
    {
        return;
    }
    this->startHairCalled = true;
    this->Hair->Facing = this->Facing;
    this->Hair->Start();
    this->UpdateHair(true);
}

void Player::UpdateHair(bool applyGravity)
{
    if (this->StateMachine->get_State() == 19)
    {
        this->Hair->Color = this->Sprite->Color;
        applyGravity = false;
    }
    else if (this->Dashes == 0 && this->Dashes < this->get_MaxDashes())
    {
        if (this->Sprite->get_Mode() == Celeste::PlayerSpriteMode::MadelineAsBadeline)
        {
            this->Hair->Color = Microsoft::Xna::Framework::Color::Lerp(this->Hair->Color, Player::UsedBadelineHairColor, 6.f * Engine::get_DeltaTime());
        }
        else
        {
            this->Hair->Color = Microsoft::Xna::Framework::Color::Lerp(this->Hair->Color, Player::UsedHairColor, 6.f * Engine::get_DeltaTime());
        }
    }
    else
    {
        Microsoft::Xna::Framework::Color color;
        if (this->lastDashes != this->Dashes)
        {
            color = Player::FlashHairColor;
            this->hairFlashTimer = 0.12f;
        }
        else if (this->hairFlashTimer > 0.f)
        {
            color = Player::FlashHairColor;
            this->hairFlashTimer -= Engine::get_DeltaTime();
        }
        else if (this->Sprite->get_Mode() == Celeste::PlayerSpriteMode::MadelineAsBadeline)
        {
            if (this->Dashes == 2)
            {
                color = Player::TwoDashesBadelineHairColor;
            }
            else
            {
                color = Player::NormalBadelineHairColor;
            }
        }
        else if (this->Dashes == 2)
        {
            color = Player::TwoDashesHairColor;
        }
        else
        {
            color = Player::NormalHairColor;
        }
        this->Hair->Color = color;
    }
    if (this->OverrideHairColor != nullptr)
    {
        this->Hair->Color = this->OverrideHairColor.get_Value();
    }
    this->Hair->Facing = this->Facing;
    this->Hair->SimulateMotion = applyGravity;
    this->lastDashes = this->Dashes;
}

void Player::UpdateSprite()
{
    this->Sprite->Scale.X = Calc::Approach(this->Sprite->Scale.X, 1.f, 1.75f * Engine::get_DeltaTime());
    this->Sprite->Scale.Y = Calc::Approach(this->Sprite->Scale.Y, 1.f, 1.75f * Engine::get_DeltaTime());
    if (this->get_InControl() && this->Sprite->get_CurrentAnimationID() != u"throw" && this->StateMachine->get_State() != 20 && this->StateMachine->get_State() != 18 && this->StateMachine->get_State() != 19 && this->StateMachine->get_State() != 21)
    {
        if (this->StateMachine->get_State() == 22)
        {
            this->Sprite->Play(u"fallFast", false, false);
        }
        else if (this->StateMachine->get_State() == 10)
        {
            this->Sprite->Play(u"launch", false, false);
        }
        else if (this->StateMachine->get_State() == 8)
        {
            this->Sprite->Play(u"pickup", false, false);
        }
        else if (this->StateMachine->get_State() == 3)
        {
            if (Input::MoveY->Value > 0)
            {
                this->Sprite->Play(u"swimDown", false, false);
            }
            else if (Input::MoveY->Value < 0)
            {
                this->Sprite->Play(u"swimUp", false, false);
            }
            else
            {
                this->Sprite->Play(u"swimIdle", false, false);
            }
        }
        else if (this->StateMachine->get_State() == 9)
        {
            if (this->Sprite->get_CurrentAnimationID() != u"dreamDashIn" && this->Sprite->get_CurrentAnimationID() != u"dreamDashLoop")
            {
                this->Sprite->Play(u"dreamDashIn", false, false);
            }
        }
        else if (this->Sprite->get_DreamDashing() && this->Sprite->get_LastAnimationID() != u"dreamDashOut")
        {
            this->Sprite->Play(u"dreamDashOut", false, false);
        }
        else if (this->Sprite->get_CurrentAnimationID() != u"dreamDashOut")
        {
            if (this->get_DashAttacking())
            {
                if (this->onGround && this->DashDir.Y == 0.f && !this->get_Ducking() && this->Speed.X != 0.f && this->moveX == -System::Math::Sign(this->Speed.X))
                {
                    if (Celeste::Actor::get_Scene()->OnInterval(0.02f))
                    {
                        Dust::Burst(this->Position, -1.5707964f, 1, nullptr);
                    }
                    this->Sprite->Play(u"skid", false, false);
                }
                else if (this->get_Ducking())
                {
                    this->Sprite->Play(u"duck", false, false);
                }
                else
                {
                    this->Sprite->Play(u"dash", false, false);
                }
            }
            else if (this->StateMachine->get_State() == 1)
            {
                if (this->lastClimbMove < 0)
                {
                    this->Sprite->Play(u"climbUp", false, false);
                }
                else if (this->lastClimbMove > 0)
                {
                    this->Sprite->Play(u"wallslide", false, false);
                }
                else if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2((float)this->Facing, 6.f)))
                {
                    this->Sprite->Play(u"dangling", false, false);
                }
                else if (Input::MoveX == (float)(-(float)this->Facing))
                {
                    if (this->Sprite->get_CurrentAnimationID() != u"climbLookBack")
                    {
                        this->Sprite->Play(u"climbLookBackStart", false, false);
                    }
                }
                else
                {
                    this->Sprite->Play(u"wallslide", false, false);
                }
            }
            else if (this->get_Ducking() && this->StateMachine->get_State() == 0)
            {
                this->Sprite->Play(u"duck", false, false);
            }
            else if (this->onGround)
            {
                this->fastJump = false;
                if (this->get_Holding() == nullptr && this->moveX != 0 && Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->moveX) && !ClimbBlocker::EdgeCheck(this->level, System::MakeSharedPtr(this), this->moveX))
                {
                    this->Sprite->Play(u"push", false, false);
                }
                else if (System::Math::Abs(this->Speed.X) <= 25.f && this->moveX == 0)
                {
                    if (this->get_Holding() != nullptr)
                    {
                        this->Sprite->Play(u"idle_carry", false, false);
                    }
                    else if (!Celeste::Actor::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2((float)this->Facing, 2.f)) && !Celeste::Actor::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2((float)(this->Facing * (Facings)4), 2.f)) && !Monocle::Entity::CollideCheck<System::SharedPtr<JumpThru> >(this->Position + Microsoft::Xna::Framework::Vector2((float)(this->Facing * (Facings)4), 2.f)))
                    {
                        this->Sprite->Play(u"edge", false, false);
                    }
                    else if (!Celeste::Actor::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2((float)(-(float)this->Facing), 2.f)) && !Celeste::Actor::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2((float)(-this->Facing * (Facings)4), 2.f)) && !Monocle::Entity::CollideCheck<System::SharedPtr<JumpThru> >(this->Position + Microsoft::Xna::Framework::Vector2((float)(-this->Facing * (Facings)4), 2.f)))
                    {
                        this->Sprite->Play(u"edgeBack", false, false);
                    }
                    else if (Input::MoveY->Value == -1)
                    {
                        if (this->Sprite->get_LastAnimationID() != u"lookUp")
                        {
                            this->Sprite->Play(u"lookUp", false, false);
                        }
                    }
                    else if (this->Sprite->get_CurrentAnimationID() != nullptr && (!this->Sprite->get_CurrentAnimationID().Contains(u"idle") || (this->Sprite->get_CurrentAnimationID() == u"idle_carry" && this->get_Holding() == nullptr)))
                    {
                        this->Sprite->Play(u"idle", false, false);
                    }
                }
                else if (this->get_Holding() != nullptr)
                {
                    this->Sprite->Play(u"runSlow_carry", false, false);
                }
                else if (System::Math::Sign(this->Speed.X) == -this->moveX && this->moveX != 0)
                {
                    if (System::Math::Abs(this->Speed.X) > 90.f)
                    {
                        this->Sprite->Play(u"skid", false, false);
                    }
                    else if (this->Sprite->get_CurrentAnimationID() != u"skid")
                    {
                        this->Sprite->Play(u"flip", false, false);
                    }
                }
                else if (this->windDirection.X != 0.f && this->windTimeout > 0.f && this->Facing == (Facings)(-(Facings)System::Math::Sign(this->windDirection.X)))
                {
                    this->Sprite->Play(u"runWind", false, false);
                }
                else if (!this->Sprite->get_Running() || this->Sprite->get_CurrentAnimationID() == u"runWind" || (this->Sprite->get_CurrentAnimationID() == u"runSlow_carry" && this->get_Holding() == nullptr))
                {
                    if (System::Math::Abs(this->Speed.X) < 45.f)
                    {
                        this->Sprite->Play(u"runSlow", false, false);
                    }
                    else
                    {
                        this->Sprite->Play(u"runFast", false, false);
                    }
                }
            }
            else if (this->wallSlideDir != 0 && this->get_Holding() == nullptr)
            {
                this->Sprite->Play(u"wallslide", false, false);
            }
            else if (this->Speed.Y < 0.f)
            {
                if (this->get_Holding() != nullptr)
                {
                    this->Sprite->Play(u"jumpSlow_carry", false, false);
                }
                else if (this->fastJump || System::Math::Abs(this->Speed.X) > 90.f)
                {
                    this->fastJump = true;
                    this->Sprite->Play(u"jumpFast", false, false);
                }
                else
                {
                    this->Sprite->Play(u"jumpSlow", false, false);
                }
            }
            else if (this->get_Holding() != nullptr)
            {
                this->Sprite->Play(u"fallSlow_carry", false, false);
            }
            else if (this->fastJump || this->Speed.Y >= 160.f || this->level->InSpace)
            {
                this->fastJump = true;
                if (this->Sprite->get_LastAnimationID() != u"fallFast")
                {
                    this->Sprite->Play(u"fallFast", false, false);
                }
            }
            else
            {
                this->Sprite->Play(u"fallSlow", false, false);
            }
        }
    }
    if (this->StateMachine->get_State() != 11)
    {
        if (this->level->InSpace)
        {
            this->Sprite->Rate = 0.5f;
            return;
        }
        this->Sprite->Rate = 1.f;
    }
}

void Player::CreateSplitParticles()
{
    this->level->Particles->Emit(Player::P_Split, 16, Celeste::Actor::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 6.f);
}

bool Player::GetChasePosition(float sceneTime, float timeAgo, Player::ChaserState& chaseState)
{
    if (!this->get_Dead())
    {
        bool flag = false;
        
        {
            auto chaserState_enumerator = (this->ChaserStates)->GetEnumerator();
            while (chaserState_enumerator->MoveNext())
            {
                auto&& chaserState = chaserState_enumerator->get_Current();
                
                float num = sceneTime - chaserState.TimeStamp;
                if (num <= timeAgo)
                {
                    if (flag || timeAgo - num < 0.02f)
                    {
                        chaseState = chaserState;
                        return true;
                    }
                    chaseState = System::Default<Player::ChaserState>();
                    return false;
                }
                else
                {
                    flag = true;
                }
            }
        }
    }
    chaseState = System::Default<Player::ChaserState>();
    return false;
}

void Player::OnTransition()
{
    this->wallSlideTimer = 1.2f;
    this->jumpGraceTimer = 0.f;
    this->forceMoveXTimer = 0.f;
    this->ChaserStates->Clear();
    this->RefillDash();
    this->RefillStamina();
    this->Leader->TransferFollowers();
}

bool Player::TransitionTo(Microsoft::Xna::Framework::Vector2 target, Microsoft::Xna::Framework::Vector2 direction)
{
    Celeste::Actor::MoveTowardsX(target.X, 60.f * Engine::get_DeltaTime(), static_cast<Collision>(nullptr));
    Celeste::Actor::MoveTowardsY(target.Y, 60.f * Engine::get_DeltaTime(), static_cast<Collision>(nullptr));
    this->UpdateHair(false);
    this->UpdateCarry();
    if (this->Position == target)
    {
        Celeste::Actor::ZeroRemainderX();
        Celeste::Actor::ZeroRemainderY();
        this->Speed.X = (float)((int32_t)System::Math::Round((double)this->Speed.X));
        this->Speed.Y = (float)((int32_t)System::Math::Round((double)this->Speed.Y));
        return true;
    }
    return false;
}

void Player::BeforeSideTransition()
{
}

void Player::BeforeDownTransition()
{
    if (this->StateMachine->get_State() != 5 && this->StateMachine->get_State() != 18 && this->StateMachine->get_State() != 19)
    {
        this->StateMachine->set_State(0);
        this->Speed.Y = System::Math::Max(0.f, this->Speed.Y);
        this->AutoJump = false;
        this->varJumpTimer = 0.f;
    }
    
    {
        auto entity_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<Platform> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            if (!(System::ObjectExt::Is<SolidTiles>(entity)) && Monocle::Entity::CollideCheckOutside(entity, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * Celeste::Actor::get_Height()))
            {
                entity->Collidable = false;
            }
        }
    }
}

void Player::BeforeUpTransition()
{
    this->Speed.X = 0.f;
    if (this->StateMachine->get_State() != 5 && this->StateMachine->get_State() != 18 && this->StateMachine->get_State() != 19)
    {
        this->varJumpSpeed = (this->Speed.Y = -105.f);
        if (this->StateMachine->get_State() == 10)
        {
            this->StateMachine->set_State(13);
        }
        else
        {
            this->StateMachine->set_State(0);
        }
        this->AutoJump = true;
        this->AutoJumpTimer = 0.f;
        this->varJumpTimer = 0.2f;
    }
    this->dashCooldownTimer = 0.2f;
}

bool Player::LaunchedBoostCheck()
{
    if (this->get_LiftBoost().LengthSquared() >= 10000.f && this->Speed.LengthSquared() >= 48400.f)
    {
        this->launched = true;
        return true;
    }
    this->launched = false;
    return false;
}

void Player::HiccupJump()
{
    switch (this->StateMachine->get_State())
    {
        default: 
            this->StateMachine->set_State(0);
            this->Speed.X = Calc::Approach(this->Speed.X, 0.f, 40.f);
            if (this->Speed.Y > -60.f)
            {
                this->varJumpSpeed = (this->Speed.Y = -60.f);
                this->varJumpTimer = 0.15f;
                this->AutoJump = true;
                this->AutoJumpTimer = 0.f;
                if (this->jumpGraceTimer > 0.f)
                {
                    this->jumpGraceTimer = 0.6f;
                }
            }
            this->sweatSprite->Play(u"jump", true, false);
            break;
        
        case 1:
            this->StateMachine->set_State(0);
            this->varJumpSpeed = (this->Speed.Y = -60.f);
            this->varJumpTimer = 0.15f;
            this->Speed.X = 130.f * (float)(-(float)this->Facing);
            this->AutoJump = true;
            this->AutoJumpTimer = 0.f;
            this->sweatSprite->Play(u"jump", true, false);
            break;
        
        case 4:
        case 7:
        case 22:
            this->sweatSprite->Play(u"jump", true, false);
            break;
        
        case 5:
        case 9:
            if (this->Speed.X < 0.f || (this->Speed.X == 0.f && this->Speed.Y < 0.f))
            {
                this->Speed = Calc::Rotate(this->Speed, 0.17453292f);
            }
            else
            {
                this->Speed = Calc::Rotate(this->Speed, -0.17453292f);
            }
            break;
        
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 21:
        case 24:
            return;
        
        case 19:
            if (this->Speed.X > 0.f)
            {
                this->Speed = Calc::Rotate(this->Speed, 0.6981317f);
            }
            else
            {
                this->Speed = Calc::Rotate(this->Speed, -0.6981317f);
            }
            break;
        
    }
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Short);
    this->Play(this->get_Ducking() ? System::String(u"event:/new_content/char/madeline/hiccup_ducking") : System::String(u"event:/new_content/char/madeline/hiccup_standing"), nullptr, 0.f);
}

void Player::Jump(bool particles /* = true*/, bool playSfx /* = true*/)
{
    Input::Jump->ConsumeBuffer();
    this->jumpGraceTimer = 0.f;
    this->varJumpTimer = 0.2f;
    this->AutoJump = false;
    this->dashAttackTimer = 0.f;
    this->gliderBoostTimer = 0.f;
    this->wallSlideTimer = 1.2f;
    this->wallBoostTimer = 0.f;
    this->Speed.X = this->Speed.X + 40.f * (float)this->moveX;
    this->Speed.Y = -105.f;
    this->Speed += this->get_LiftBoost();
    this->varJumpSpeed = this->Speed.Y;
    this->LaunchedBoostCheck();
    if (playSfx)
    {
        if (this->launched)
        {
            this->Play(u"event:/char/madeline/jump_assisted", nullptr, 0.f);
        }
        if (this->dreamJump)
        {
            this->Play(u"event:/char/madeline/jump_dreamblock", nullptr, 0.f);
        }
        else
        {
            this->Play(u"event:/char/madeline/jump", nullptr, 0.f);
        }
    }
    this->Sprite->Scale = Microsoft::Xna::Framework::Vector2(0.6f, 1.4f);
    if (particles)
    {
        int32_t index = -1;
        System::SharedPtr<Platform> platformByPriority = SurfaceIndex::GetPlatformByPriority(Monocle::Entity::CollideAll<System::SharedPtr<Platform> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY(), this->temp));
        if (platformByPriority != nullptr)
        {
            index = platformByPriority->GetLandSoundIndex(System::MakeSharedPtr(this));
        }
        Dust::Burst(Celeste::Actor::get_BottomCenter(), -1.5707964f, 4, this->DustParticleFromSurfaceIndex(index));
    }
    SaveData::Instance->TotalJumps++;
}

void Player::SuperJump()
{
    Input::Jump->ConsumeBuffer();
    this->jumpGraceTimer = 0.f;
    this->varJumpTimer = 0.2f;
    this->AutoJump = false;
    this->dashAttackTimer = 0.f;
    this->gliderBoostTimer = 0.f;
    this->wallSlideTimer = 1.2f;
    this->wallBoostTimer = 0.f;
    this->Speed.X = 260.f * (float)this->Facing;
    this->Speed.Y = -105.f;
    this->Speed += this->get_LiftBoost();
    this->gliderBoostTimer = 0.55f;
    this->Play(u"event:/char/madeline/jump", nullptr, 0.f);
    if (this->get_Ducking())
    {
        this->set_Ducking(false);
        this->Speed.X = this->Speed.X * 1.25f;
        this->Speed.Y = this->Speed.Y * 0.5f;
        this->Play(u"event:/char/madeline/jump_superslide", nullptr, 0.f);
        this->gliderBoostDir = Calc::AngleToVector(-0.5890486f, 1.f);
    }
    else
    {
        this->gliderBoostDir = Calc::AngleToVector(-0.7853982f, 1.f);
        this->Play(u"event:/char/madeline/jump_super", nullptr, 0.f);
    }
    this->varJumpSpeed = this->Speed.Y;
    this->launched = true;
    this->Sprite->Scale = Microsoft::Xna::Framework::Vector2(0.6f, 1.4f);
    int32_t index = -1;
    System::SharedPtr<Platform> platformByPriority = SurfaceIndex::GetPlatformByPriority(Monocle::Entity::CollideAll<System::SharedPtr<Platform> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY(), this->temp));
    if (platformByPriority != nullptr)
    {
        index = platformByPriority->GetLandSoundIndex(System::MakeSharedPtr(this));
    }
    Dust::Burst(Celeste::Actor::get_BottomCenter(), -1.5707964f, 4, this->DustParticleFromSurfaceIndex(index));
    SaveData::Instance->TotalJumps++;
}

bool Player::WallJumpCheck(int32_t dir)
{
    int32_t num = 3;
    bool flag = this->get_DashAttacking() && this->DashDir.X == 0.f && this->DashDir.Y == -1.f;
    if (flag)
    {
        Spikes::Directions directions;
        if (dir > 0)
        {
            directions = Celeste::Spikes::Directions::Left;
        }
        else
        {
            directions = Celeste::Spikes::Directions::Right;
        }
        
        {
            auto entity_enumerator = (this->level->get_Tracker()->GetEntities<System::SharedPtr<Spikes> >())->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                System::SharedPtr<Spikes> spikes = System::ExplicitCast<Celeste::Spikes>(entity);
                if (spikes->Direction == directions && Monocle::Entity::CollideCheck(spikes, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)dir * 5.f))
                {
                    flag = false;
                    break;
                }
            }
        }
    }
    if (flag)
    {
        num = 5;
    }
    return this->ClimbBoundsCheck(dir) && !ClimbBlocker::EdgeCheck(this->level, System::MakeSharedPtr(this), dir * num) && Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)dir * (float)num);
}

void Player::WallJump(int32_t dir)
{
    this->set_Ducking(false);
    Input::Jump->ConsumeBuffer();
    this->jumpGraceTimer = 0.f;
    this->varJumpTimer = 0.2f;
    this->AutoJump = false;
    this->dashAttackTimer = 0.f;
    this->gliderBoostTimer = 0.f;
    this->wallSlideTimer = 1.2f;
    this->wallBoostTimer = 0.f;
    this->lowFrictionStopTimer = 0.15f;
    if (this->get_Holding() != nullptr && this->get_Holding()->SlowFall)
    {
        this->forceMoveX = dir;
        this->forceMoveXTimer = 0.26f;
    }
    else if (this->moveX != 0)
    {
        this->forceMoveX = dir;
        this->forceMoveXTimer = 0.16f;
    }
    if (Celeste::Actor::get_LiftSpeed() == Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        System::SharedPtr<Solid> solid = Monocle::Entity::CollideFirst<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * 3.f * (float)(-(float)dir));
        if (solid != nullptr)
        {
            Celeste::Actor::set_LiftSpeed(solid->LiftSpeed);
        }
    }
    this->Speed.X = 130.f * (float)dir;
    this->Speed.Y = -105.f;
    this->Speed += this->get_LiftBoost();
    this->varJumpSpeed = this->Speed.Y;
    this->LaunchedBoostCheck();
    int32_t num = -1;
    System::SharedPtr<Platform> platformByPriority = SurfaceIndex::GetPlatformByPriority(Monocle::Entity::CollideAll<System::SharedPtr<Platform> >(this->Position - Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)dir * 4.f, this->temp));
    if (platformByPriority != nullptr)
    {
        num = platformByPriority->GetWallSoundIndex(System::MakeSharedPtr(this), -dir);
        this->Play(u"event:/char/madeline/landing", u"surface_index", (float)num);
        if (System::ObjectExt::Is<DreamBlock>(platformByPriority))
        {
            (System::AsCast<Celeste::DreamBlock>(platformByPriority))->FootstepRipple(this->Position + Microsoft::Xna::Framework::Vector2((float)(dir * 3), -4.f));
        }
    }
    this->Play((dir < 0) ? System::String(u"event:/char/madeline/jump_wall_right") : System::String(u"event:/char/madeline/jump_wall_left"), nullptr, 0.f);
    this->Sprite->Scale = Microsoft::Xna::Framework::Vector2(0.6f, 1.4f);
    if (dir == -1)
    {
        Dust::Burst(Celeste::Actor::get_Center() + Microsoft::Xna::Framework::Vector2::get_UnitX() * 2.f, -2.3561945f, 4, this->DustParticleFromSurfaceIndex(num));
    }
    else
    {
        Dust::Burst(Celeste::Actor::get_Center() + Microsoft::Xna::Framework::Vector2::get_UnitX() * -2.f, -0.7853982f, 4, this->DustParticleFromSurfaceIndex(num));
    }
    SaveData::Instance->TotalWallJumps++;
}

void Player::SuperWallJump(int32_t dir)
{
    this->set_Ducking(false);
    Input::Jump->ConsumeBuffer();
    this->jumpGraceTimer = 0.f;
    this->varJumpTimer = 0.25f;
    this->AutoJump = false;
    this->dashAttackTimer = 0.f;
    this->gliderBoostTimer = 0.55f;
    this->gliderBoostDir = -Microsoft::Xna::Framework::Vector2::get_UnitY();
    this->wallSlideTimer = 1.2f;
    this->wallBoostTimer = 0.f;
    this->Speed.X = 170.f * (float)dir;
    this->Speed.Y = -160.f;
    this->Speed += this->get_LiftBoost();
    this->varJumpSpeed = this->Speed.Y;
    this->launched = true;
    this->Play((dir < 0) ? System::String(u"event:/char/madeline/jump_wall_right") : System::String(u"event:/char/madeline/jump_wall_left"), nullptr, 0.f);
    this->Play(u"event:/char/madeline/jump_superwall", nullptr, 0.f);
    this->Sprite->Scale = Microsoft::Xna::Framework::Vector2(0.6f, 1.4f);
    int32_t index = -1;
    System::SharedPtr<Platform> platformByPriority = SurfaceIndex::GetPlatformByPriority(Monocle::Entity::CollideAll<System::SharedPtr<Platform> >(this->Position - Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)dir * 4.f, this->temp));
    if (platformByPriority != nullptr)
    {
        index = platformByPriority->GetWallSoundIndex(System::MakeSharedPtr(this), dir);
    }
    if (dir == -1)
    {
        Dust::Burst(Celeste::Actor::get_Center() + Microsoft::Xna::Framework::Vector2::get_UnitX() * 2.f, -2.3561945f, 4, this->DustParticleFromSurfaceIndex(index));
    }
    else
    {
        Dust::Burst(Celeste::Actor::get_Center() + Microsoft::Xna::Framework::Vector2::get_UnitX() * -2.f, -0.7853982f, 4, this->DustParticleFromSurfaceIndex(index));
    }
    SaveData::Instance->TotalWallJumps++;
}

void Player::ClimbJump()
{
    if (!this->onGround)
    {
        this->Stamina -= 27.5f;
        this->sweatSprite->Play(u"jump", true, false);
        Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
    }
    this->dreamJump = false;
    this->Jump(false, false);
    if (this->moveX == 0)
    {
        this->wallBoostDir = (int32_t)(-(int32_t)this->Facing);
        this->wallBoostTimer = 0.2f;
    }
    int32_t index = -1;
    System::SharedPtr<Platform> platformByPriority = SurfaceIndex::GetPlatformByPriority(Monocle::Entity::CollideAll<System::SharedPtr<Platform> >(this->Position - Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->Facing * 4.f, this->temp));
    if (platformByPriority != nullptr)
    {
        index = platformByPriority->GetWallSoundIndex(System::MakeSharedPtr(this), (int32_t)this->Facing);
    }
    if (this->Facing == Celeste::Facings::Right)
    {
        this->Play(u"event:/char/madeline/jump_climb_right", nullptr, 0.f);
        Dust::Burst(Celeste::Actor::get_Center() + Microsoft::Xna::Framework::Vector2::get_UnitX() * 2.f, -2.3561945f, 4, this->DustParticleFromSurfaceIndex(index));
        return;
    }
    this->Play(u"event:/char/madeline/jump_climb_left", nullptr, 0.f);
    Dust::Burst(Celeste::Actor::get_Center() + Microsoft::Xna::Framework::Vector2::get_UnitX() * -2.f, -0.7853982f, 4, this->DustParticleFromSurfaceIndex(index));
}

void Player::Bounce(float fromY)
{
    if (this->StateMachine->get_State() == 4 && this->CurrentBooster != nullptr)
    {
        this->CurrentBooster->PlayerReleased();
        this->CurrentBooster.reset();
    }
    System::SharedPtr<Monocle::Collider> collider = Celeste::Actor::get_Collider();
    Celeste::Actor::set_Collider(this->normalHitbox);
    Celeste::Actor::MoveVExact((int32_t)(fromY - Celeste::Actor::get_Bottom()), static_cast<Collision>(nullptr), nullptr);
    if (!this->get_Inventory().NoRefills)
    {
        this->RefillDash();
    }
    this->RefillStamina();
    this->StateMachine->set_State(0);
    this->jumpGraceTimer = 0.f;
    this->varJumpTimer = 0.2f;
    this->AutoJump = true;
    this->AutoJumpTimer = 0.1f;
    this->dashAttackTimer = 0.f;
    this->gliderBoostTimer = 0.f;
    this->wallSlideTimer = 1.2f;
    this->wallBoostTimer = 0.f;
    this->varJumpSpeed = (this->Speed.Y = -140.f);
    this->launched = false;
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
    this->Sprite->Scale = Microsoft::Xna::Framework::Vector2(0.6f, 1.4f);
    Celeste::Actor::set_Collider(collider);
}

void Player::SuperBounce(float fromY)
{
    if (this->StateMachine->get_State() == 4 && this->CurrentBooster != nullptr)
    {
        this->CurrentBooster->PlayerReleased();
        this->CurrentBooster.reset();
    }
    System::SharedPtr<Monocle::Collider> collider = Celeste::Actor::get_Collider();
    Celeste::Actor::set_Collider(this->normalHitbox);
    Celeste::Actor::MoveV(fromY - Celeste::Actor::get_Bottom(), static_cast<Collision>(nullptr), nullptr);
    if (!this->get_Inventory().NoRefills)
    {
        this->RefillDash();
    }
    this->RefillStamina();
    this->StateMachine->set_State(0);
    this->jumpGraceTimer = 0.f;
    this->varJumpTimer = 0.2f;
    this->AutoJump = true;
    this->AutoJumpTimer = 0.f;
    this->dashAttackTimer = 0.f;
    this->gliderBoostTimer = 0.f;
    this->wallSlideTimer = 1.2f;
    this->wallBoostTimer = 0.f;
    this->Speed.X = 0.f;
    this->varJumpSpeed = (this->Speed.Y = -185.f);
    this->launched = false;
    this->level->DirectionalShake(-Microsoft::Xna::Framework::Vector2::get_UnitY(), 0.1f);
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    this->Sprite->Scale = Microsoft::Xna::Framework::Vector2(0.5f, 1.5f);
    Celeste::Actor::set_Collider(collider);
}

bool Player::SideBounce(int32_t dir, float fromX, float fromY)
{
    if (System::Math::Abs(this->Speed.X) > 240.f && System::Math::Sign(this->Speed.X) == dir)
    {
        return false;
    }
    System::SharedPtr<Monocle::Collider> collider = Celeste::Actor::get_Collider();
    Celeste::Actor::set_Collider(this->normalHitbox);
    Celeste::Actor::MoveV(Calc::Clamp(fromY - Celeste::Actor::get_Bottom(), -4.f, 4.f), static_cast<Collision>(nullptr), nullptr);
    if (dir > 0)
    {
        Celeste::Actor::MoveH(fromX - Celeste::Actor::get_Left(), static_cast<Collision>(nullptr), nullptr);
    }
    else if (dir < 0)
    {
        Celeste::Actor::MoveH(fromX - Celeste::Actor::get_Right(), static_cast<Collision>(nullptr), nullptr);
    }
    if (!this->get_Inventory().NoRefills)
    {
        this->RefillDash();
    }
    this->RefillStamina();
    this->StateMachine->set_State(0);
    this->jumpGraceTimer = 0.f;
    this->varJumpTimer = 0.2f;
    this->AutoJump = true;
    this->AutoJumpTimer = 0.f;
    this->dashAttackTimer = 0.f;
    this->gliderBoostTimer = 0.f;
    this->wallSlideTimer = 1.2f;
    this->forceMoveX = dir;
    this->forceMoveXTimer = 0.3f;
    this->wallBoostTimer = 0.f;
    this->launched = false;
    this->Speed.X = 240.f * (float)dir;
    this->varJumpSpeed = (this->Speed.Y = -140.f);
    this->level->DirectionalShake(Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)dir, 0.1f);
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    this->Sprite->Scale = Microsoft::Xna::Framework::Vector2(1.5f, 0.5f);
    Celeste::Actor::set_Collider(collider);
    return true;
}

void Player::Rebound(int32_t direction /* = 0*/)
{
    this->Speed.X = (float)direction * 120.f;
    this->Speed.Y = -120.f;
    this->varJumpSpeed = this->Speed.Y;
    this->varJumpTimer = 0.15f;
    this->AutoJump = true;
    this->AutoJumpTimer = 0.f;
    this->dashAttackTimer = 0.f;
    this->gliderBoostTimer = 0.f;
    this->wallSlideTimer = 1.2f;
    this->wallBoostTimer = 0.f;
    this->launched = false;
    this->lowFrictionStopTimer = 0.15f;
    this->forceMoveXTimer = 0.f;
    this->StateMachine->set_State(0);
}

void Player::ReflectBounce(Microsoft::Xna::Framework::Vector2 direction)
{
    if (direction.X != 0.f)
    {
        this->Speed.X = direction.X * 220.f;
    }
    if (direction.Y != 0.f)
    {
        this->Speed.Y = direction.Y * 220.f;
    }
    this->AutoJumpTimer = 0.f;
    this->dashAttackTimer = 0.f;
    this->gliderBoostTimer = 0.f;
    this->wallSlideTimer = 1.2f;
    this->wallBoostTimer = 0.f;
    this->launched = false;
    this->dashAttackTimer = 0.f;
    this->gliderBoostTimer = 0.f;
    this->forceMoveXTimer = 0.f;
    this->StateMachine->set_State(0);
}

bool Player::RefillDash()
{
    if (this->Dashes < this->get_MaxDashes())
    {
        this->Dashes = this->get_MaxDashes();
        return true;
    }
    return false;
}

bool Player::UseRefill(bool twoDashes)
{
    int32_t num = this->get_MaxDashes();
    if (twoDashes)
    {
        num = 2;
    }
    if (this->Dashes < num || this->Stamina < 20.f)
    {
        this->Dashes = num;
        this->RefillStamina();
        return true;
    }
    return false;
}

void Player::RefillStamina()
{
    this->Stamina = 110.f;
}

System::SharedPtr<PlayerDeadBody> Player::Die(Microsoft::Xna::Framework::Vector2 direction, bool evenIfInvincible /* = false*/, bool registerDeathInStats /* = true*/)
{
    System::Details::LambdaCaptureHolder<System::SharedPtr<Session>> _lch_session = this->level->Session;
    System::SharedPtr<Session> &session = _lch_session.GetCapture();
    bool flag = !evenIfInvincible && SaveData::Instance->Assists.Invincible;
    if (!this->get_Dead() && !flag && this->StateMachine->get_State() != 18)
    {
        this->Stop(this->wallSlideSfx);
        if (registerDeathInStats)
        {
            session->Deaths++;
            session->DeathsInCurrentLevel++;
            SaveData::Instance->AddDeath(session->Area);
        }
        System::Details::LambdaCaptureHolder<System::SharedPtr<Strawberry>> _lch_goldenStrawb;
        System::SharedPtr<Strawberry> &goldenStrawb = _lch_goldenStrawb.GetCapture();
        
        {
            auto follower_enumerator = (this->Leader->Followers)->GetEnumerator();
            while (follower_enumerator->MoveNext())
            {
                auto&& follower = follower_enumerator->get_Current();
                
                if (System::ObjectExt::Is<Strawberry>(follower->get_Entity()) && (System::AsCast<Celeste::Strawberry>(follower->get_Entity()))->get_Golden() && !(System::AsCast<Celeste::Strawberry>(follower->get_Entity()))->get_Winged())
                {
                    goldenStrawb = (System::AsCast<Celeste::Strawberry>(follower->get_Entity()));
                }
            }
        }
        this->set_Dead(true);
        this->Leader->LoseFollowers();
        Celeste::Actor::set_Depth(-1000000);
        this->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
        this->StateMachine->Locked = true;
        this->Collidable = false;
        this->Drop();
        if (this->LastBooster != nullptr)
        {
            this->LastBooster->PlayerDied();
        }
        this->level->InCutscene = false;
        this->level->Shake(0.3f);
        Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
        System::SharedPtr<PlayerDeadBody> playerDeadBody = System::MakeObject<PlayerDeadBody>(System::MakeSharedPtr(this), direction);
        if (goldenStrawb != nullptr)
        {
            playerDeadBody->HasGolden = true;
            playerDeadBody->DeathAction = static_cast<std::function<void()>>([_lch_session, &session, _lch_goldenStrawb, &goldenStrawb]() -> void
            {
                Engine::set_Scene([&]{ auto tmp_0 = System::MakeObject<LevelExit>(Celeste::LevelExit::Mode::GoldenBerryRestart, session, nullptr); tmp_0->GoldenStrawberryEntryLevel = goldenStrawb->ID.Level; return tmp_0; }());
            });
        }
        Celeste::Actor::get_Scene()->Add(playerDeadBody);
        Celeste::Actor::get_Scene()->Remove(System::MakeSharedPtr(this));
        System::SharedPtr<Lookout> entity = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Lookout> >();
        if (entity != nullptr)
        {
            entity->StopInteracting();
        }
        return playerDeadBody;
    }
    return nullptr;
}

bool Player::CanUnDuckAt(Microsoft::Xna::Framework::Vector2 at)
{
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    this->Position = at;
    bool canUnDuck = this->get_CanUnDuck();
    this->Position = position;
    return canUnDuck;
}

bool Player::DuckFreeAt(Microsoft::Xna::Framework::Vector2 at)
{
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    System::SharedPtr<Monocle::Collider> collider = Celeste::Actor::get_Collider();
    this->Position = at;
    Celeste::Actor::set_Collider(this->duckHitbox);
    bool result = !Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >();
    this->Position = position;
    Celeste::Actor::set_Collider(collider);
    return result;
}

void Player::Duck()
{
    Celeste::Actor::set_Collider(this->duckHitbox);
}

void Player::UnDuck()
{
    Celeste::Actor::set_Collider(this->normalHitbox);
}

void Player::UpdateCarry()
{
    if (this->get_Holding() != nullptr)
    {
        if (this->get_Holding()->get_Scene() == nullptr)
        {
            this->set_Holding(nullptr);
            return;
        }
        this->get_Holding()->Carry(this->Position + this->carryOffset + Microsoft::Xna::Framework::Vector2::get_UnitY() * this->Sprite->get_CarryYOffset());
    }
}

void Player::Swat(int32_t dir)
{
    if (this->get_Holding() != nullptr)
    {
        this->get_Holding()->Release(Microsoft::Xna::Framework::Vector2(0.8f * (float)dir, -0.25f));
        this->set_Holding(nullptr);
    }
}

bool Player::Pickup(System::SharedPtr<Holdable> pickup)
{
    if (pickup->Pickup(System::MakeSharedPtr(this)))
    {
        this->set_Ducking(false);
        this->set_Holding(pickup);
        this->minHoldTimer = 0.35f;
        return true;
    }
    return false;
}

void Player::Throw()
{
    if (this->get_Holding() != nullptr)
    {
        if (Input::MoveY->Value == 1)
        {
            this->Drop();
        }
        else
        {
            Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Short);
            this->get_Holding()->Release(Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->Facing);
            this->Speed.X = this->Speed.X + 80.f * (float)(-(float)this->Facing);
            this->Play(u"event:/char/madeline/crystaltheo_throw", nullptr, 0.f);
            this->Sprite->Play(u"throw", false, false);
        }
        this->set_Holding(nullptr);
    }
}

void Player::Drop()
{
    if (this->get_Holding() != nullptr)
    {
        Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Short);
        this->get_Holding()->Release(Microsoft::Xna::Framework::Vector2::get_Zero());
        this->set_Holding(nullptr);
    }
}

void Player::StartJumpGraceTime()
{
    this->jumpGraceTimer = 0.1f;
}

bool Player::IsRiding(System::SharedPtr<Solid> solid)
{
    if (this->StateMachine->get_State() == 23)
    {
        return false;
    }
    if (this->StateMachine->get_State() == 9)
    {
        return Monocle::Entity::CollideCheck(solid);
    }
    if (this->StateMachine->get_State() == 1 || this->StateMachine->get_State() == 6)
    {
        return Monocle::Entity::CollideCheck(solid, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->Facing);
    }
    if (this->climbTriggerDir != 0)
    {
        return Monocle::Entity::CollideCheck(solid, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->climbTriggerDir);
    }
    return Celeste::Actor::IsRiding(solid);
}

bool Player::IsRiding(System::SharedPtr<JumpThru> jumpThru)
{
    return this->StateMachine->get_State() != 9 && (this->StateMachine->get_State() != 1 && this->Speed.Y >= 0.f) && Celeste::Actor::IsRiding(jumpThru);
}

bool Player::BounceCheck(float y)
{
    return Celeste::Actor::get_Bottom() <= y + 3.f;
}

void Player::PointBounce(Microsoft::Xna::Framework::Vector2 from)
{
    if (this->StateMachine->get_State() == 2)
    {
        this->StateMachine->set_State(0);
    }
    if (this->StateMachine->get_State() == 4 && this->CurrentBooster != nullptr)
    {
        this->CurrentBooster->PlayerReleased();
    }
    this->RefillDash();
    this->RefillStamina();
    Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize((Celeste::Actor::get_Center() - from));
    if (vector.Y > -0.2f && vector.Y <= 0.4f)
    {
        vector.Y = -0.2f;
    }
    this->Speed = vector * 220.f;
    this->Speed.X = this->Speed.X * 1.5f;
    if (System::Math::Abs(this->Speed.X) < 100.f)
    {
        if (this->Speed.X == 0.f)
        {
            this->Speed.X = (float)(-(float)this->Facing) * 100.f;
            return;
        }
        this->Speed.X = (float)System::Math::Sign(this->Speed.X) * 100.f;
    }
}

void Player::WindMove(Microsoft::Xna::Framework::Vector2 move)
{
    if (!this->JustRespawned && this->noWindTimer <= 0.f && this->get_InControl() && this->StateMachine->get_State() != 4 && this->StateMachine->get_State() != 2 && this->StateMachine->get_State() != 10)
    {
        if (move.X != 0.f && this->StateMachine->get_State() != 1)
        {
            this->windTimeout = 0.2f;
            this->windDirection.X = (float)System::Math::Sign(move.X);
            if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)(-(float)System::Math::Sign(move.X)) * 3.f))
            {
                if (this->get_Ducking() && this->onGround)
                {
                    move.X *= 0.f;
                }
                if (move.X < 0.f)
                {
                    move.X = System::Math::Max(move.X, (float)this->level->get_Bounds().get_Left() - (Celeste::Actor::get_ExactPosition().X + Celeste::Actor::get_Collider()->get_Left()));
                }
                else
                {
                    move.X = System::Math::Min(move.X, (float)this->level->get_Bounds().get_Right() - (Celeste::Actor::get_ExactPosition().X + Celeste::Actor::get_Collider()->get_Right()));
                }
                Celeste::Actor::MoveH(move.X, static_cast<Collision>(nullptr), nullptr);
            }
        }
        if (move.Y != 0.f)
        {
            this->windTimeout = 0.2f;
            this->windDirection.Y = (float)System::Math::Sign(move.Y);
            if (Celeste::Actor::get_Bottom() > (float)this->level->get_Bounds().get_Top() && (this->Speed.Y < 0.f || !Celeste::Actor::OnGround(1)))
            {
                if (this->StateMachine->get_State() == 1)
                {
                    if (move.Y <= 0.f || this->climbNoMoveTimer > 0.f)
                    {
                        return;
                    }
                    move.Y *= 0.4f;
                }
                if (move.Y < 0.f)
                {
                    this->windMovedUp = true;
                }
                Celeste::Actor::MoveV(move.Y, static_cast<Collision>(nullptr), nullptr);
            }
        }
    }
}

void Player::OnCollideH(CollisionData data)
{
    this->canCurveDash = false;
    if (this->StateMachine->get_State() == 19)
    {
        if (this->starFlyTimer < 0.2f)
        {
            this->Speed.X = 0.f;
            return;
        }
        this->Play(u"event:/game/06_reflection/feather_state_bump", nullptr, 0.f);
        Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
        this->Speed.X = this->Speed.X * -0.5f;
        return;
    }
    else
    {
        if (this->StateMachine->get_State() == 9)
        {
            return;
        }
        if (this->get_DashAttacking() && data.Hit != nullptr && data.Hit->OnDashCollide != nullptr && data.Direction.X == (float)System::Math::Sign(this->DashDir.X))
        {
            DashCollisionResults dashCollisionResults = data.Hit->OnDashCollide(System::MakeSharedPtr(this), data.Direction);
            if (dashCollisionResults == Celeste::DashCollisionResults::NormalOverride)
            {
                dashCollisionResults = Celeste::DashCollisionResults::NormalCollision;
            }
            else if (this->StateMachine->get_State() == 5)
            {
                dashCollisionResults = Celeste::DashCollisionResults::Ignore;
            }
            if (dashCollisionResults == Celeste::DashCollisionResults::Rebound)
            {
                this->Rebound(-System::Math::Sign(this->Speed.X));
                return;
            }
            if (dashCollisionResults == Celeste::DashCollisionResults::Bounce)
            {
                this->ReflectBounce(Microsoft::Xna::Framework::Vector2((float)(-(float)System::Math::Sign(this->Speed.X)), 0.f));
                return;
            }
            if (dashCollisionResults == Celeste::DashCollisionResults::Ignore)
            {
                return;
            }
        }
        if (this->StateMachine->get_State() == 2 || this->StateMachine->get_State() == 5)
        {
            if (this->onGround && this->DuckFreeAt(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)System::Math::Sign(this->Speed.X)))
            {
                this->set_Ducking(true);
                return;
            }
            if (this->Speed.Y == 0.f && this->Speed.X != 0.f)
            {
                for (int32_t i = 1; i <= 4; i++)
                {
                    for (int32_t j = 1; j >= -1; j -= 2)
                    {
                        Microsoft::Xna::Framework::Vector2 vector((float)System::Math::Sign(this->Speed.X), (float)(i * j));
                        Microsoft::Xna::Framework::Vector2 vector2 = this->Position + vector;
                        if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(vector2) && Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(vector2 - Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)j) && !this->DashCorrectCheck(vector))
                        {
                            Celeste::Actor::MoveVExact(i * j, static_cast<Collision>(nullptr), nullptr);
                            Celeste::Actor::MoveHExact(System::Math::Sign(this->Speed.X), static_cast<Collision>(nullptr), nullptr);
                            return;
                        }
                    }
                }
            }
        }
        if (this->DreamDashCheck(Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)System::Math::Sign(this->Speed.X)))
        {
            this->StateMachine->set_State(9);
            this->dashAttackTimer = 0.f;
            this->gliderBoostTimer = 0.f;
            return;
        }
        if (this->wallSpeedRetentionTimer <= 0.f)
        {
            this->wallSpeedRetained = this->Speed.X;
            this->wallSpeedRetentionTimer = 0.06f;
        }
        if (data.Hit != nullptr && data.Hit->OnCollide != nullptr)
        {
            data.Hit->OnCollide(data.Direction);
        }
        this->Speed.X = 0.f;
        this->dashAttackTimer = 0.f;
        this->gliderBoostTimer = 0.f;
        if (this->StateMachine->get_State() == 5)
        {
            Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Short);
            this->level->Displacement->AddBurst(Celeste::Actor::get_Center(), 0.5f, 8.f, 48.f, 0.4f, Ease::QuadOut, Ease::QuadOut);
            this->StateMachine->set_State(6);
        }
        return;
    }
}

void Player::OnCollideV(CollisionData data)
{
    this->canCurveDash = false;
    if (this->StateMachine->get_State() == 19)
    {
        if (this->starFlyTimer < 0.2f)
        {
            this->Speed.Y = 0.f;
            return;
        }
        this->Play(u"event:/game/06_reflection/feather_state_bump", nullptr, 0.f);
        Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
        this->Speed.Y = this->Speed.Y * -0.5f;
        return;
    }
    else
    {
        if (this->StateMachine->get_State() == 3)
        {
            this->Speed.Y = 0.f;
            return;
        }
        if (this->StateMachine->get_State() == 9)
        {
            return;
        }
        if (data.Hit != nullptr && data.Hit->OnDashCollide != nullptr)
        {
            if (this->get_DashAttacking() && data.Direction.Y == (float)System::Math::Sign(this->DashDir.Y))
            {
                DashCollisionResults dashCollisionResults = data.Hit->OnDashCollide(System::MakeSharedPtr(this), data.Direction);
                if (this->StateMachine->get_State() == 5)
                {
                    dashCollisionResults = Celeste::DashCollisionResults::Ignore;
                }
                if (dashCollisionResults == Celeste::DashCollisionResults::Rebound)
                {
                    this->Rebound(0);
                    return;
                }
                if (dashCollisionResults == Celeste::DashCollisionResults::Bounce)
                {
                    this->ReflectBounce(Microsoft::Xna::Framework::Vector2(0.f, (float)(-(float)System::Math::Sign(this->Speed.Y))));
                    return;
                }
                if (dashCollisionResults == Celeste::DashCollisionResults::Ignore)
                {
                    return;
                }
            }
            else if (this->StateMachine->get_State() == 10)
            {
                data.Hit->OnDashCollide(System::MakeSharedPtr(this), data.Direction);
                return;
            }
        }
        if (this->Speed.Y > 0.f)
        {
            if ((this->StateMachine->get_State() == 2 || this->StateMachine->get_State() == 5) && !this->dashStartedOnGround)
            {
                if (this->Speed.X <= 0.01f)
                {
                    for (int32_t i = -1; i >= -4; i--)
                    {
                        if (!Celeste::Actor::OnGround(this->Position + Microsoft::Xna::Framework::Vector2((float)i, 0.f), 1))
                        {
                            Celeste::Actor::MoveHExact(i, static_cast<Collision>(nullptr), nullptr);
                            Celeste::Actor::MoveVExact(1, static_cast<Collision>(nullptr), nullptr);
                            return;
                        }
                    }
                }
                if (this->Speed.X >= -0.01f)
                {
                    for (int32_t j = 1; j <= 4; j++)
                    {
                        if (!Celeste::Actor::OnGround(this->Position + Microsoft::Xna::Framework::Vector2((float)j, 0.f), 1))
                        {
                            Celeste::Actor::MoveHExact(j, static_cast<Collision>(nullptr), nullptr);
                            Celeste::Actor::MoveVExact(1, static_cast<Collision>(nullptr), nullptr);
                            return;
                        }
                    }
                }
            }
            if (this->DreamDashCheck(Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)System::Math::Sign(this->Speed.Y)))
            {
                this->StateMachine->set_State(9);
                this->dashAttackTimer = 0.f;
                this->gliderBoostTimer = 0.f;
                return;
            }
            if (this->DashDir.X != 0.f && this->DashDir.Y > 0.f && this->Speed.Y > 0.f)
            {
                this->DashDir.X = (float)System::Math::Sign(this->DashDir.X);
                this->DashDir.Y = 0.f;
                this->Speed.Y = 0.f;
                this->Speed.X = this->Speed.X * 1.2f;
                this->set_Ducking(true);
            }
            if (this->StateMachine->get_State() != 1)
            {
                float amount = System::Math::Min(this->Speed.Y / 240.f, 1.f);
                this->Sprite->Scale.X = Microsoft::Xna::Framework::MathHelper::Lerp(1.f, 1.6f, amount);
                this->Sprite->Scale.Y = Microsoft::Xna::Framework::MathHelper::Lerp(1.f, 0.4f, amount);
                if (this->highestAirY < Celeste::Actor::get_Y() - 50.f && this->Speed.Y >= 160.f && System::Math::Abs(this->Speed.X) >= 90.f)
                {
                    this->Sprite->Play(u"runStumble", false, false);
                }
                Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Short);
                System::SharedPtr<Platform> platformByPriority = SurfaceIndex::GetPlatformByPriority(Monocle::Entity::CollideAll<System::SharedPtr<Platform> >(this->Position + Microsoft::Xna::Framework::Vector2(0.f, 1.f), this->temp));
                int32_t num = -1;
                if (platformByPriority != nullptr)
                {
                    num = platformByPriority->GetLandSoundIndex(System::MakeSharedPtr(this));
                    if (num >= 0 && !this->MuffleLanding)
                    {
                        this->Play((this->playFootstepOnLand > 0.f) ? System::String(u"event:/char/madeline/footstep") : System::String(u"event:/char/madeline/landing"), u"surface_index", (float)num);
                    }
                    if (System::ObjectExt::Is<DreamBlock>(platformByPriority))
                    {
                        (System::AsCast<Celeste::DreamBlock>(platformByPriority))->FootstepRipple(this->Position);
                    }
                    this->MuffleLanding = false;
                }
                if (this->Speed.Y >= 80.f)
                {
                    Dust::Burst(this->Position, Calc::Angle(Microsoft::Xna::Framework::Vector2(0.f, -1.f)), 8, this->DustParticleFromSurfaceIndex(num));
                }
                this->playFootstepOnLand = 0.f;
            }
        }
        else
        {
            if (this->Speed.Y < 0.f)
            {
                int32_t num2 = 4;
                if (this->get_DashAttacking() && System::Math::Abs(this->Speed.X) < 0.01f)
                {
                    num2 = 5;
                }
                if (this->Speed.X <= 0.01f)
                {
                    for (int32_t k = 1; k <= num2; k++)
                    {
                        if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2((float)(-(float)k), -1.f)))
                        {
                            this->Position += Microsoft::Xna::Framework::Vector2((float)(-(float)k), -1.f);
                            return;
                        }
                    }
                }
                if (this->Speed.X >= -0.01f)
                {
                    for (int32_t l = 1; l <= num2; l++)
                    {
                        if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2((float)l, -1.f)))
                        {
                            this->Position += Microsoft::Xna::Framework::Vector2((float)l, -1.f);
                            return;
                        }
                    }
                }
                if (this->varJumpTimer < 0.15f)
                {
                    this->varJumpTimer = 0.f;
                }
            }
            if (this->DreamDashCheck(Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)System::Math::Sign(this->Speed.Y)))
            {
                this->StateMachine->set_State(9);
                this->dashAttackTimer = 0.f;
                this->gliderBoostTimer = 0.f;
                return;
            }
        }
        if (data.Hit != nullptr && data.Hit->OnCollide != nullptr)
        {
            data.Hit->OnCollide(data.Direction);
        }
        this->dashAttackTimer = 0.f;
        this->gliderBoostTimer = 0.f;
        this->Speed.Y = 0.f;
        if (this->StateMachine->get_State() == 5)
        {
            Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Short);
            this->level->Displacement->AddBurst(Celeste::Actor::get_Center(), 0.5f, 8.f, 48.f, 0.4f, Ease::QuadOut, Ease::QuadOut);
            this->StateMachine->set_State(6);
        }
        return;
    }
}

bool Player::DreamDashCheck(Microsoft::Xna::Framework::Vector2 dir)
{
    if (this->get_Inventory().DreamDash && this->get_DashAttacking() && (dir.X == (float)System::Math::Sign(this->DashDir.X) || dir.Y == (float)System::Math::Sign(this->DashDir.Y)))
    {
        System::SharedPtr<DreamBlock> dreamBlock = Monocle::Entity::CollideFirst<System::SharedPtr<DreamBlock> >(this->Position + dir);
        if (dreamBlock != nullptr)
        {
            if (Monocle::Entity::CollideCheck<System::SharedPtr<Solid>,System::SharedPtr<DreamBlock> >(this->Position + dir))
            {
                Microsoft::Xna::Framework::Vector2 value(System::Math::Abs(dir.Y), System::Math::Abs(dir.X));
                bool flag;
                bool flag2;
                if (dir.X != 0.f)
                {
                    flag = (this->Speed.Y <= 0.f);
                    flag2 = (this->Speed.Y >= 0.f);
                }
                else
                {
                    flag = (this->Speed.X <= 0.f);
                    flag2 = (this->Speed.X >= 0.f);
                }
                if (flag)
                {
                    for (int32_t i = -1; i >= -4; i--)
                    {
                        Microsoft::Xna::Framework::Vector2 at = this->Position + dir + value * (float)i;
                        if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid>,System::SharedPtr<DreamBlock> >(at))
                        {
                            this->Position += value * (float)i;
                            this->dreamBlock = dreamBlock;
                            return true;
                        }
                    }
                }
                if (flag2)
                {
                    for (int32_t j = 1; j <= 4; j++)
                    {
                        Microsoft::Xna::Framework::Vector2 at2 = this->Position + dir + value * (float)j;
                        if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid>,System::SharedPtr<DreamBlock> >(at2))
                        {
                            this->Position += value * (float)j;
                            this->dreamBlock = dreamBlock;
                            return true;
                        }
                    }
                }
                return false;
            }
            this->dreamBlock = dreamBlock;
            return true;
        }
    }
    return false;
}

void Player::OnBoundsH()
{
    this->Speed.X = 0.f;
    if (this->StateMachine->get_State() == 5)
    {
        this->StateMachine->set_State(0);
    }
}

void Player::OnBoundsV()
{
    this->Speed.Y = 0.f;
    if (this->StateMachine->get_State() == 5)
    {
        this->StateMachine->set_State(0);
    }
}

void Player::OnSquish(CollisionData data)
{
    bool flag = false;
    if (!this->get_Ducking() && this->StateMachine->get_State() != 1)
    {
        flag = true;
        this->set_Ducking(true);
        data.Pusher->Collidable = true;
        if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >())
        {
            data.Pusher->Collidable = false;
            return;
        }
        Microsoft::Xna::Framework::Vector2 position = this->Position;
        this->Position = data.TargetPosition;
        if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >())
        {
            data.Pusher->Collidable = false;
            return;
        }
        this->Position = position;
        data.Pusher->Collidable = false;
    }
    if (!Celeste::Actor::TrySquishWiggle(data, 3, 5))
    {
        bool evenIfInvincible = false;
        if (data.Pusher != nullptr && data.Pusher->SquishEvenInAssistMode)
        {
            evenIfInvincible = true;
        }
        this->Die(Microsoft::Xna::Framework::Vector2::get_Zero(), evenIfInvincible, true);
        return;
    }
    if (flag && this->get_CanUnDuck())
    {
        this->set_Ducking(false);
    }
}

void Player::NormalBegin()
{
    this->maxFall = 160.f;
}

void Player::NormalEnd()
{
    this->wallBoostTimer = 0.f;
    this->wallSpeedRetentionTimer = 0.f;
    this->hopWaitX = 0;
}

bool Player::ClimbBoundsCheck(int32_t dir)
{
    return Celeste::Actor::get_Left() + (float)(dir * 2) >= (float)this->level->get_Bounds().get_Left() && Celeste::Actor::get_Right() + (float)(dir * 2) < (float)this->level->get_Bounds().get_Right();
}

void Player::ClimbTrigger(int32_t dir)
{
    this->climbTriggerDir = dir;
}

bool Player::ClimbCheck(int32_t dir, int32_t yAdd /* = 0*/)
{
    return this->ClimbBoundsCheck(dir) && !ClimbBlocker::Check(Celeste::Actor::get_Scene(), System::MakeSharedPtr(this), this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)yAdd + Microsoft::Xna::Framework::Vector2::get_UnitX() * 2.f * (float)this->Facing) && Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2((float)(dir * 2), (float)yAdd));
}

int32_t Player::NormalUpdate()
{
    if (this->get_LiftBoost().Y < 0.f && this->wasOnGround && !this->onGround && this->Speed.Y >= 0.f)
    {
        this->Speed.Y = this->get_LiftBoost().Y;
    }
    if (this->get_Holding() == nullptr)
    {
        if (Input::get_GrabCheck() && !this->get_IsTired() && !this->get_Ducking())
        {
            
            {
                auto component_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<Holdable> >())->GetEnumerator();
                while (component_enumerator->MoveNext())
                {
                    auto&& component = component_enumerator->get_Current();
                    
                    System::SharedPtr<Holdable> holdable = System::ExplicitCast<Celeste::Holdable>(component);
                    if (holdable->Check(System::MakeSharedPtr(this)) && this->Pickup(holdable))
                    {
                        return 8;
                    }
                }
            }
            if (this->Speed.Y < 0.f || System::Math::Sign(this->Speed.X) == (int32_t)(-(int32_t)this->Facing))
            {
                goto IL_1BD;
            }
            if (this->ClimbCheck((int32_t)this->Facing, 0))
            {
                this->set_Ducking(false);
                if (!SaveData::Instance->Assists.NoGrabbing)
                {
                    return 1;
                }
                this->ClimbTrigger((int32_t)this->Facing);
            }
            if (!SaveData::Instance->Assists.NoGrabbing && Input::MoveY < 1.f && this->level->Wind->Y <= 0.f)
            {
                for (int32_t i = 1; i <= 2; i++)
                {
                    if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)(-(float)i)) && this->ClimbCheck((int32_t)this->Facing, -i))
                    {
                        Celeste::Actor::MoveVExact(-i, static_cast<Collision>(nullptr), nullptr);
                        this->set_Ducking(false);
                        return 1;
                    }
                }
            }
        }
        IL_1BD:
        if (this->get_CanDash())
        {
            this->Speed += this->get_LiftBoost();
            return this->StartDash();
        }
        if (this->get_Ducking())
        {
            if (this->onGround && Input::MoveY != 1.f)
            {
                if (this->get_CanUnDuck())
                {
                    this->set_Ducking(false);
                    this->Sprite->Scale = Microsoft::Xna::Framework::Vector2(0.8f, 1.2f);
                }
                else if (this->Speed.X == 0.f)
                {
                    for (int32_t j = 4; j > 0; j--)
                    {
                        if (this->CanUnDuckAt(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)j))
                        {
                            Celeste::Actor::MoveH(50.f * Engine::get_DeltaTime(), static_cast<Collision>(nullptr), nullptr);
                            break;
                        }
                        if (this->CanUnDuckAt(this->Position - Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)j))
                        {
                            Celeste::Actor::MoveH(-50.f * Engine::get_DeltaTime(), static_cast<Collision>(nullptr), nullptr);
                            break;
                        }
                    }
                }
            }
        }
        else if (this->onGround && Input::MoveY == 1.f && this->Speed.Y >= 0.f)
        {
            this->set_Ducking(true);
            this->Sprite->Scale = Microsoft::Xna::Framework::Vector2(1.4f, 0.6f);
        }
    }
    else
    {
        if (!Input::get_GrabCheck() && this->minHoldTimer <= 0.f)
        {
            this->Throw();
        }
        if (!this->get_Ducking() && this->onGround && Input::MoveY == 1.f && this->Speed.Y >= 0.f && !this->holdCannotDuck)
        {
            this->Drop();
            this->set_Ducking(true);
            this->Sprite->Scale = Microsoft::Xna::Framework::Vector2(1.4f, 0.6f);
        }
        else if (this->onGround && this->get_Ducking() && this->Speed.Y >= 0.f)
        {
            if (this->get_CanUnDuck())
            {
                this->set_Ducking(false);
            }
            else
            {
                this->Drop();
            }
        }
        else if (this->onGround && Input::MoveY != 1.f && this->holdCannotDuck)
        {
            this->holdCannotDuck = false;
        }
    }
    if (this->get_Ducking() && this->onGround)
    {
        this->Speed.X = Calc::Approach(this->Speed.X, 0.f, 500.f * Engine::get_DeltaTime());
    }
    else
    {
        float num = this->onGround ? 1.f : 0.65f;
        if (this->onGround && static_cast<Session::CoreModes>(this->level->CoreMode) == Celeste::Session::CoreModes::Cold)
        {
            num *= 0.3f;
        }
        if (SaveData::Instance->Assists.LowFriction && this->lowFrictionStopTimer <= 0.f)
        {
            num *= (this->onGround ? 0.35f : 0.5f);
        }
        float num2;
        if (this->get_Holding() != nullptr && this->get_Holding()->SlowRun)
        {
            num2 = 70.f;
        }
        else if (this->get_Holding() != nullptr && this->get_Holding()->SlowFall && !this->onGround)
        {
            num2 = 108.00001f;
            num *= 0.5f;
        }
        else
        {
            num2 = 90.f;
        }
        if (this->level->InSpace)
        {
            num2 *= 0.6f;
        }
        if (System::Math::Abs(this->Speed.X) > num2 && System::Math::Sign(this->Speed.X) == this->moveX)
        {
            this->Speed.X = Calc::Approach(this->Speed.X, num2 * (float)this->moveX, 400.f * num * Engine::get_DeltaTime());
        }
        else
        {
            this->Speed.X = Calc::Approach(this->Speed.X, num2 * (float)this->moveX, 1000.f * num * Engine::get_DeltaTime());
        }
    }
    float num3 = 160.f;
    float num4 = 240.f;
    if (this->level->InSpace)
    {
        num3 *= 0.6f;
        num4 *= 0.6f;
    }
    if (this->get_Holding() != nullptr && this->get_Holding()->SlowFall && this->forceMoveXTimer <= 0.f)
    {
        if (Input::GliderMoveY == 1.f)
        {
            num3 = 120.f;
        }
        else if (this->windMovedUp && Input::GliderMoveY == -1.f)
        {
            num3 = -32.f;
        }
        else if (Input::GliderMoveY == -1.f)
        {
            num3 = 24.f;
        }
        else if (this->windMovedUp)
        {
            num3 = 0.f;
        }
        else
        {
            num3 = 40.f;
        }
        this->maxFall = Calc::Approach(this->maxFall, num3, 300.f * Engine::get_DeltaTime());
    }
    else if (Input::MoveY == 1.f && this->Speed.Y >= num3)
    {
        this->maxFall = Calc::Approach(this->maxFall, num4, 300.f * Engine::get_DeltaTime());
        float num5 = num3 + (num4 - num3) * 0.5f;
        if (this->Speed.Y >= num5)
        {
            float amount = System::Math::Min(1.f, (this->Speed.Y - num5) / (num4 - num5));
            this->Sprite->Scale.X = Microsoft::Xna::Framework::MathHelper::Lerp(1.f, 0.5f, amount);
            this->Sprite->Scale.Y = Microsoft::Xna::Framework::MathHelper::Lerp(1.f, 1.5f, amount);
        }
    }
    else
    {
        this->maxFall = Calc::Approach(this->maxFall, num3, 300.f * Engine::get_DeltaTime());
    }
    if (!this->onGround)
    {
        float target = this->maxFall;
        if (this->get_Holding() != nullptr && this->get_Holding()->SlowFall)
        {
            this->holdCannotDuck = (Input::MoveY == 1.f);
        }
        if ((this->moveX == (int32_t)this->Facing || (this->moveX == 0 && Input::get_GrabCheck())) && Input::MoveY->Value != 1)
        {
            if (this->Speed.Y >= 0.f && this->wallSlideTimer > 0.f && this->get_Holding() == nullptr && this->ClimbBoundsCheck((int32_t)this->Facing) && Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->Facing) && !ClimbBlocker::EdgeCheck(this->level, System::MakeSharedPtr(this), (int32_t)this->Facing) && this->get_CanUnDuck())
            {
                this->set_Ducking(false);
                this->wallSlideDir = (int32_t)this->Facing;
            }
            if (this->wallSlideDir != 0)
            {
                if (Input::get_GrabCheck())
                {
                    this->ClimbTrigger(this->wallSlideDir);
                }
                if (this->wallSlideTimer > 0.6f && ClimbBlocker::Check(this->level, System::MakeSharedPtr(this), this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->wallSlideDir))
                {
                    this->wallSlideTimer = 0.6f;
                }
                target = Microsoft::Xna::Framework::MathHelper::Lerp(160.f, 20.f, this->wallSlideTimer / 1.2f);
                if (this->wallSlideTimer / 1.2f > 0.65f)
                {
                    this->CreateWallSlideParticles(this->wallSlideDir);
                }
            }
        }
        float num6 = (System::Math::Abs(this->Speed.Y) < 40.f && (Input::Jump->get_Check() || this->AutoJump)) ? 0.5f : 1.f;
        if (this->get_Holding() != nullptr && this->get_Holding()->SlowFall && this->forceMoveXTimer <= 0.f)
        {
            num6 *= 0.5f;
        }
        if (this->level->InSpace)
        {
            num6 *= 0.6f;
        }
        this->Speed.Y = Calc::Approach(this->Speed.Y, target, 900.f * num6 * Engine::get_DeltaTime());
    }
    if (this->varJumpTimer > 0.f)
    {
        if (this->AutoJump || Input::Jump->get_Check())
        {
            this->Speed.Y = System::Math::Min(this->Speed.Y, this->varJumpSpeed);
        }
        else
        {
            this->varJumpTimer = 0.f;
        }
    }
    if (Input::Jump->get_Pressed() && (TalkComponent::PlayerOver == nullptr || !Input::Talk->get_Pressed()))
    {
        if (this->jumpGraceTimer > 0.f)
        {
            this->Jump(true, true);
        }
        else if (this->get_CanUnDuck())
        {
            bool canUnDuck = this->get_CanUnDuck();
            System::SharedPtr<Water> water;
            if (canUnDuck && this->WallJumpCheck(1))
            {
                if (this->Facing == Celeste::Facings::Right && Input::get_GrabCheck() && !SaveData::Instance->Assists.NoGrabbing && this->Stamina > 0.f && this->get_Holding() == nullptr && !ClimbBlocker::Check(Celeste::Actor::get_Scene(), System::MakeSharedPtr(this), this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * 3.f))
                {
                    this->ClimbJump();
                }
                else if (this->get_DashAttacking() && this->get_SuperWallJumpAngleCheck())
                {
                    this->SuperWallJump(-1);
                }
                else
                {
                    this->WallJump(-1);
                }
            }
            else if (canUnDuck && this->WallJumpCheck(-1))
            {
                if (this->Facing == Celeste::Facings::Left && Input::get_GrabCheck() && !SaveData::Instance->Assists.NoGrabbing && this->Stamina > 0.f && this->get_Holding() == nullptr && !ClimbBlocker::Check(Celeste::Actor::get_Scene(), System::MakeSharedPtr(this), this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * -3.f))
                {
                    this->ClimbJump();
                }
                else if (this->get_DashAttacking() && this->get_SuperWallJumpAngleCheck())
                {
                    this->SuperWallJump(1);
                }
                else
                {
                    this->WallJump(1);
                }
            }
            else if ((water = Monocle::Entity::CollideFirst<System::SharedPtr<Water> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * 2.f)) != nullptr)
            {
                this->Jump(true, true);
                water->TopSurface->DoRipple(this->Position, 1.f);
            }
        }
    }
    return 0;
}

void Player::CreateWallSlideParticles(int32_t dir)
{
    if (Celeste::Actor::get_Scene()->OnInterval(0.01f))
    {
        int32_t index = -1;
        System::SharedPtr<Platform> platformByPriority = SurfaceIndex::GetPlatformByPriority(Monocle::Entity::CollideAll<System::SharedPtr<Platform> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)dir * 4.f, this->temp));
        if (platformByPriority != nullptr)
        {
            index = platformByPriority->GetWallSoundIndex(System::MakeSharedPtr(this), dir);
        }
        System::SharedPtr<ParticleType> particleType = this->DustParticleFromSurfaceIndex(index);
        float num = (particleType == ParticleTypes::Dust) ? 5.f : 2.f;
        Microsoft::Xna::Framework::Vector2 vector = Celeste::Actor::get_Center();
        if (dir == 1)
        {
            vector += Microsoft::Xna::Framework::Vector2(num, 4.f);
        }
        else
        {
            vector += Microsoft::Xna::Framework::Vector2(-num, 4.f);
        }
        Dust::Burst(vector, -1.5707964f, 1, particleType);
    }
}

void Player::PlaySweatEffectDangerOverride(System::String state)
{
    if (this->Stamina <= 20.f)
    {
        this->sweatSprite->Play(u"danger", false, false);
        return;
    }
    this->sweatSprite->Play(state, false, false);
}

void Player::ClimbBegin()
{
    this->AutoJump = false;
    this->Speed.X = 0.f;
    this->Speed.Y = this->Speed.Y * 0.2f;
    this->wallSlideTimer = 1.2f;
    this->climbNoMoveTimer = 0.1f;
    this->wallBoostTimer = 0.f;
    this->lastClimbMove = 0;
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Short);
    int32_t num = 0;
    while (num < 2 && !Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->Facing))
    {
        this->Position += Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->Facing;
        num++;
    }
    System::SharedPtr<Platform> platformByPriority = SurfaceIndex::GetPlatformByPriority(Monocle::Entity::CollideAll<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->Facing, this->temp));
    if (platformByPriority != nullptr)
    {
        this->Play(u"event:/char/madeline/grab", u"surface_index", (float)platformByPriority->GetWallSoundIndex(System::MakeSharedPtr(this), (int32_t)this->Facing));
        if (System::ObjectExt::Is<DreamBlock>(platformByPriority))
        {
            (System::AsCast<Celeste::DreamBlock>(platformByPriority))->FootstepRipple(this->Position + Microsoft::Xna::Framework::Vector2((float)(this->Facing * (Facings)3), -4.f));
        }
    }
}

void Player::ClimbEnd()
{
    if (this->conveyorLoopSfx != nullptr)
    {
        this->conveyorLoopSfx->setParameterValue(u"end", 1.f);
        this->conveyorLoopSfx->release();
        this->conveyorLoopSfx.reset();
    }
    this->wallSpeedRetentionTimer = 0.f;
    if (this->sweatSprite != nullptr && this->sweatSprite->get_CurrentAnimationID() != u"jump")
    {
        this->sweatSprite->Play(u"idle", false, false);
    }
}

int32_t Player::ClimbUpdate()
{
    this->climbNoMoveTimer -= Engine::get_DeltaTime();
    if (this->onGround)
    {
        this->Stamina = 110.f;
    }
    if (Input::Jump->get_Pressed() && (!this->get_Ducking() || this->get_CanUnDuck()))
    {
        if (this->moveX == (int32_t)(-(int32_t)this->Facing))
        {
            this->WallJump((int32_t)(-(int32_t)this->Facing));
        }
        else
        {
            this->ClimbJump();
        }
        return 0;
    }
    if (this->get_CanDash())
    {
        this->Speed += this->get_LiftBoost();
        return this->StartDash();
    }
    if (!Input::get_GrabCheck())
    {
        this->Speed += this->get_LiftBoost();
        this->Play(u"event:/char/madeline/grab_letgo", nullptr, 0.f);
        return 0;
    }
    if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->Facing))
    {
        if (this->Speed.Y < 0.f)
        {
            if (this->wallBoosting)
            {
                this->Speed += this->get_LiftBoost();
                this->Play(u"event:/char/madeline/grab_letgo", nullptr, 0.f);
            }
            else
            {
                this->ClimbHop();
            }
        }
        return 0;
    }
    System::SharedPtr<WallBooster> wallBooster = this->WallBoosterCheck();
    if (this->climbNoMoveTimer <= 0.f && wallBooster != nullptr)
    {
        this->wallBoosting = true;
        if (this->conveyorLoopSfx == nullptr)
        {
            this->conveyorLoopSfx = Audio::Play(u"event:/game/09_core/conveyor_activate", this->Position, u"end", 0.f);
        }
        Audio::Position(this->conveyorLoopSfx, this->Position);
        this->Speed.Y = Calc::Approach(this->Speed.Y, -160.f, 600.f * Engine::get_DeltaTime());
        Celeste::Actor::set_LiftSpeed(Microsoft::Xna::Framework::Vector2::get_UnitY() * System::Math::Max(this->Speed.Y, -80.f));
        Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Short);
    }
    else
    {
        this->wallBoosting = false;
        if (this->conveyorLoopSfx != nullptr)
        {
            this->conveyorLoopSfx->setParameterValue(u"end", 1.f);
            this->conveyorLoopSfx->release();
            this->conveyorLoopSfx.reset();
        }
        float num = 0.f;
        bool flag = false;
        if (this->climbNoMoveTimer <= 0.f)
        {
            if (ClimbBlocker::Check(Celeste::Actor::get_Scene(), System::MakeSharedPtr(this), this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->Facing))
            {
                flag = true;
            }
            else if (Input::MoveY->Value == -1)
            {
                num = -45.f;
                if (Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position - Microsoft::Xna::Framework::Vector2::get_UnitY()) || (this->ClimbHopBlockedCheck() && this->SlipCheck(-1.f)))
                {
                    if (this->Speed.Y < 0.f)
                    {
                        this->Speed.Y = 0.f;
                    }
                    num = 0.f;
                    flag = true;
                }
                else if (this->SlipCheck(0.f))
                {
                    this->ClimbHop();
                    return 0;
                }
            }
            else if (Input::MoveY->Value == 1)
            {
                num = 80.f;
                if (this->onGround)
                {
                    if (this->Speed.Y > 0.f)
                    {
                        this->Speed.Y = 0.f;
                    }
                    num = 0.f;
                }
                else
                {
                    this->CreateWallSlideParticles((int32_t)this->Facing);
                }
            }
            else
            {
                flag = true;
            }
        }
        else
        {
            flag = true;
        }
        this->lastClimbMove = System::Math::Sign(num);
        if (flag && this->SlipCheck(0.f))
        {
            num = 30.f;
        }
        this->Speed.Y = Calc::Approach(this->Speed.Y, num, 900.f * Engine::get_DeltaTime());
    }
    if (Input::MoveY->Value != 1 && this->Speed.Y > 0.f && !Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2((float)this->Facing, 1.f)))
    {
        this->Speed.Y = 0.f;
    }
    if (this->climbNoMoveTimer <= 0.f)
    {
        if (this->lastClimbMove == -1)
        {
            this->Stamina -= 45.454544f * Engine::get_DeltaTime();
            if (this->Stamina <= 20.f)
            {
                this->sweatSprite->Play(u"danger", false, false);
            }
            else if (this->sweatSprite->get_CurrentAnimationID() != u"climbLoop")
            {
                this->sweatSprite->Play(u"climb", false, false);
            }
            if (Celeste::Actor::get_Scene()->OnInterval(0.2f))
            {
                Input::Rumble(Celeste::RumbleStrength::Climb, Celeste::RumbleLength::Short);
            }
        }
        else
        {
            if (this->lastClimbMove == 0)
            {
                this->Stamina -= 10.f * Engine::get_DeltaTime();
            }
            if (!this->onGround)
            {
                this->PlaySweatEffectDangerOverride(u"still");
                if (Celeste::Actor::get_Scene()->OnInterval(0.8f))
                {
                    Input::Rumble(Celeste::RumbleStrength::Climb, Celeste::RumbleLength::Short);
                }
            }
            else
            {
                this->PlaySweatEffectDangerOverride(u"idle");
            }
        }
    }
    else
    {
        this->PlaySweatEffectDangerOverride(u"idle");
    }
    if (this->Stamina <= 0.f)
    {
        this->Speed += this->get_LiftBoost();
        return 0;
    }
    return 1;
}

System::SharedPtr<WallBooster> Player::WallBoosterCheck()
{
    if (ClimbBlocker::Check(Celeste::Actor::get_Scene(), System::MakeSharedPtr(this), this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->Facing))
    {
        return nullptr;
    }
    
    {
        auto entity_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<WallBooster> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<WallBooster> wallBooster = System::ExplicitCast<Celeste::WallBooster>(entity);
            if (wallBooster->Facing == this->Facing && Monocle::Entity::CollideCheck(wallBooster))
            {
                return wallBooster;
            }
        }
    }
    return nullptr;
}

void Player::ClimbHop()
{
    this->climbHopSolid = Monocle::Entity::CollideFirst<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->Facing);
    this->playFootstepOnLand = 0.5f;
    if (this->climbHopSolid != nullptr)
    {
        this->climbHopSolidPosition = this->climbHopSolid->Position;
        this->hopWaitX = (int32_t)this->Facing;
        this->hopWaitXSpeed = (float)this->Facing * 100.f;
    }
    else
    {
        this->hopWaitX = 0;
        this->Speed.X = (float)this->Facing * 100.f;
    }
    this->lowFrictionStopTimer = 0.15f;
    this->Speed.Y = System::Math::Min(this->Speed.Y, -120.f);
    this->forceMoveX = 0;
    this->forceMoveXTimer = 0.2f;
    this->fastJump = false;
    this->noWindTimer = 0.3f;
    this->Play(u"event:/char/madeline/climb_ledge", nullptr, 0.f);
}

bool Player::SlipCheck(float addY /* = 0.f*/)
{
    Microsoft::Xna::Framework::Vector2 vector;
    if (this->Facing == Celeste::Facings::Right)
    {
        vector = Celeste::Actor::get_TopRight() + Microsoft::Xna::Framework::Vector2::get_UnitY() * (4.f + addY);
    }
    else
    {
        vector = Celeste::Actor::get_TopLeft() - Microsoft::Xna::Framework::Vector2::get_UnitX() + Microsoft::Xna::Framework::Vector2::get_UnitY() * (4.f + addY);
    }
    return !Celeste::Actor::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(vector) && !Celeste::Actor::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(vector + Microsoft::Xna::Framework::Vector2::get_UnitY() * (-4.f + addY));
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
bool Player::ClimbHopBlockedCheck()
{
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Follower>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Follower>>::Enumerator>(this->Leader->Followers->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                if (System::ObjectExt::Is<StrawberrySeed>(enumerator->get_Current()->get_Entity()))
                {
                    return true;
                }
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator> enumerator2 = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator>(Celeste::Actor::get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<LedgeBlocker> >()->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_1({ enumerator2});
        // ------------------------------------------
        
        try
        {
            while (enumerator2->MoveNext())
            {
                if ((System::ExplicitCast<Celeste::LedgeBlocker>(enumerator2->get_Current()))->HopBlockCheck(System::MakeSharedPtr(this)))
                {
                    return true;
                }
            }
        }
        catch(...)
        {
            __dispose_guard_1.SetCurrentException(std::current_exception());
        }
    }
    return Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position - Microsoft::Xna::Framework::Vector2::get_UnitY() * 6.f);
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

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
bool Player::JumpThruBoostBlockedCheck()
{
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator>(Celeste::Actor::get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<LedgeBlocker> >()->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                if ((System::ExplicitCast<Celeste::LedgeBlocker>(enumerator->get_Current()))->JumpThruBoostCheck(System::MakeSharedPtr(this)))
                {
                    return true;
                }
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    return false;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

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
bool Player::DashCorrectCheck(Microsoft::Xna::Framework::Vector2 add)
{
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    System::SharedPtr<Monocle::Collider> collider = Celeste::Actor::get_Collider();
    this->Position += add;
    Celeste::Actor::set_Collider(this->hurtbox);
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator>(Celeste::Actor::get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<LedgeBlocker> >()->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                if ((System::ExplicitCast<Celeste::LedgeBlocker>(enumerator->get_Current()))->DashCorrectCheck(System::MakeSharedPtr(this)))
                {
                    this->Position = position;
                    Celeste::Actor::set_Collider(collider);
                    return true;
                }
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    this->Position = position;
    Celeste::Actor::set_Collider(collider);
    return false;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

int32_t Player::StartDash()
{
    this->wasDashB = (this->Dashes == 2);
    this->Dashes = System::Math::Max(0, this->Dashes - 1);
    this->demoDashed = Input::get_CrouchDashPressed();
    Input::Dash->ConsumeBuffer();
    Input::CrouchDash->ConsumeBuffer();
    return 2;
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
void Player::CallDashEvents()
{
    if (!this->calledDashEvents)
    {
        this->calledDashEvents = true;
        if (this->CurrentBooster == nullptr)
        {
            SaveData::Instance->TotalDashes++;
            this->level->Session->Dashes++;
            Stats::Increment(Celeste::Stat::DASHES, 1);
            bool flag = this->DashDir.Y < 0.f || (this->DashDir.Y == 0.f && this->DashDir.X > 0.f);
            if (this->DashDir == Microsoft::Xna::Framework::Vector2::get_Zero())
            {
                flag = (this->Facing == Celeste::Facings::Right);
            }
            if (flag)
            {
                if (this->wasDashB)
                {
                    this->Play(u"event:/char/madeline/dash_pink_right", nullptr, 0.f);
                }
                else
                {
                    this->Play(u"event:/char/madeline/dash_red_right", nullptr, 0.f);
                }
            }
            else if (this->wasDashB)
            {
                this->Play(u"event:/char/madeline/dash_pink_left", nullptr, 0.f);
            }
            else
            {
                this->Play(u"event:/char/madeline/dash_red_left", nullptr, 0.f);
            }
            if (this->SwimCheck())
            {
                this->Play(u"event:/char/madeline/water_dash_gen", nullptr, 0.f);
            }
            {
                System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator>(Celeste::Actor::get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<DashListener> >()->GetEnumerator());
                // Clearing resources under 'using' statement
                System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
                // ------------------------------------------
                
                try
                {
                    while (enumerator->MoveNext())
                    {
                        System::SharedPtr<Component> component = enumerator->get_Current();
                        System::SharedPtr<DashListener> dashListener = System::ExplicitCast<Celeste::DashListener>(component);
                        if (dashListener->OnDash != nullptr)
                        {
                            dashListener->OnDash(this->DashDir);
                        }
                    }
                    return;
                }
                catch(...)
                {
                    __dispose_guard_0.SetCurrentException(std::current_exception());
                }
            }
        }
        this->CurrentBooster->PlayerBoosted(System::MakeSharedPtr(this), this->DashDir);
        this->CurrentBooster.reset();
    }
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void Player::DashBegin()
{
    this->calledDashEvents = false;
    this->dashStartedOnGround = this->onGround;
    this->launched = false;
    this->canCurveDash = true;
    if (Engine::TimeRate > 0.25f)
    {
        Celeste::Celeste::Freeze(0.05f);
    }
    this->dashCooldownTimer = 0.2f;
    this->dashRefillCooldownTimer = 0.1f;
    this->set_StartedDashing(true);
    this->wallSlideTimer = 1.2f;
    this->dashTrailTimer = 0.f;
    this->dashTrailCounter = 0;
    if (!SaveData::Instance->Assists.DashAssist)
    {
        Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    }
    this->dashAttackTimer = 0.3f;
    this->gliderBoostTimer = 0.55f;
    if (SaveData::Instance->Assists.SuperDashing)
    {
        this->dashAttackTimer += 0.15f;
    }
    this->beforeDashSpeed = this->Speed;
    this->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->DashDir = Microsoft::Xna::Framework::Vector2::get_Zero();
    if (!this->onGround && this->get_Ducking() && this->get_CanUnDuck())
    {
        this->set_Ducking(false);
    }
    else if (!this->get_Ducking() && (this->demoDashed || Input::MoveY->Value == 1))
    {
        this->set_Ducking(true);
    }
    this->DashAssistInit();
}

void Player::DashAssistInit()
{
    if (SaveData::Instance->Assists.DashAssist && !this->demoDashed)
    {
        Input::LastAim = Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->Facing;
        Engine::DashAssistFreeze = true;
        Engine::DashAssistFreezePress = false;
        System::SharedPtr<PlayerDashAssist> playerDashAssist = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<PlayerDashAssist> >();
        if (playerDashAssist == nullptr)
        {
            Celeste::Actor::get_Scene()->Add(playerDashAssist = System::MakeObject<PlayerDashAssist>());
        }
        playerDashAssist->Direction = Calc::Angle(Input::GetAimVector(this->Facing));
        playerDashAssist->Scale = 0.f;
        playerDashAssist->Offset = ((this->CurrentBooster == nullptr && this->StateMachine->get_PreviousState() != 5) ? Microsoft::Xna::Framework::Vector2::get_Zero() : Microsoft::Xna::Framework::Vector2(0.f, -4.f));
    }
}

void Player::DashEnd()
{
    this->CallDashEvents();
    this->demoDashed = false;
}

int32_t Player::DashUpdate()
{
    this->set_StartedDashing(false);
    if (this->dashTrailTimer > 0.f)
    {
        this->dashTrailTimer -= Engine::get_DeltaTime();
        if (this->dashTrailTimer <= 0.f)
        {
            this->CreateTrail();
            this->dashTrailCounter--;
            if (this->dashTrailCounter > 0)
            {
                this->dashTrailTimer = 0.1f;
            }
        }
    }
    if (SaveData::Instance->Assists.SuperDashing && this->canCurveDash && Input::Aim->get_Value() != Microsoft::Xna::Framework::Vector2::get_Zero() && this->Speed != Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        Microsoft::Xna::Framework::Vector2 vector = Input::GetAimVector(Celeste::Facings::Right);
        vector = this->CorrectDashPrecision(vector);
        float num = Microsoft::Xna::Framework::Vector2::Dot(vector, Calc::SafeNormalize(this->Speed));
        if (num >= -0.1f && num < 0.99f)
        {
            this->Speed = Calc::RotateTowards(this->Speed, Calc::Angle(vector), 4.1887903f * Engine::get_DeltaTime());
            this->DashDir = Calc::SafeNormalize(this->Speed);
            this->DashDir = this->CorrectDashPrecision(this->DashDir);
        }
    }
    if (SaveData::Instance->Assists.SuperDashing && this->get_CanDash())
    {
        this->StartDash();
        this->StateMachine->ForceState(2);
        return 2;
    }
    if (this->get_Holding() == nullptr && this->DashDir != Microsoft::Xna::Framework::Vector2::get_Zero() && Input::get_GrabCheck() && !this->get_IsTired() && this->get_CanUnDuck())
    {
        auto component_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<Holdable> >())->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            System::SharedPtr<Holdable> holdable = System::ExplicitCast<Celeste::Holdable>(component);
            if (holdable->Check(System::MakeSharedPtr(this)) && this->Pickup(holdable))
            {
                return 8;
            }
        }
    }
    if (System::Math::Abs(this->DashDir.Y) < 0.1f)
    {
        
        {
            auto entity_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<JumpThru> >())->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                System::SharedPtr<JumpThru> jumpThru = System::ExplicitCast<Celeste::JumpThru>(entity);
                if (Monocle::Entity::CollideCheck(jumpThru) && Celeste::Actor::get_Bottom() - jumpThru->get_Top() <= 6.f && !this->DashCorrectCheck(Microsoft::Xna::Framework::Vector2::get_UnitY() * (jumpThru->get_Top() - Celeste::Actor::get_Bottom())))
                {
                    Celeste::Actor::MoveVExact((int32_t)(jumpThru->get_Top() - Celeste::Actor::get_Bottom()), static_cast<Collision>(nullptr), nullptr);
                }
            }
        }
        if (this->get_CanUnDuck() && Input::Jump->get_Pressed() && this->jumpGraceTimer > 0.f)
        {
            this->SuperJump();
            return 0;
        }
    }
    if (this->get_SuperWallJumpAngleCheck())
    {
        if (Input::Jump->get_Pressed() && this->get_CanUnDuck())
        {
            if (this->WallJumpCheck(1))
            {
                this->SuperWallJump(-1);
                return 0;
            }
            if (this->WallJumpCheck(-1))
            {
                this->SuperWallJump(1);
                return 0;
            }
        }
    }
    else if (Input::Jump->get_Pressed() && this->get_CanUnDuck())
    {
        if (this->WallJumpCheck(1))
        {
            if (this->Facing == Celeste::Facings::Right && Input::get_GrabCheck() && this->Stamina > 0.f && this->get_Holding() == nullptr && !ClimbBlocker::Check(Celeste::Actor::get_Scene(), System::MakeSharedPtr(this), this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * 3.f))
            {
                this->ClimbJump();
            }
            else
            {
                this->WallJump(-1);
            }
            return 0;
        }
        if (this->WallJumpCheck(-1))
        {
            if (this->Facing == Celeste::Facings::Left && Input::get_GrabCheck() && this->Stamina > 0.f && this->get_Holding() == nullptr && !ClimbBlocker::Check(Celeste::Actor::get_Scene(), System::MakeSharedPtr(this), this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * -3.f))
            {
                this->ClimbJump();
            }
            else
            {
                this->WallJump(1);
            }
            return 0;
        }
    }
    if (this->Speed != Microsoft::Xna::Framework::Vector2::get_Zero() && this->level->OnInterval(0.02f))
    {
        System::SharedPtr<ParticleType> type;
        if (!this->wasDashB)
        {
            type = Player::P_DashA;
        }
        else if (this->Sprite->get_Mode() == Celeste::PlayerSpriteMode::MadelineAsBadeline)
        {
            type = Player::P_DashBadB;
        }
        else
        {
            type = Player::P_DashB;
        }
        this->level->ParticlesFG->Emit(type, Celeste::Actor::get_Center() + Calc::Range(Calc::Random, Microsoft::Xna::Framework::Vector2::get_One() * -2.f, Microsoft::Xna::Framework::Vector2::get_One() * 2.f), Calc::Angle(this->DashDir));
    }
    return 2;
}

Microsoft::Xna::Framework::Vector2 Player::CorrectDashPrecision(Microsoft::Xna::Framework::Vector2 dir)
{
    if (dir.X != 0.f && System::Math::Abs(dir.X) < 0.001f)
    {
        dir.X = 0.f;
        dir.Y = (float)System::Math::Sign(dir.Y);
    }
    else if (dir.Y != 0.f && System::Math::Abs(dir.Y) < 0.001f)
    {
        dir.Y = 0.f;
        dir.X = (float)System::Math::Sign(dir.X);
    }
    return dir;
}

System::SharedPtr<System::Collections::IEnumerator> Player::DashCoroutine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    if (SaveData::Instance->Assists.DashAssist)
    {
        Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    }
    this->level->Displacement->AddBurst(Celeste::Actor::get_Center(), 0.4f, 8.f, 64.f, 0.5f, Ease::QuadOut, Ease::QuadOut);
    Microsoft::Xna::Framework::Vector2 vector = this->lastAim;
    if (this->OverrideDashDirection != nullptr)
    {
        vector = this->OverrideDashDirection.get_Value();
    }
    vector = this->CorrectDashPrecision(vector);
    Microsoft::Xna::Framework::Vector2 vector2 = vector * 240.f;
    if (System::Math::Sign(this->beforeDashSpeed.X) == System::Math::Sign(vector2.X) && System::Math::Abs(this->beforeDashSpeed.X) > System::Math::Abs(vector2.X))
    {
        vector2.X = this->beforeDashSpeed.X;
    }
    this->Speed = vector2;
    if (Monocle::Entity::CollideCheck<System::SharedPtr<Water> >())
    {
        this->Speed *= 0.75f;
    }
    this->gliderBoostDir = (this->DashDir = vector);
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->DirectionalShake(this->DashDir, 0.2f);
    if (this->DashDir.X != 0.f)
    {
        this->Facing = (Facings)System::Math::Sign(this->DashDir.X);
    }
    this->CallDashEvents();
    if (this->StateMachine->get_PreviousState() == 19)
    {
        this->level->Particles->Emit(FlyFeather::P_Boost, 12, Celeste::Actor::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 4.f, Calc::Angle((-vector)));
    }
    if (this->onGround && this->DashDir.X != 0.f && this->DashDir.Y > 0.f && this->Speed.Y > 0.f && (!this->get_Inventory().DreamDash || !Monocle::Entity::CollideCheck<System::SharedPtr<DreamBlock> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY())))
    {
        this->DashDir.X = (float)System::Math::Sign(this->DashDir.X);
        this->DashDir.Y = 0.f;
        this->Speed.Y = 0.f;
        this->Speed.X = this->Speed.X * 1.2f;
        this->set_Ducking(true);
    }
    SlashFx::Burst(Celeste::Actor::get_Center(), Calc::Angle(this->DashDir));
    this->CreateTrail();
    if (SaveData::Instance->Assists.SuperDashing)
    {
        this->dashTrailTimer = 0.1f;
        this->dashTrailCounter = 2;
    }
    else
    {
        this->dashTrailTimer = 0.08f;
        this->dashTrailCounter = 1;
    }
    if (this->DashDir.X != 0.f && Input::get_GrabCheck())
    {
        System::SharedPtr<SwapBlock> swapBlock = Monocle::Entity::CollideFirst<System::SharedPtr<SwapBlock> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)System::Math::Sign(this->DashDir.X));
        if (swapBlock != nullptr && swapBlock->Direction.X == (float)System::Math::Sign(this->DashDir.X))
        {
            this->StateMachine->set_State(1);
            this->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
            // CSPORTCPP: Unsupported statement type YieldBreakStatement
            //yield break;
            
        }
    }
    Microsoft::Xna::Framework::Vector2 swapCancel = Microsoft::Xna::Framework::Vector2::get_One();
    
    {
        auto entity_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<SwapBlock> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<SwapBlock> swapBlock2 = System::ExplicitCast<Celeste::SwapBlock>(entity);
            if (Monocle::Entity::CollideCheck(swapBlock2, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY()) && swapBlock2 != nullptr && swapBlock2->Swapping)
            {
                if (this->DashDir.X != 0.f && swapBlock2->Direction.X == (float)System::Math::Sign(this->DashDir.X))
                {
                    this->Speed.X = (swapCancel.X = 0.f);
                }
                if (this->DashDir.Y != 0.f && swapBlock2->Direction.Y == (float)System::Math::Sign(this->DashDir.Y))
                {
                    this->Speed.Y = (swapCancel.Y = 0.f);
                }
            }
        }
    }
    if (SaveData::Instance->Assists.SuperDashing)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.3f;
        
    }
    else
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.15f;
        
    }
    this->CreateTrail();
    this->AutoJump = true;
    this->AutoJumpTimer = 0.f;
    if (this->DashDir.Y <= 0.f)
    {
        this->Speed = this->DashDir * 160.f;
        this->Speed.X = this->Speed.X * swapCancel.X;
        this->Speed.Y = this->Speed.Y * swapCancel.Y;
    }
    if (this->Speed.Y < 0.f)
    {
        this->Speed.Y = this->Speed.Y * 0.75f;
    }
    this->StateMachine->set_State(0);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

bool Player::SwimCheck()
{
    return Monocle::Entity::CollideCheck<System::SharedPtr<Water> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * -8.f) && Monocle::Entity::CollideCheck<System::SharedPtr<Water> >(this->Position);
}

bool Player::SwimUnderwaterCheck()
{
    return Monocle::Entity::CollideCheck<System::SharedPtr<Water> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * -9.f);
}

bool Player::SwimJumpCheck()
{
    return !Monocle::Entity::CollideCheck<System::SharedPtr<Water> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * -14.f);
}

bool Player::SwimRiseCheck()
{
    return !Monocle::Entity::CollideCheck<System::SharedPtr<Water> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * -18.f);
}

bool Player::UnderwaterMusicCheck()
{
    return Monocle::Entity::CollideCheck<System::SharedPtr<Water> >(this->Position) && Monocle::Entity::CollideCheck<System::SharedPtr<Water> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * -12.f);
}

void Player::SwimBegin()
{
    if (this->Speed.Y > 0.f)
    {
        this->Speed.Y = this->Speed.Y * 0.5f;
    }
    this->Stamina = 110.f;
}

int32_t Player::SwimUpdate()
{
    if (!this->SwimCheck())
    {
        return 0;
    }
    if (this->get_CanUnDuck())
    {
        this->set_Ducking(false);
    }
    if (this->get_CanDash())
    {
        this->demoDashed = Input::get_CrouchDashPressed();
        Input::Dash->ConsumeBuffer();
        Input::CrouchDash->ConsumeBuffer();
        return 2;
    }
    bool flag = this->SwimUnderwaterCheck();
    if (!flag && this->Speed.Y >= 0.f && Input::get_GrabCheck() && !this->get_IsTired() && this->get_CanUnDuck() && System::Math::Sign(this->Speed.X) != (int32_t)(-(int32_t)this->Facing) && this->ClimbCheck((int32_t)this->Facing, 0))
    {
        if (SaveData::Instance->Assists.NoGrabbing)
        {
            this->ClimbTrigger((int32_t)this->Facing);
        }
        else if (!Celeste::Actor::MoveVExact(-1, static_cast<Collision>(nullptr), nullptr))
        {
            this->set_Ducking(false);
            return 1;
        }
    }
    Microsoft::Xna::Framework::Vector2 vector = Input::Feather->get_Value();
    vector = Calc::SafeNormalize(vector);
    float num = flag ? 60.f : 80.f;
    float num2 = 80.f;
    if (System::Math::Abs(this->Speed.X) > 80.f && System::Math::Sign(this->Speed.X) == System::Math::Sign(vector.X))
    {
        this->Speed.X = Calc::Approach(this->Speed.X, num * vector.X, 400.f * Engine::get_DeltaTime());
    }
    else
    {
        this->Speed.X = Calc::Approach(this->Speed.X, num * vector.X, 600.f * Engine::get_DeltaTime());
    }
    if (vector.Y == 0.f && this->SwimRiseCheck())
    {
        this->Speed.Y = Calc::Approach(this->Speed.Y, -60.f, 600.f * Engine::get_DeltaTime());
    }
    else if (vector.Y >= 0.f || this->SwimUnderwaterCheck())
    {
        if (System::Math::Abs(this->Speed.Y) > 80.f && System::Math::Sign(this->Speed.Y) == System::Math::Sign(vector.Y))
        {
            this->Speed.Y = Calc::Approach(this->Speed.Y, num2 * vector.Y, 400.f * Engine::get_DeltaTime());
        }
        else
        {
            this->Speed.Y = Calc::Approach(this->Speed.Y, num2 * vector.Y, 600.f * Engine::get_DeltaTime());
        }
    }
    if (!flag && this->moveX != 0 && Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->moveX) && !Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2((float)this->moveX, -3.f)))
    {
        this->ClimbHop();
    }
    if (Input::Jump->get_Pressed() && this->SwimJumpCheck())
    {
        this->Jump(true, true);
        return 0;
    }
    return 3;
}

void Player::Boost(System::SharedPtr<Booster> booster)
{
    this->StateMachine->set_State(4);
    this->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->boostTarget = booster->get_Center();
    this->boostRed = false;
    this->CurrentBooster = booster;
    this->LastBooster = booster;
}

void Player::RedBoost(System::SharedPtr<Booster> booster)
{
    this->StateMachine->set_State(4);
    this->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->boostTarget = booster->get_Center();
    this->boostRed = true;
    this->CurrentBooster = booster;
    this->LastBooster = booster;
}

void Player::BoostBegin()
{
    this->RefillDash();
    this->RefillStamina();
    if (this->get_Holding() != nullptr)
    {
        this->Drop();
    }
}

void Player::BoostEnd()
{
    Microsoft::Xna::Framework::Vector2 vector = Calc::Floor((this->boostTarget - Celeste::Actor::get_Collider()->get_Center()));
    Celeste::Actor::MoveToX(vector.X, static_cast<Collision>(nullptr));
    Celeste::Actor::MoveToY(vector.Y, static_cast<Collision>(nullptr));
}

int32_t Player::BoostUpdate()
{
    Microsoft::Xna::Framework::Vector2 value = Input::Aim->get_Value() * 3.f;
    Microsoft::Xna::Framework::Vector2 vector = Calc::Approach(Celeste::Actor::get_ExactPosition(), this->boostTarget - Celeste::Actor::get_Collider()->get_Center() + value, 80.f * Engine::get_DeltaTime());
    Celeste::Actor::MoveToX(vector.X, static_cast<Collision>(nullptr));
    Celeste::Actor::MoveToY(vector.Y, static_cast<Collision>(nullptr));
    if (!Input::get_DashPressed() && !Input::get_CrouchDashPressed())
    {
        return 4;
    }
    this->demoDashed = Input::get_CrouchDashPressed();
    Input::Dash->ConsumePress();
    Input::CrouchDash->ConsumeBuffer();
    if (this->boostRed)
    {
        return 5;
    }
    return 2;
}

System::SharedPtr<System::Collections::IEnumerator> Player::BoostCoroutine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    if (this->boostRed)
    {
        this->StateMachine->set_State(5);
    }
    else
    {
        this->StateMachine->set_State(2);
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Player::RedDashBegin()
{
    this->calledDashEvents = false;
    this->dashStartedOnGround = false;
    Celeste::Celeste::Freeze(0.05f);
    Dust::Burst(this->Position, Calc::Angle((-this->DashDir)), 8, nullptr);
    this->dashCooldownTimer = 0.2f;
    this->dashRefillCooldownTimer = 0.1f;
    this->set_StartedDashing(true);
    this->level->Displacement->AddBurst(Celeste::Actor::get_Center(), 0.5f, 0.f, 80.f, 0.666f, Ease::QuadOut, Ease::QuadOut);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    this->dashAttackTimer = 0.3f;
    this->gliderBoostTimer = 0.55f;
    this->DashDir = (this->Speed = Microsoft::Xna::Framework::Vector2::get_Zero());
    if (!this->onGround && this->get_CanUnDuck())
    {
        this->set_Ducking(false);
    }
    this->DashAssistInit();
}

void Player::RedDashEnd()
{
    this->CallDashEvents();
}

int32_t Player::RedDashUpdate()
{
    this->set_StartedDashing(false);
    bool flag = this->LastBooster != nullptr && this->LastBooster->Ch9HubTransition;
    this->gliderBoostTimer = 0.05f;
    if (this->get_CanDash())
    {
        return this->StartDash();
    }
    if (this->DashDir.Y == 0.f)
    {
        
        {
            auto entity_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<JumpThru> >())->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                System::SharedPtr<JumpThru> jumpThru = System::ExplicitCast<Celeste::JumpThru>(entity);
                if (Monocle::Entity::CollideCheck(jumpThru) && Celeste::Actor::get_Bottom() - jumpThru->get_Top() <= 6.f)
                {
                    Celeste::Actor::MoveVExact((int32_t)(jumpThru->get_Top() - Celeste::Actor::get_Bottom()), static_cast<Collision>(nullptr), nullptr);
                }
            }
        }
        if (this->get_CanUnDuck() && Input::Jump->get_Pressed() && this->jumpGraceTimer > 0.f && !flag)
        {
            this->SuperJump();
            return 0;
        }
    }
    if (!flag)
    {
        if (this->get_SuperWallJumpAngleCheck())
        {
            if (Input::Jump->get_Pressed() && this->get_CanUnDuck())
            {
                if (this->WallJumpCheck(1))
                {
                    this->SuperWallJump(-1);
                    return 0;
                }
                if (this->WallJumpCheck(-1))
                {
                    this->SuperWallJump(1);
                    return 0;
                }
            }
        }
        else if (Input::Jump->get_Pressed() && this->get_CanUnDuck())
        {
            if (this->WallJumpCheck(1))
            {
                if (this->Facing == Celeste::Facings::Right && Input::get_GrabCheck() && this->Stamina > 0.f && this->get_Holding() == nullptr && !ClimbBlocker::Check(Celeste::Actor::get_Scene(), System::MakeSharedPtr(this), this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * 3.f))
                {
                    this->ClimbJump();
                }
                else
                {
                    this->WallJump(-1);
                }
                return 0;
            }
            if (this->WallJumpCheck(-1))
            {
                if (this->Facing == Celeste::Facings::Left && Input::get_GrabCheck() && this->Stamina > 0.f && this->get_Holding() == nullptr && !ClimbBlocker::Check(Celeste::Actor::get_Scene(), System::MakeSharedPtr(this), this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * -3.f))
                {
                    this->ClimbJump();
                }
                else
                {
                    this->WallJump(1);
                }
                return 0;
            }
        }
    }
    return 5;
}

System::SharedPtr<System::Collections::IEnumerator> Player::RedDashCoroutine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    this->Speed = this->CorrectDashPrecision(this->lastAim) * 240.f;
    this->gliderBoostDir = (this->DashDir = this->lastAim);
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->DirectionalShake(this->DashDir, 0.2f);
    if (this->DashDir.X != 0.f)
    {
        this->Facing = (Facings)System::Math::Sign(this->DashDir.X);
    }
    this->CallDashEvents();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Player::HitSquashBegin()
{
    this->hitSquashNoMoveTimer = 0.1f;
}

int32_t Player::HitSquashUpdate()
{
    this->Speed.X = Calc::Approach(this->Speed.X, 0.f, 800.f * Engine::get_DeltaTime());
    this->Speed.Y = Calc::Approach(this->Speed.Y, 0.f, 800.f * Engine::get_DeltaTime());
    if (Input::Jump->get_Pressed())
    {
        if (this->onGround)
        {
            this->Jump(true, true);
        }
        else if (this->WallJumpCheck(1))
        {
            if (this->Facing == Celeste::Facings::Right && Input::get_GrabCheck() && this->Stamina > 0.f && this->get_Holding() == nullptr && !ClimbBlocker::Check(Celeste::Actor::get_Scene(), System::MakeSharedPtr(this), this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * 3.f))
            {
                this->ClimbJump();
            }
            else
            {
                this->WallJump(-1);
            }
        }
        else if (this->WallJumpCheck(-1))
        {
            if (this->Facing == Celeste::Facings::Left && Input::get_GrabCheck() && this->Stamina > 0.f && this->get_Holding() == nullptr && !ClimbBlocker::Check(Celeste::Actor::get_Scene(), System::MakeSharedPtr(this), this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * -3.f))
            {
                this->ClimbJump();
            }
            else
            {
                this->WallJump(1);
            }
        }
        else
        {
            Input::Jump->ConsumeBuffer();
        }
        return 0;
    }
    if (this->get_CanDash())
    {
        return this->StartDash();
    }
    if (Input::get_GrabCheck() && this->ClimbCheck((int32_t)this->Facing, 0))
    {
        return 1;
    }
    if (this->hitSquashNoMoveTimer > 0.f)
    {
        this->hitSquashNoMoveTimer -= Engine::get_DeltaTime();
        return 6;
    }
    return 0;
}

Microsoft::Xna::Framework::Vector2 Player::ExplodeLaunch(Microsoft::Xna::Framework::Vector2 from, bool snapUp /* = true*/, bool sidesOnly /* = false*/)
{
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    Celeste::Celeste::Freeze(0.1f);
    this->launchApproachX.reset();
    Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize((Celeste::Actor::get_Center() - from), -Microsoft::Xna::Framework::Vector2::get_UnitY());
    float num = Microsoft::Xna::Framework::Vector2::Dot(vector, Microsoft::Xna::Framework::Vector2::get_UnitY());
    if (snapUp && num <= -0.7f)
    {
        vector.X = 0.f;
        vector.Y = -1.f;
    }
    else if (num <= 0.65f && num >= -0.55f)
    {
        vector.Y = 0.f;
        vector.X = (float)System::Math::Sign(vector.X);
    }
    if (sidesOnly && vector.X != 0.f)
    {
        vector.Y = 0.f;
        vector.X = (float)System::Math::Sign(vector.X);
    }
    this->Speed = 280.f * vector;
    if (this->Speed.Y <= 50.f)
    {
        this->Speed.Y = System::Math::Min(-150.f, this->Speed.Y);
        this->AutoJump = true;
    }
    if (this->Speed.X != 0.f)
    {
        if (Input::MoveX->Value == System::Math::Sign(this->Speed.X))
        {
            this->explodeLaunchBoostTimer = 0.f;
            this->Speed.X = this->Speed.X * 1.2f;
        }
        else
        {
            this->explodeLaunchBoostTimer = 0.01f;
            this->explodeLaunchBoostSpeed = this->Speed.X * 1.2f;
        }
    }
    SlashFx::Burst(Celeste::Actor::get_Center(), Calc::Angle(this->Speed));
    if (!this->get_Inventory().NoRefills)
    {
        this->RefillDash();
    }
    this->RefillStamina();
    this->dashCooldownTimer = 0.2f;
    this->StateMachine->set_State(7);
    return vector;
}

void Player::FinalBossPushLaunch(int32_t dir)
{
    this->launchApproachX.reset();
    this->Speed.X = 0.9f * (float)dir * 280.f;
    this->Speed.Y = -150.f;
    this->AutoJump = true;
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    SlashFx::Burst(Celeste::Actor::get_Center(), Calc::Angle(this->Speed));
    this->RefillDash();
    this->RefillStamina();
    this->dashCooldownTimer = 0.28f;
    this->StateMachine->set_State(7);
}

void Player::BadelineBoostLaunch(float atX)
{
    this->launchApproachX = System::Nullable<float>(atX);
    this->Speed.X = 0.f;
    this->Speed.Y = -330.f;
    this->AutoJump = true;
    if (this->get_Holding() != nullptr)
    {
        this->Drop();
    }
    SlashFx::Burst(Celeste::Actor::get_Center(), Calc::Angle(this->Speed));
    this->RefillDash();
    this->RefillStamina();
    this->dashCooldownTimer = 0.2f;
    this->StateMachine->set_State(7);
}

void Player::LaunchBegin()
{
    this->launched = true;
}

int32_t Player::LaunchUpdate()
{
    if (this->launchApproachX != nullptr)
    {
        Celeste::Actor::MoveTowardsX(this->launchApproachX.get_Value(), 60.f * Engine::get_DeltaTime(), static_cast<Collision>(nullptr));
    }
    if (this->get_CanDash())
    {
        return this->StartDash();
    }
    if (Input::get_GrabCheck() && !this->get_IsTired() && !this->get_Ducking())
    {
        auto component_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<Holdable> >())->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            System::SharedPtr<Holdable> holdable = System::ExplicitCast<Celeste::Holdable>(component);
            if (holdable->Check(System::MakeSharedPtr(this)) && this->Pickup(holdable))
            {
                return 8;
            }
        }
    }
    if (this->Speed.Y < 0.f)
    {
        this->Speed.Y = Calc::Approach(this->Speed.Y, 160.f, 450.f * Engine::get_DeltaTime());
    }
    else
    {
        this->Speed.Y = Calc::Approach(this->Speed.Y, 160.f, 225.f * Engine::get_DeltaTime());
    }
    this->Speed.X = Calc::Approach(this->Speed.X, 0.f, 200.f * Engine::get_DeltaTime());
    if (this->Speed.Length() < 220.f)
    {
        return 0;
    }
    return 7;
}

void Player::SummitLaunch(float targetX)
{
    this->summitLaunchTargetX = targetX;
    this->StateMachine->set_State(10);
}

void Player::SummitLaunchBegin()
{
    this->wallBoostTimer = 0.f;
    this->Sprite->Play(u"launch", false, false);
    this->Speed = -Microsoft::Xna::Framework::Vector2::get_UnitY() * 240.f;
    this->summitLaunchParticleTimer = 0.4f;
}

int32_t Player::SummitLaunchUpdate()
{
    this->summitLaunchParticleTimer -= Engine::get_DeltaTime();
    if (this->summitLaunchParticleTimer > 0.f && Celeste::Actor::get_Scene()->OnInterval(0.03f))
    {
        this->level->ParticlesFG->Emit(BadelineBoost::P_Move, 1, Celeste::Actor::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 4.f);
    }
    this->Facing = Celeste::Facings::Right;
    Celeste::Actor::MoveTowardsX(this->summitLaunchTargetX, 20.f * Engine::get_DeltaTime(), static_cast<Collision>(nullptr));
    this->Speed = -Microsoft::Xna::Framework::Vector2::get_UnitY() * 240.f;
    if (this->level->OnInterval(0.2f))
    {
        this->level->Add(Engine::get_Pooler()->Create<System::SharedPtr<SpeedRing> >()->Init(Celeste::Actor::get_Center(), 1.5707964f, Microsoft::Xna::Framework::Color::get_White()));
    }
    System::SharedPtr<CrystalStaticSpinner> crystalStaticSpinner = Celeste::Actor::get_Scene()->CollideFirst<System::SharedPtr<CrystalStaticSpinner> >(Microsoft::Xna::Framework::Rectangle((int32_t)(Celeste::Actor::get_X() - 4.f), (int32_t)(Celeste::Actor::get_Y() - 40.f), 8, 12));
    if (crystalStaticSpinner != nullptr)
    {
        crystalStaticSpinner->Destroy(false);
        this->level->Shake(0.3f);
        Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Short);
        Celeste::Celeste::Freeze(0.01f);
    }
    return 10;
}

void Player::StopSummitLaunch()
{
    this->StateMachine->set_State(0);
    this->Speed.Y = -140.f;
    this->AutoJump = true;
    this->varJumpSpeed = this->Speed.Y;
}

System::SharedPtr<System::Collections::IEnumerator> Player::PickupCoroutine()
{
    this->Play(u"event:/char/madeline/crystaltheo_lift", nullptr, 0.f);
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Short);
    if (this->get_Holding() != nullptr && this->get_Holding()->SlowFall && ((this->gliderBoostTimer - 0.16f > 0.f && this->gliderBoostDir.Y < 0.f) || (this->Speed.Length() > 180.f && this->Speed.Y <= 0.f)))
    {
        Audio::Play(u"event:/new_content/game/10_farewell/glider_platform_dissipate", this->Position);
    }
    Microsoft::Xna::Framework::Vector2 oldSpeed = this->Speed;
    float varJump = this->varJumpTimer;
    this->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    Microsoft::Xna::Framework::Vector2 vector = this->get_Holding()->get_Entity()->Position - this->Position;
    Microsoft::Xna::Framework::Vector2 carryOffsetTarget = Player::CarryOffsetTarget;
    Microsoft::Xna::Framework::Vector2 control(vector.X + (float)(System::Math::Sign(vector.X) * 2), Player::CarryOffsetTarget.Y - 2.f);
    System::Details::LambdaCaptureHolder<SimpleCurve> _lch_curve(vector, carryOffsetTarget, control);
    SimpleCurve &curve = _lch_curve.GetCapture();
    this->carryOffset = vector;
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::CubeInOut, 0.16f, true);
    auto self = System::SharedPtr<Player>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_curve, &curve, self](System::SharedPtr<Tween> t) -> void
    {
        self->carryOffset = curve.GetPoint(t->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("curve", curve).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    Monocle::Entity::Add(tween);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return tween.Wait ();
    
    this->Speed = oldSpeed;
    this->Speed.Y = System::Math::Min(this->Speed.Y, 0.f);
    this->varJumpTimer = varJump;
    this->StateMachine->set_State(0);
    if (this->get_Holding() != nullptr && this->get_Holding()->SlowFall)
    {
        if (this->gliderBoostTimer > 0.f && this->gliderBoostDir.Y < 0.f)
        {
            Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Short);
            this->gliderBoostTimer = 0.f;
            this->Speed.Y = System::Math::Min(this->Speed.Y, -240.f * System::Math::Abs(this->gliderBoostDir.Y));
        }
        else if (this->Speed.Y < 0.f)
        {
            this->Speed.Y = System::Math::Min(this->Speed.Y, -105.f);
        }
        if (this->onGround && Input::MoveY == 1.f)
        {
            this->holdCannotDuck = true;
        }
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Player::DreamDashBegin()
{
    if (this->dreamSfxLoop == nullptr)
    {
        Monocle::Entity::Add(this->dreamSfxLoop = System::MakeObject<SoundSource>());
    }
    this->Speed = this->DashDir * 240.f;
    this->TreatNaive = true;
    Celeste::Actor::set_Depth(-12000);
    this->dreamDashCanEndTimer = 0.1f;
    this->Stamina = 110.f;
    this->dreamJump = false;
    this->Play(u"event:/char/madeline/dreamblock_enter", nullptr, 0.f);
    this->Loop(this->dreamSfxLoop, u"event:/char/madeline/dreamblock_travel");
}

void Player::DreamDashEnd()
{
    Celeste::Actor::set_Depth(0);
    if (!this->dreamJump)
    {
        this->AutoJump = true;
        this->AutoJumpTimer = 0.f;
    }
    if (!this->get_Inventory().NoRefills)
    {
        this->RefillDash();
    }
    this->RefillStamina();
    this->TreatNaive = false;
    if (this->dreamBlock != nullptr)
    {
        if (this->DashDir.X != 0.f)
        {
            this->jumpGraceTimer = 0.1f;
            this->dreamJump = true;
        }
        else
        {
            this->jumpGraceTimer = 0.f;
        }
        this->dreamBlock->OnPlayerExit(System::MakeSharedPtr(this));
        this->dreamBlock.reset();
    }
    this->Stop(this->dreamSfxLoop);
    this->Play(u"event:/char/madeline/dreamblock_exit", nullptr, 0.f);
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Short);
}

int32_t Player::DreamDashUpdate()
{
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    Celeste::Actor::NaiveMove(this->Speed * Engine::get_DeltaTime());
    if (this->dreamDashCanEndTimer > 0.f)
    {
        this->dreamDashCanEndTimer -= Engine::get_DeltaTime();
    }
    System::SharedPtr<DreamBlock> dreamBlock = Monocle::Entity::CollideFirst<System::SharedPtr<DreamBlock> >();
    if (dreamBlock == nullptr)
    {
        if (this->DreamDashedIntoSolid())
        {
            if (SaveData::Instance->Assists.Invincible)
            {
                this->Position = position;
                this->Speed *= -1.f;
                this->Play(u"event:/game/general/assist_dreamblockbounce", nullptr, 0.f);
            }
            else
            {
                this->Die(Microsoft::Xna::Framework::Vector2::get_Zero(), false, true);
            }
        }
        else if (this->dreamDashCanEndTimer <= 0.f)
        {
            Celeste::Celeste::Freeze(0.05f);
            if (Input::Jump->get_Pressed() && this->DashDir.X != 0.f)
            {
                this->dreamJump = true;
                this->Jump(true, true);
            }
            else if (this->DashDir.Y >= 0.f || this->DashDir.X != 0.f)
            {
                if (this->DashDir.X > 0.f && Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position - Microsoft::Xna::Framework::Vector2::get_UnitX() * 5.f))
                {
                    Celeste::Actor::MoveHExact(-5, static_cast<Collision>(nullptr), nullptr);
                }
                else if (this->DashDir.X < 0.f && Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * 5.f))
                {
                    Celeste::Actor::MoveHExact(5, static_cast<Collision>(nullptr), nullptr);
                }
                bool flag = this->ClimbCheck(-1, 0);
                bool flag2 = this->ClimbCheck(1, 0);
                if (Input::get_GrabCheck() && ((this->moveX == 1 && flag2) || (this->moveX == -1 && flag)))
                {
                    this->Facing = (Facings)this->moveX;
                    if (!SaveData::Instance->Assists.NoGrabbing)
                    {
                        return 1;
                    }
                    this->ClimbTrigger(this->moveX);
                    this->Speed.X = 0.f;
                }
            }
            return 0;
        }
    }
    else
    {
        this->dreamBlock = dreamBlock;
        if (Celeste::Actor::get_Scene()->OnInterval(0.1f))
        {
            this->CreateTrail();
        }
        if (this->level->OnInterval(0.04f))
        {
            System::SharedPtr<DisplacementRenderer::Burst> burst = this->level->Displacement->AddBurst(Celeste::Actor::get_Center(), 0.3f, 0.f, 40.f, 1.f, nullptr, nullptr);
            burst->WorldClipCollider = this->dreamBlock->get_Collider();
            burst->WorldClipPadding = 2;
        }
    }
    return 9;
}

bool Player::DreamDashedIntoSolid()
{
    if (Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >())
    {
        for (int32_t i = 1; i <= 5; i++)
        {
            for (int32_t j = -1; j <= 1; j += 2)
            {
                for (int32_t k = 1; k <= 5; k++)
                {
                    for (int32_t l = -1; l <= 1; l += 2)
                    {
                        Microsoft::Xna::Framework::Vector2 value((float)(i * j), (float)(k * l));
                        if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + value))
                        {
                            this->Position += value;
                            return false;
                        }
                    }
                }
            }
        }
        return true;
    }
    return false;
}

bool Player::StartStarFly()
{
    this->RefillStamina();
    if (this->StateMachine->get_State() == 18)
    {
        return false;
    }
    if (this->StateMachine->get_State() == 19)
    {
        this->starFlyTimer = 2.f;
        this->Sprite->Color = this->starFlyColor;
        Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    }
    else
    {
        this->StateMachine->set_State(19);
    }
    return true;
}

void Player::StarFlyBegin()
{
    this->Sprite->Play(u"startStarFly", false, false);
    this->starFlyTransforming = true;
    this->starFlyTimer = 2.f;
    this->starFlySpeedLerp = 0.f;
    this->jumpGraceTimer = 0.f;
    if (this->starFlyBloom == nullptr)
    {
        Monocle::Entity::Add(this->starFlyBloom = System::MakeObject<BloomPoint>(Microsoft::Xna::Framework::Vector2(0.f, -6.f), 0.f, 16.f));
    }
    this->starFlyBloom->Visible = true;
    this->starFlyBloom->Alpha = 0.f;
    Celeste::Actor::set_Collider(this->starFlyHitbox);
    this->hurtbox = this->starFlyHurtbox;
    if (this->starFlyLoopSfx == nullptr)
    {
        Monocle::Entity::Add(this->starFlyLoopSfx = System::MakeObject<SoundSource>());
        this->starFlyLoopSfx->DisposeOnTransition = false;
        Monocle::Entity::Add(this->starFlyWarningSfx = System::MakeObject<SoundSource>());
        this->starFlyWarningSfx->DisposeOnTransition = false;
    }
    this->starFlyLoopSfx->Play(u"event:/game/06_reflection/feather_state_loop", u"feather_speed", 1.f);
    this->starFlyWarningSfx->Stop(true);
}

void Player::StarFlyEnd()
{
    this->Play(u"event:/game/06_reflection/feather_state_end", nullptr, 0.f);
    this->starFlyWarningSfx->Stop(true);
    this->starFlyLoopSfx->Stop(true);
    this->Hair->DrawPlayerSpriteOutline = false;
    this->Sprite->Color = Microsoft::Xna::Framework::Color::get_White();
    this->level->Displacement->AddBurst(Celeste::Actor::get_Center(), 0.25f, 8.f, 32.f, 1.f, nullptr, nullptr);
    this->starFlyBloom->Visible = false;
    this->Sprite->HairCount = this->startHairCount;
    this->StarFlyReturnToNormalHitbox();
    if (this->StateMachine->get_State() != 2)
    {
        this->level->Particles->Emit(FlyFeather::P_Boost, 12, Celeste::Actor::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 4.f, Calc::Angle((-this->Speed)));
    }
}

void Player::StarFlyReturnToNormalHitbox()
{
    Celeste::Actor::set_Collider(this->normalHitbox);
    this->hurtbox = this->normalHurtbox;
    if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >())
    {
        return;
    }
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    System::setter_sub_wrap(this, &Actor::get_Y, &Actor::set_Y, this->normalHitbox->get_Bottom() - this->starFlyHitbox->get_Bottom());
    if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >())
    {
        return;
    }
    this->Position = position;
    this->set_Ducking(true);
    System::setter_sub_wrap(this, &Actor::get_Y, &Actor::set_Y, this->duckHitbox->get_Bottom() - this->starFlyHitbox->get_Bottom());
    if (Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >())
    {
        this->Position = position;
        throw System::Exception(u"Could not get out of solids when exiting Star Fly State!");
    }
}

System::SharedPtr<System::Collections::IEnumerator> Player::StarFlyCoroutine()
{
    while (this->Sprite->get_CurrentAnimationID() == u"startStarFly")
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    while (this->Speed != Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->Sprite->Color = this->starFlyColor;
    this->Sprite->HairCount = 7;
    this->Hair->DrawPlayerSpriteOutline = true;
    this->level->Displacement->AddBurst(Celeste::Actor::get_Center(), 0.25f, 8.f, 32.f, 1.f, nullptr, nullptr);
    this->starFlyTransforming = false;
    this->starFlyTimer = 2.f;
    this->RefillDash();
    this->RefillStamina();
    Microsoft::Xna::Framework::Vector2 vector = Input::Feather->get_Value();
    if (vector == Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        vector = Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->Facing;
    }
    this->Speed = vector * 250.f;
    this->starFlyLastDir = vector;
    this->level->Particles->Emit(FlyFeather::P_Boost, 12, Celeste::Actor::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 4.f, Calc::Angle((-vector)));
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    this->level->DirectionalShake(this->starFlyLastDir, 0.3f);
    while (this->starFlyTimer > 0.5f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->starFlyWarningSfx->Play(u"event:/game/06_reflection/feather_state_warning", nullptr, 0.f);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

int32_t Player::StarFlyUpdate()
{
    this->starFlyBloom->Alpha = Calc::Approach(this->starFlyBloom->Alpha, 0.7f, Engine::get_DeltaTime() * 2.f);
    Input::Rumble(Celeste::RumbleStrength::Climb, Celeste::RumbleLength::Short);
    if (this->starFlyTransforming)
    {
        this->Speed = Calc::Approach(this->Speed, Microsoft::Xna::Framework::Vector2::get_Zero(), 1000.f * Engine::get_DeltaTime());
    }
    else
    {
        Microsoft::Xna::Framework::Vector2 value = Input::Feather->get_Value();
        bool flag = false;
        if (value == Microsoft::Xna::Framework::Vector2::get_Zero())
        {
            flag = true;
            value = this->starFlyLastDir;
        }
        Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize(this->Speed, Microsoft::Xna::Framework::Vector2::get_Zero());
        if (vector == Microsoft::Xna::Framework::Vector2::get_Zero())
        {
            vector = value;
        }
        else
        {
            vector = Calc::RotateTowards(vector, Calc::Angle(value), 5.5850534f * Engine::get_DeltaTime());
        }
        this->starFlyLastDir = vector;
        float target;
        if (flag)
        {
            this->starFlySpeedLerp = 0.f;
            target = 91.f;
        }
        else if (vector != Microsoft::Xna::Framework::Vector2::get_Zero() && Microsoft::Xna::Framework::Vector2::Dot(vector, value) >= 0.45f)
        {
            this->starFlySpeedLerp = Calc::Approach(this->starFlySpeedLerp, 1.f, Engine::get_DeltaTime() / 1.f);
            target = Microsoft::Xna::Framework::MathHelper::Lerp(140.f, 190.f, this->starFlySpeedLerp);
        }
        else
        {
            this->starFlySpeedLerp = 0.f;
            target = 140.f;
        }
        this->starFlyLoopSfx->Param(u"feather_speed", (float)(flag ? 0 : 1));
        float num = this->Speed.Length();
        num = Calc::Approach(num, target, 1000.f * Engine::get_DeltaTime());
        this->Speed = vector * num;
        if (this->level->OnInterval(0.02f))
        {
            this->level->Particles->Emit(FlyFeather::P_Flying, 1, Celeste::Actor::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 2.f, Calc::Angle((-this->Speed)));
        }
        if (Input::Jump->get_Pressed())
        {
            if (Celeste::Actor::OnGround(3))
            {
                this->Jump(true, true);
                return 0;
            }
            if (this->WallJumpCheck(-1))
            {
                this->WallJump(1);
                return 0;
            }
            if (this->WallJumpCheck(1))
            {
                this->WallJump(-1);
                return 0;
            }
        }
        if (Input::get_GrabCheck())
        {
            bool flag2 = false;
            int32_t dir = 0;
            if (Input::MoveX->Value != -1 && this->ClimbCheck(1, 0))
            {
                this->Facing = Celeste::Facings::Right;
                dir = 1;
                flag2 = true;
            }
            else if (Input::MoveX->Value != 1 && this->ClimbCheck(-1, 0))
            {
                this->Facing = Celeste::Facings::Left;
                dir = -1;
                flag2 = true;
            }
            if (flag2)
            {
                if (SaveData::Instance->Assists.NoGrabbing)
                {
                    this->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
                    this->ClimbTrigger(dir);
                    return 0;
                }
                return 1;
            }
        }
        if (this->get_CanDash())
        {
            return this->StartDash();
        }
        this->starFlyTimer -= Engine::get_DeltaTime();
        if (this->starFlyTimer <= 0.f)
        {
            if (Input::MoveY->Value == -1)
            {
                this->Speed.Y = -100.f;
            }
            if (Input::MoveY->Value < 1)
            {
                this->varJumpSpeed = this->Speed.Y;
                this->AutoJump = true;
                this->AutoJumpTimer = 0.f;
                this->varJumpTimer = 0.2f;
            }
            if (this->Speed.Y > 0.f)
            {
                this->Speed.Y = 0.f;
            }
            if (System::Math::Abs(this->Speed.X) > 140.f)
            {
                this->Speed.X = 140.f * (float)System::Math::Sign(this->Speed.X);
            }
            Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
            return 0;
        }
        if (this->starFlyTimer < 0.5f && Celeste::Actor::get_Scene()->OnInterval(0.05f))
        {
            if (this->Sprite->Color == this->starFlyColor)
            {
                this->Sprite->Color = Player::NormalHairColor;
            }
            else
            {
                this->Sprite->Color = this->starFlyColor;
            }
        }
    }
    return 19;
}

bool Player::DoFlingBird(System::SharedPtr<FlingBird> bird)
{
    if (!this->get_Dead() && this->StateMachine->get_State() != 24)
    {
        this->flingBird = bird;
        this->StateMachine->set_State(24);
        if (this->get_Holding() != nullptr)
        {
            this->Drop();
        }
        return true;
    }
    return false;
}

void Player::FinishFlingBird()
{
    this->StateMachine->set_State(0);
    this->AutoJump = true;
    this->forceMoveX = 1;
    this->forceMoveXTimer = 0.2f;
    this->Speed = FlingBird::FlingSpeed;
    this->varJumpTimer = 0.2f;
    this->varJumpSpeed = this->Speed.Y;
    this->launched = true;
}

void Player::FlingBirdBegin()
{
    this->RefillDash();
    this->RefillStamina();
}

void Player::FlingBirdEnd()
{
}

int32_t Player::FlingBirdUpdate()
{
    Celeste::Actor::MoveTowardsX(this->flingBird->get_X(), 250.f * Engine::get_DeltaTime(), static_cast<Collision>(nullptr));
    Celeste::Actor::MoveTowardsY(this->flingBird->get_Y() + 8.f + Celeste::Actor::get_Collider()->get_Height(), 250.f * Engine::get_DeltaTime(), static_cast<Collision>(nullptr));
    return 24;
}

System::SharedPtr<System::Collections::IEnumerator> Player::FlingBirdCoroutine()
{
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Player::StartCassetteFly(Microsoft::Xna::Framework::Vector2 targetPosition, Microsoft::Xna::Framework::Vector2 control)
{
    this->StateMachine->set_State(21);
    this->cassetteFlyCurve = SimpleCurve(this->Position, targetPosition, control);
    this->cassetteFlyLerp = 0.f;
    this->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    if (this->get_Holding() != nullptr)
    {
        this->Drop();
    }
}

void Player::CassetteFlyBegin()
{
    this->Sprite->Play(u"bubble", false, false);
    System::setter_add_wrap(this->Sprite.GetPointer(), &GraphicsComponent::get_Y, &GraphicsComponent::set_Y, 5.f);
}

void Player::CassetteFlyEnd()
{
}

int32_t Player::CassetteFlyUpdate()
{
    return 21;
}

System::SharedPtr<System::Collections::IEnumerator> Player::CassetteFlyCoroutine()
{
    this->level->CanRetry = false;
    this->level->FormationBackdrop->Display = true;
    this->level->FormationBackdrop->Alpha = 0.5f;
    this->Sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * 1.25f;
    Celeste::Actor::set_Depth(-2000000);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    while (this->cassetteFlyLerp < 1.f)
    {
        if (this->level->OnInterval(0.03f))
        {
            this->level->Particles->Emit(Player::P_CassetteFly, 2, Celeste::Actor::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 4.f);
        }
        this->cassetteFlyLerp = Calc::Approach(this->cassetteFlyLerp, 1.f, 1.6f * Engine::get_DeltaTime());
        this->Position = this->cassetteFlyCurve.GetPoint(Ease::SineInOut(this->cassetteFlyLerp));
        this->level->Camera->Position = this->get_CameraTarget();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Position = this->cassetteFlyCurve.End;
    this->Sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * 1.25f;
    System::setter_sub_wrap(this->Sprite.GetPointer(), &GraphicsComponent::get_Y, &GraphicsComponent::set_Y, 5.f);
    this->Sprite->Play(u"fallFast", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->level->CanRetry = true;
    this->level->FormationBackdrop->Display = false;
    this->level->FormationBackdrop->Alpha = 0.5f;
    this->StateMachine->set_State(0);
    Celeste::Actor::set_Depth(0);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Player::StartAttract(Microsoft::Xna::Framework::Vector2 attractTo)
{
    this->attractTo = Calc::Round(attractTo);
    this->StateMachine->set_State(22);
}

void Player::AttractBegin()
{
    this->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
}

void Player::AttractEnd()
{
}

int32_t Player::AttractUpdate()
{
    if (Microsoft::Xna::Framework::Vector2::Distance(this->attractTo, Celeste::Actor::get_ExactPosition()) <= 1.5f)
    {
        this->Position = this->attractTo;
        Celeste::Actor::ZeroRemainderX();
        Celeste::Actor::ZeroRemainderY();
    }
    else
    {
        Microsoft::Xna::Framework::Vector2 vector = Calc::Approach(Celeste::Actor::get_ExactPosition(), this->attractTo, 200.f * Engine::get_DeltaTime());
        Celeste::Actor::MoveToX(vector.X, static_cast<Collision>(nullptr));
        Celeste::Actor::MoveToY(vector.Y, static_cast<Collision>(nullptr));
    }
    return 22;
}

void Player::DummyBegin()
{
    this->DummyMoving = false;
    this->DummyGravity = true;
    this->DummyAutoAnimate = true;
}

int32_t Player::DummyUpdate()
{
    if (this->get_CanUnDuck())
    {
        this->set_Ducking(false);
    }
    if (!this->onGround && this->DummyGravity)
    {
        float num = (System::Math::Abs(this->Speed.Y) < 40.f && (Input::Jump->get_Check() || this->AutoJump)) ? 0.5f : 1.f;
        if (this->level->InSpace)
        {
            num *= 0.6f;
        }
        this->Speed.Y = Calc::Approach(this->Speed.Y, 160.f, 900.f * num * Engine::get_DeltaTime());
    }
    if (this->varJumpTimer > 0.f)
    {
        if (this->AutoJump || Input::Jump->get_Check())
        {
            this->Speed.Y = System::Math::Min(this->Speed.Y, this->varJumpSpeed);
        }
        else
        {
            this->varJumpTimer = 0.f;
        }
    }
    if (!this->DummyMoving)
    {
        if (System::Math::Abs(this->Speed.X) > 90.f && this->DummyMaxspeed)
        {
            this->Speed.X = Calc::Approach(this->Speed.X, 90.f * (float)System::Math::Sign(this->Speed.X), 2500.f * Engine::get_DeltaTime());
        }
        if (this->DummyFriction)
        {
            this->Speed.X = Calc::Approach(this->Speed.X, 0.f, 1000.f * Engine::get_DeltaTime());
        }
    }
    if (this->DummyAutoAnimate)
    {
        if (this->onGround)
        {
            if (this->Speed.X == 0.f)
            {
                this->Sprite->Play(u"idle", false, false);
            }
            else
            {
                this->Sprite->Play(u"walk", false, false);
            }
        }
        else if (this->Speed.Y < 0.f)
        {
            this->Sprite->Play(u"jumpSlow", false, false);
        }
        else
        {
            this->Sprite->Play(u"fallSlow", false, false);
        }
    }
    return 11;
}

System::SharedPtr<System::Collections::IEnumerator> Player::DummyWalkTo(float x, bool walkBackwards /* = false*/, float speedMultiplier /* = 1.f*/, bool keepWalkingIntoWalls /* = false*/)
{
    this->StateMachine->set_State(11);
    if (System::Math::Abs(Celeste::Actor::get_X() - x) > 4.f && !this->get_Dead())
    {
        this->DummyMoving = true;
        if (walkBackwards)
        {
            this->Sprite->Rate = -1.f;
            this->Facing = (Facings)System::Math::Sign(Celeste::Actor::get_X() - x);
        }
        else
        {
            this->Facing = (Facings)System::Math::Sign(x - Celeste::Actor::get_X());
        }
        while (System::Math::Abs(x - Celeste::Actor::get_X()) > 4.f && Celeste::Actor::get_Scene() != nullptr && (keepWalkingIntoWalls || !Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)System::Math::Sign(x - Celeste::Actor::get_X()))))
        {
            this->Speed.X = Calc::Approach(this->Speed.X, (float)System::Math::Sign(x - Celeste::Actor::get_X()) * 64.f * speedMultiplier, 1000.f * Engine::get_DeltaTime());
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        this->Sprite->Rate = 1.f;
        this->Sprite->Play(u"idle", false, false);
        this->DummyMoving = false;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Player::DummyWalkToExact(int32_t x, bool walkBackwards /* = false*/, float speedMultiplier /* = 1.f*/, bool cancelOnFall /* = false*/)
{
    this->StateMachine->set_State(11);
    if (Celeste::Actor::get_X() != (float)x)
    {
        this->DummyMoving = true;
        if (walkBackwards)
        {
            this->Sprite->Rate = -1.f;
            this->Facing = (Facings)System::Math::Sign(Celeste::Actor::get_X() - (float)x);
        }
        else
        {
            this->Facing = (Facings)System::Math::Sign((float)x - Celeste::Actor::get_X());
        }
        int32_t last = System::Math::Sign(Celeste::Actor::get_X() - (float)x);
        while (!this->get_Dead() && Celeste::Actor::get_X() != (float)x && !Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2((float)this->Facing, 0.f)) && (!cancelOnFall || Celeste::Actor::OnGround(1)))
        {
            this->Speed.X = Calc::Approach(this->Speed.X, (float)System::Math::Sign((float)x - Celeste::Actor::get_X()) * 64.f * speedMultiplier, 1000.f * Engine::get_DeltaTime());
            int32_t num = System::Math::Sign(Celeste::Actor::get_X() - (float)x);
            if (num != last)
            {
                Celeste::Actor::set_X((float)x);
                break;
            }
            last = num;
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        this->Speed.X = 0.f;
        this->Sprite->Rate = 1.f;
        this->Sprite->Play(u"idle", false, false);
        this->DummyMoving = false;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Player::DummyRunTo(float x, bool fastAnim /* = false*/)
{
    this->StateMachine->set_State(11);
    if (System::Math::Abs(Celeste::Actor::get_X() - x) > 4.f)
    {
        this->DummyMoving = true;
        if (fastAnim)
        {
            this->Sprite->Play(u"runFast", false, false);
        }
        else if (!this->Sprite->get_LastAnimationID().StartsWith(u"run"))
        {
            this->Sprite->Play(u"runSlow", false, false);
        }
        this->Facing = (Facings)System::Math::Sign(x - Celeste::Actor::get_X());
        while (System::Math::Abs(Celeste::Actor::get_X() - x) > 4.f)
        {
            this->Speed.X = Calc::Approach(this->Speed.X, (float)System::Math::Sign(x - Celeste::Actor::get_X()) * 90.f, 1000.f * Engine::get_DeltaTime());
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        this->Sprite->Play(u"idle", false, false);
        this->DummyMoving = false;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

int32_t Player::FrozenUpdate()
{
    return 17;
}

int32_t Player::TempleFallUpdate()
{
    this->Facing = Celeste::Facings::Right;
    if (!this->onGround)
    {
        int32_t num = this->level->get_Bounds().get_Left() + 160;
        int32_t num2;
        if (System::Math::Abs((float)num - Celeste::Actor::get_X()) > 4.f)
        {
            num2 = System::Math::Sign((float)num - Celeste::Actor::get_X());
        }
        else
        {
            num2 = 0;
        }
        this->Speed.X = Calc::Approach(this->Speed.X, 54.000004f * (float)num2, 325.f * Engine::get_DeltaTime());
    }
    if (!this->onGround && this->DummyGravity)
    {
        this->Speed.Y = Calc::Approach(this->Speed.Y, 320.f, 225.f * Engine::get_DeltaTime());
    }
    return 20;
}

System::SharedPtr<System::Collections::IEnumerator> Player::TempleFallCoroutine()
{
    this->Sprite->Play(u"fallFast", false, false);
    while (!this->onGround)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Play(u"event:/char/madeline/mirrortemple_big_landing", nullptr, 0.f);
    if (this->Dashes <= 1)
    {
        this->Sprite->Play(u"fallPose", false, false);
    }
    else
    {
        this->Sprite->Play(u"idle", false, false);
    }
    this->Sprite->Scale.Y = 0.7f;
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    this->level->DirectionalShake(Microsoft::Xna::Framework::Vector2(0.f, 1.f), 0.5f);
    this->Speed.X = 0.f;
    this->level->Particles->Emit(Player::P_SummitLandA, 12, Celeste::Actor::get_BottomCenter(), Microsoft::Xna::Framework::Vector2::get_UnitX() * 3.f, -1.5707964f);
    this->level->Particles->Emit(Player::P_SummitLandB, 8, Celeste::Actor::get_BottomCenter() - Microsoft::Xna::Framework::Vector2::get_UnitX() * 2.f, Microsoft::Xna::Framework::Vector2::get_UnitX() * 2.f, 3.403392f);
    this->level->Particles->Emit(Player::P_SummitLandB, 8, Celeste::Actor::get_BottomCenter() + Microsoft::Xna::Framework::Vector2::get_UnitX() * 2.f, Microsoft::Xna::Framework::Vector2::get_UnitX() * 2.f, -0.2617994f);
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->StateMachine->set_State(0);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Player::ReflectionFallBegin()
{
    this->IgnoreJumpThrus = true;
}

void Player::ReflectionFallEnd()
{
    FallEffects::Show(false);
    this->IgnoreJumpThrus = false;
}

int32_t Player::ReflectionFallUpdate()
{
    this->Facing = Celeste::Facings::Right;
    if (Celeste::Actor::get_Scene()->OnInterval(0.05f))
    {
        this->wasDashB = true;
        this->CreateTrail();
    }
    if (Monocle::Entity::CollideCheck<System::SharedPtr<Water> >())
    {
        this->Speed.Y = Calc::Approach(this->Speed.Y, -20.f, 400.f * Engine::get_DeltaTime());
    }
    else
    {
        this->Speed.Y = Calc::Approach(this->Speed.Y, 320.f, 225.f * Engine::get_DeltaTime());
    }
    
    {
        auto entity_enumerator = (Celeste::Actor::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<FlyFeather> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            entity->RemoveSelf();
        }
    }
    System::SharedPtr<CrystalStaticSpinner> crystalStaticSpinner = Celeste::Actor::get_Scene()->CollideFirst<System::SharedPtr<CrystalStaticSpinner> >(Microsoft::Xna::Framework::Rectangle((int32_t)(Celeste::Actor::get_X() - 6.f), (int32_t)(Celeste::Actor::get_Y() - 6.f), 12, 12));
    if (crystalStaticSpinner != nullptr)
    {
        crystalStaticSpinner->Destroy(false);
        this->level->Shake(0.3f);
        Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
        Celeste::Celeste::Freeze(0.01f);
    }
    return 18;
}

System::SharedPtr<System::Collections::IEnumerator> Player::ReflectionFallCoroutine()
{
    this->Sprite->Play(u"bigFall", false, false);
    this->level->StartCutscene(System::Action<System::SharedPtr<Level>>(std::bind(&Celeste::Player::OnReflectionFallSkip, System::WeakPtr<Player>(this), std::placeholders::_1)), true, false, true);
    for (float t = 0.f; t < 2.f; t += Engine::get_DeltaTime())
    {
        this->Speed.Y = 0.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    FallEffects::Show(true);
    this->Speed.Y = 320.f;
    while (!Monocle::Entity::CollideCheck<System::SharedPtr<Water> >())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    FallEffects::Show(false);
    this->Sprite->Play(u"bigFallRecover", false, false);
    this->level->Session->Audio->Music->Event = u"event:/music/lvl6/main";
    this->level->Session->Audio->Apply(false);
    this->level->EndCutscene();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.2f;
    
    this->StateMachine->set_State(0);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Player::OnReflectionFallSkip(System::SharedPtr<Level> level)
{
    System::Details::LambdaCaptureHolder<System::SharedPtr<Level>> _lch_level = level;
    System::SharedPtr<Level>& _level = _lch_level.GetCapture();
    auto self = System::SharedPtr<Player>(this);
    level->OnEndOfFrame.connect(static_cast<std::function<void()>>([_lch_level, &_level, self]() -> void
    {
        _level->Remove(self);
        _level->UnloadLevel();
        _level->Session->Level = u"00";
        _level->Session->RespawnPoint = System::Nullable<Microsoft::Xna::Framework::Vector2>(_level->GetSpawnPoint(Microsoft::Xna::Framework::Vector2((float)_level->get_Bounds().get_Left(), (float)_level->get_Bounds().get_Bottom())));
        _level->LoadLevel(Celeste::Player::IntroTypes::None, false);
        FallEffects::Show(false);
        _level->Session->Audio->Music->Event = u"event:/music/lvl6/main";
        _level->Session->Audio->Apply(false);
    }));
}

System::SharedPtr<System::Collections::IEnumerator> Player::IntroWalkCoroutine()
{
    Microsoft::Xna::Framework::Vector2 start = this->Position;
    if (this->IntroWalkDirection == Celeste::Facings::Right)
    {
        Celeste::Actor::set_X((float)(this->level->get_Bounds().get_Left() - 16));
        this->Facing = Celeste::Facings::Right;
    }
    else
    {
        Celeste::Actor::set_X((float)(this->level->get_Bounds().get_Right() + 16));
        this->Facing = Celeste::Facings::Left;
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    this->Sprite->Play(u"runSlow", false, false);
    while (System::Math::Abs(Celeste::Actor::get_X() - start.X) > 2.f && !Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2((float)this->Facing, 0.f)))
    {
        Celeste::Actor::MoveTowardsX(start.X, 64.f * Engine::get_DeltaTime(), static_cast<Collision>(nullptr));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Position = start;
    this->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->StateMachine->set_State(0);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Player::IntroJumpCoroutine()
{
    Microsoft::Xna::Framework::Vector2 start = this->Position;
    bool wasSummitJump = this->StateMachine->get_PreviousState() == 10;
    Celeste::Actor::set_Depth(-1000000);
    this->Facing = Celeste::Facings::Right;
    if (!wasSummitJump)
    {
        Celeste::Actor::set_Y((float)(this->level->get_Bounds().get_Bottom() + 16));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.5f;
        
    }
    else
    {
        start.Y = (float)(this->level->get_Bounds().get_Bottom() - 24);
        Celeste::Actor::MoveToX((float)((int32_t)System::Math::Round((double)(Celeste::Actor::get_X() / 8.f)) * 8), static_cast<Collision>(nullptr));
    }
    if (!wasSummitJump)
    {
        this->Sprite->Play(u"jumpSlow", false, false);
    }
    while (Celeste::Actor::get_Y() > start.Y - 8.f)
    {
        System::setter_add_wrap(this, &Actor::get_Y, &Actor::set_Y, -120.f * Engine::get_DeltaTime());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Celeste::Actor::set_Y((float)System::Math::Round((double)Celeste::Actor::get_Y()));
    this->Speed.Y = -100.f;
    while (this->Speed.Y < 0.f)
    {
        this->Speed.Y = this->Speed.Y + Engine::get_DeltaTime() * 800.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Speed.Y = 0.f;
    if (wasSummitJump)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.2f;
        
        this->Play(u"event:/char/madeline/summit_areastart", nullptr, 0.f);
        this->Sprite->Play(u"launchRecover", false, false);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.1f;
        
    }
    else
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.1f;
        
    }
    if (!wasSummitJump)
    {
        this->Sprite->Play(u"fallSlow", false, false);
    }
    while (!this->onGround)
    {
        this->Speed.Y = this->Speed.Y + Engine::get_DeltaTime() * 800.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    if (this->StateMachine->get_PreviousState() != 10)
    {
        this->Position = start;
    }
    Celeste::Actor::set_Depth(0);
    this->level->DirectionalShake(Microsoft::Xna::Framework::Vector2::get_UnitY(), 0.3f);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    if (wasSummitJump)
    {
        this->level->Particles->Emit(Player::P_SummitLandA, 12, Celeste::Actor::get_BottomCenter(), Microsoft::Xna::Framework::Vector2::get_UnitX() * 3.f, -1.5707964f);
        this->level->Particles->Emit(Player::P_SummitLandB, 8, Celeste::Actor::get_BottomCenter() - Microsoft::Xna::Framework::Vector2::get_UnitX() * 2.f, Microsoft::Xna::Framework::Vector2::get_UnitX() * 2.f, 3.403392f);
        this->level->Particles->Emit(Player::P_SummitLandB, 8, Celeste::Actor::get_BottomCenter() + Microsoft::Xna::Framework::Vector2::get_UnitX() * 2.f, Microsoft::Xna::Framework::Vector2::get_UnitX() * 2.f, -0.2617994f);
        this->level->ParticlesBG->Emit(Player::P_SummitLandC, 30, Celeste::Actor::get_BottomCenter(), Microsoft::Xna::Framework::Vector2::get_UnitX() * 5.f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.35f;
        
        for (int32_t i = 0; i < this->Hair->Nodes->get_Count(); i++)
        {
            this->Hair->Nodes->idx_set(i, Microsoft::Xna::Framework::Vector2(0.f, (float)(2 + i)));
        }
    }
    this->StateMachine->set_State(0);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Player::IntroMoonJumpCoroutine()
{
    Microsoft::Xna::Framework::Vector2 start = this->Position;
    this->Facing = Celeste::Facings::Right;
    this->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->Visible = false;
    Celeste::Actor::set_Y((float)(this->level->get_Bounds().get_Bottom() + 16));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.MoonLanding (start);
    
    this->StateMachine->set_State(0);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Player::MoonLanding(Microsoft::Xna::Framework::Vector2 groundPosition)
{
    Celeste::Actor::set_Depth(-1000000);
    this->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->Visible = true;
    this->Sprite->Play(u"jumpSlow", false, false);
    while (Celeste::Actor::get_Y() > groundPosition.Y - 8.f)
    {
        Celeste::Actor::MoveV(-200.f * Engine::get_DeltaTime(), static_cast<Collision>(nullptr), nullptr);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Speed.Y = -200.f;
    while (this->Speed.Y < 0.f)
    {
        this->Speed.Y = this->Speed.Y + Engine::get_DeltaTime() * 400.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Speed.Y = 0.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->Sprite->Play(u"fallSlow", false, false);
    float s = 100.f;
    while (!Celeste::Actor::OnGround(1))
    {
        this->Speed.Y = this->Speed.Y + Engine::get_DeltaTime() * s;
        s = Calc::Approach(s, 2.f, Engine::get_DeltaTime() * 50.f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Celeste::Actor::set_Depth(0);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Player::IntroWakeUpCoroutine()
{
    this->Sprite->Play(u"asleep", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Sprite.PlayRoutine ("wakeUp", false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->StateMachine->set_State(0);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Player::_anonymous_method_3(System::SharedPtr<Player> self, System::SharedPtr<Monocle::Tween> t)
{
    if (this->StateMachine->get_State() == 14)
    {
        this->StateMachine->set_State(0);
        this->Sprite->Scale = Microsoft::Xna::Framework::Vector2(1.5f, 0.5f);
    }
}

void Player::IntroRespawnBegin()
{
    this->Play(u"event:/char/madeline/revive", nullptr, 0.f);
    Celeste::Actor::set_Depth(-1000000);
    this->introEase = 1.f;
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_from = this->Position;
    Microsoft::Xna::Framework::Vector2 &from = _lch_from.GetCapture();
    from.X = Microsoft::Xna::Framework::MathHelper::Clamp(from.X, (float)this->level->get_Bounds().get_Left() + 40.f, (float)this->level->get_Bounds().get_Right() - 40.f);
    from.Y = Microsoft::Xna::Framework::MathHelper::Clamp(from.Y, (float)this->level->get_Bounds().get_Top() + 40.f, (float)this->level->get_Bounds().get_Bottom() - 40.f);
    this->deadOffset = from;
    from -= this->Position;
    this->respawnTween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, static_cast<Ease::Easer>(nullptr), 0.6f, true);
    auto self = System::SharedPtr<Player>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    this->respawnTween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_from, &from, self](System::SharedPtr<Tween> t) -> void
    {
        self->deadOffset = Microsoft::Xna::Framework::Vector2::Lerp(from, Microsoft::Xna::Framework::Vector2::get_Zero(), t->get_Eased());
        self->introEase = 1.f - t->get_Eased();
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("from", from).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    this->respawnTween->OnComplete = std::bind(&Player::_anonymous_method_3, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::Add(this->respawnTween);
}

void Player::IntroRespawnEnd()
{
    Celeste::Actor::set_Depth(0);
    this->deadOffset = Microsoft::Xna::Framework::Vector2::get_Zero();
    Monocle::Entity::Remove(this->respawnTween);
    this->respawnTween.reset();
}

System::SharedPtr<System::Collections::IEnumerator> Player::IntroThinkForABitCoroutine()
{
    (System::AsCast<Celeste::Level>(Celeste::Actor::get_Scene()))->Camera->X += 8.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->Sprite->Play(u"walk", false, false);
    float target = Celeste::Actor::get_X() + 8.f;
    while (Celeste::Actor::get_X() < target)
    {
        Celeste::Actor::MoveH(32.f * Engine::get_DeltaTime(), static_cast<Collision>(nullptr), nullptr);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    this->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    this->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->StateMachine->set_State(0);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Player::BirdDashTutorialBegin()
{
    this->DashBegin();
    this->Play(u"event:/char/madeline/dash_red_right", nullptr, 0.f);
    this->Sprite->Play(u"dash", false, false);
}

int32_t Player::BirdDashTutorialUpdate()
{
    return 16;
}

System::SharedPtr<System::Collections::IEnumerator> Player::BirdDashTutorialCoroutine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    this->CreateTrail();
    Monocle::Entity::Add(Alarm::Create(Monocle::Alarm::AlarmMode::Oneshot, static_cast<System::Action<>>(System::Delegate<void()>(&Player::CreateTrail, this)), 0.08f, true));
    Monocle::Entity::Add(Alarm::Create(Monocle::Alarm::AlarmMode::Oneshot, static_cast<System::Action<>>(System::Delegate<void()>(&Player::CreateTrail, this)), 0.15f, true));
    Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize(Microsoft::Xna::Framework::Vector2(1.f, -1.f));
    this->Facing = Celeste::Facings::Right;
    this->Speed = vector * 240.f;
    this->DashDir = vector;
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->DirectionalShake(this->DashDir, 0.2f);
    SlashFx::Burst(Celeste::Actor::get_Center(), Calc::Angle(this->DashDir));
    for (float time = 0.f; time < 0.15f; time += Engine::get_DeltaTime())
    {
        if (this->Speed != Microsoft::Xna::Framework::Vector2::get_Zero() && this->level->OnInterval(0.02f))
        {
            this->level->ParticlesFG->Emit(Player::P_DashA, Celeste::Actor::get_Center() + Calc::Range(Calc::Random, Microsoft::Xna::Framework::Vector2::get_One() * -2.f, Microsoft::Xna::Framework::Vector2::get_One() * 2.f), Calc::Angle(this->DashDir));
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->AutoJump = true;
    this->AutoJumpTimer = 0.f;
    if (this->DashDir.Y <= 0.f)
    {
        this->Speed = this->DashDir * 160.f;
    }
    if (this->Speed.Y < 0.f)
    {
        this->Speed.Y = this->Speed.Y * 0.75f;
    }
    this->Sprite->Play(u"fallFast", false, false);
    bool climbing = false;
    while (!Celeste::Actor::OnGround(1) && !climbing)
    {
        this->Speed.Y = Calc::Approach(this->Speed.Y, 160.f, 900.f * Engine::get_DeltaTime());
        if (Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2(1.f, 0.f)))
        {
            climbing = true;
        }
        if (Celeste::Actor::get_Top() > (float)this->level->get_Bounds().get_Bottom())
        {
            this->level->CancelCutscene();
            this->Die(Microsoft::Xna::Framework::Vector2::get_Zero(), false, true);
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    if (climbing)
    {
        this->Sprite->Play(u"wallslide", false, false);
        Dust::Burst(this->Position + Microsoft::Xna::Framework::Vector2(4.f, -6.f), Calc::Angle(Microsoft::Xna::Framework::Vector2(-4.f, 0.f)), 1, nullptr);
        this->Speed.Y = 0.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.2f;
        
        this->Sprite->Play(u"climbUp", false, false);
        while (Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2(1.f, 0.f)))
        {
            System::setter_add_wrap(this, &Actor::get_Y, &Actor::set_Y, -45.f * Engine::get_DeltaTime());
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        Celeste::Actor::set_Y((float)System::Math::Round((double)Celeste::Actor::get_Y()));
        this->Play(u"event:/char/madeline/climb_ledge", nullptr, 0.f);
        this->Sprite->Play(u"jumpFast", false, false);
        this->Speed.Y = -105.f;
        while (!Celeste::Actor::OnGround(1))
        {
            this->Speed.Y = Calc::Approach(this->Speed.Y, 160.f, 900.f * Engine::get_DeltaTime());
            this->Speed.X = 20.f;
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        this->Speed.X = 0.f;
        this->Speed.Y = 0.f;
        this->Sprite->Play(u"walk", false, false);
        for (float time = 0.f; time < 0.5f; time += Engine::get_DeltaTime())
        {
            System::setter_add_wrap(this, &Actor::get_X, &Actor::set_X, 32.f * Engine::get_DeltaTime());
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        this->Sprite->Play(u"tired", false, false);
    }
    else
    {
        this->Sprite->Play(u"tired", false, false);
        this->Speed.Y = 0.f;
        while (this->Speed.X != 0.f)
        {
            this->Speed.X = Calc::Approach(this->Speed.X, 0.f, 240.f * Engine::get_DeltaTime());
            if (Celeste::Actor::get_Scene()->OnInterval(0.04f))
            {
                Dust::Burst(Celeste::Actor::get_BottomCenter() + Microsoft::Xna::Framework::Vector2(0.f, -2.f), -2.3561945f, 1, nullptr);
            }
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<FMOD::Studio::EventInstance> Player::Play(System::String sound, System::String param /* = nullptr*/, float value /* = 0.f*/)
{
    float value2 = 0.f;
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Celeste::Actor::get_Scene());
    if (level != nullptr && level->Raining)
    {
        value2 = 1.f;
    }
    this->AddChaserStateSound(sound, param, value, Celeste::Player::ChaserStateSound::Actions::Oneshot);
    return Audio::Play(sound, Celeste::Actor::get_Center(), param, value, u"raining", value2);
}

void Player::Loop(System::SharedPtr<SoundSource> sfx, System::String sound)
{
    this->AddChaserStateSound(sound, nullptr, 0.f, Celeste::Player::ChaserStateSound::Actions::Loop);
    sfx->Play(sound, nullptr, 0.f);
}

void Player::Stop(System::SharedPtr<SoundSource> sfx)
{
    if (sfx->get_Playing())
    {
        this->AddChaserStateSound(sfx->EventName, nullptr, 0.f, Celeste::Player::ChaserStateSound::Actions::Stop);
        sfx->Stop(true);
    }
}

void Player::AddChaserStateSound(System::String sound, Player::ChaserStateSound::Actions action)
{
    this->AddChaserStateSound(sound, nullptr, 0.f, action);
}

void Player::AddChaserStateSound(System::String sound, System::String param /* = nullptr*/, float value /* = 0.f*/, Player::ChaserStateSound::Actions action /* = Celeste::Player::ChaserStateSound::Actions::Oneshot*/)
{
    System::String text;
    SFX::MadelineToBadelineSound->TryGetValue(sound, text);
    if (text != nullptr)
    {
        this->activeSounds->Add([&]{ auto tmp_1 = Player::ChaserStateSound(); tmp_1.Event = text; tmp_1.Parameter = param; tmp_1.ParameterValue = value; tmp_1.Action = action; return tmp_1; }());
    }
}

System::SharedPtr<Monocle::ParticleType> Player::DustParticleFromSurfaceIndex(int32_t index)
{
    if (index == 40)
    {
        return ParticleTypes::SparkyDust;
    }
    return ParticleTypes::Dust;
}

Player::__StaticConstructor__::__StaticConstructor__()
{
    idleColdOptions = System::MakeObject<Chooser<System::String>>()->Add(u"idleA", 5.f)->Add(u"idleB", 3.f)->Add(u"idleC", 1.f);
    idleNoBackpackOptions = System::MakeObject<Chooser<System::String>>()->Add(u"idleA", 1.f)->Add(u"idleB", 3.f)->Add(u"idleC", 3.f);
    idleWarmOptions = System::MakeObject<Chooser<System::String>>()->Add(u"idleA", 5.f)->Add(u"idleB", 3.f);
    NormalHairColor = Calc::HexToColor(u"AC3232");
    FlyPowerHairColor = Calc::HexToColor(u"F2EB6D");
    UsedHairColor = Calc::HexToColor(u"44B7FF");
    TwoDashesHairColor = Calc::HexToColor(u"ff6def");
    UsedBadelineHairColor = Player::UsedHairColor;
    TwoDashesBadelineHairColor = Player::TwoDashesHairColor;
}

Player::~Player()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Player::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Actor::GetSharedMembers(result);
    
    result.Add("Celeste::Player::Speed", this->Speed);
    result.Add("Celeste::Player::Facing", this->Facing);
    result.Add("Celeste::Player::Sprite", this->Sprite);
    result.Add("Celeste::Player::Hair", this->Hair);
    result.Add("Celeste::Player::StateMachine", this->StateMachine);
    result.Add("Celeste::Player::CameraAnchor", this->CameraAnchor);
    result.Add("Celeste::Player::CameraAnchorLerp", this->CameraAnchorLerp);
    result.Add("Celeste::Player::Leader", this->Leader);
    result.Add("Celeste::Player::Light", this->Light);
    result.Add("Celeste::Player::PreviousPosition", this->PreviousPosition);
    result.Add("Celeste::Player::ForceStrongWindHair", this->ForceStrongWindHair);
    result.Add("Celeste::Player::OverrideDashDirection", this->OverrideDashDirection);
    result.Add("Celeste::Player::DashDir", this->DashDir);
    result.Add("Celeste::Player::ChaserStates", this->ChaserStates);
    result.Add("Celeste::Player::CurrentBooster", this->CurrentBooster);
    result.Add("Celeste::Player::LastBooster", this->LastBooster);
    result.Add("Celeste::Player::OverrideHairColor", this->OverrideHairColor);
    result.Add("Celeste::Player::IntroType", this->IntroType);
    result.Add("Celeste::Player::DefaultSpriteMode", this->DefaultSpriteMode);
    result.Add("Celeste::Player::pr_Holding", this->pr_Holding);
    result.Add("Celeste::Player::level", this->level);
    result.Add("Celeste::Player::onCollideH", this->onCollideH);
    result.Add("Celeste::Player::onCollideV", this->onCollideV);
    result.Add("Celeste::Player::hurtbox", this->hurtbox);
    result.Add("Celeste::Player::lastAim", this->lastAim);
    result.Add("Celeste::Player::carryOffset", this->carryOffset);
    result.Add("Celeste::Player::deadOffset", this->deadOffset);
    result.Add("Celeste::Player::triggersInside", this->triggersInside);
    result.Add("Celeste::Player::climbHopSolid", this->climbHopSolid);
    result.Add("Celeste::Player::climbHopSolidPosition", this->climbHopSolidPosition);
    result.Add("Celeste::Player::wallSlideSfx", this->wallSlideSfx);
    result.Add("Celeste::Player::swimSurfaceLoopSfx", this->swimSurfaceLoopSfx);
    result.Add("Celeste::Player::sweatSprite", this->sweatSprite);
    result.Add("Celeste::Player::activeSounds", this->activeSounds);
    result.Add("Celeste::Player::idleSfx", this->idleSfx);
    result.Add("Celeste::Player::gliderBoostDir", this->gliderBoostDir);
    result.Add("Celeste::Player::normalHitbox", this->normalHitbox);
    result.Add("Celeste::Player::duckHitbox", this->duckHitbox);
    result.Add("Celeste::Player::normalHurtbox", this->normalHurtbox);
    result.Add("Celeste::Player::duckHurtbox", this->duckHurtbox);
    result.Add("Celeste::Player::starFlyHitbox", this->starFlyHitbox);
    result.Add("Celeste::Player::starFlyHurtbox", this->starFlyHurtbox);
    result.Add("Celeste::Player::normalLightOffset", this->normalLightOffset);
    result.Add("Celeste::Player::duckingLightOffset", this->duckingLightOffset);
    result.Add("Celeste::Player::temp", this->temp);
    result.Add("Celeste::Player::windDirection", this->windDirection);
    result.Add("Celeste::Player::reflection", this->reflection);
    result.Add("Celeste::Player::nextSpriteMode", this->nextSpriteMode);
    result.Add("Celeste::Player::conveyorLoopSfx", this->conveyorLoopSfx);
    result.Add("Celeste::Player::beforeDashSpeed", this->beforeDashSpeed);
    result.Add("Celeste::Player::boostTarget", this->boostTarget);
    result.Add("Celeste::Player::launchApproachX", this->launchApproachX);
    result.Add("Celeste::Player::dreamBlock", this->dreamBlock);
    result.Add("Celeste::Player::dreamSfxLoop", this->dreamSfxLoop);
    result.Add("Celeste::Player::starFlyColor", this->starFlyColor);
    result.Add("Celeste::Player::starFlyBloom", this->starFlyBloom);
    result.Add("Celeste::Player::starFlyLastDir", this->starFlyLastDir);
    result.Add("Celeste::Player::starFlyLoopSfx", this->starFlyLoopSfx);
    result.Add("Celeste::Player::starFlyWarningSfx", this->starFlyWarningSfx);
    result.Add("Celeste::Player::flingBird", this->flingBird);
    result.Add("Celeste::Player::cassetteFlyCurve", this->cassetteFlyCurve);
    result.Add("Celeste::Player::attractTo", this->attractTo);
    result.Add("Celeste::Player::IntroWalkDirection", this->IntroWalkDirection);
    result.Add("Celeste::Player::respawnTween", this->respawnTween);
}
#endif

} // namespace Celeste
