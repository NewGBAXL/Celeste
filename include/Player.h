#pragma once

#include <system/nullable.h>

#include "PlayerSpriteMode.h"
#include "Monocle/Tween.h"
#include "Monocle/SimpleCurve.h"
#include "CollisionData.h"
#include "Collision.h"
#include "Actor.h"

namespace Celeste
{
class BloomPoint;
class Booster;
class DreamBlock;
enum class Facings;
class FlingBird;
class Holdable;
class JumpThru;
class Leader;
class Level;
class MirrorReflection;
class PlayerDeadBody;
class PlayerHair;
class PlayerInventory;
class PlayerSprite;
class Solid;
class SoundSource;
class Trigger;
class VertexLight;
class WallBooster;
} // namespace Celeste
namespace FMOD
{
namespace Studio
{
class EventInstance;
} // namespace Studio
} // namespace FMOD
namespace Monocle
{
class Camera;
template <typename> class Chooser;
class Entity;
class Hitbox;
class ParticleType;
class Scene;
class Sprite;
class StateMachine;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class HashSet;
template <typename> class List;
} // namespace Generic
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200037E RID: 894
class Player : public Actor
{
    typedef Player ThisType;
    typedef Actor BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class IntroTypes
    {
        Transition,
        Respawn,
        WalkInRight,
        WalkInLeft,
        Jump,
        WakeUp,
        Fall,
        TempleMirrorVoid,
        None,
        ThinkForABit
    };
    
    
public:

    class ChaserStateSound : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef ChaserStateSound ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        enum class Actions
        {
            Oneshot,
            Loop,
            Stop
        };
        
        
    public:
    
        System::String Event;
        System::String Parameter;
        float ParameterValue;
        Player::ChaserStateSound::Actions Action;
        
        ChaserStateSound();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class ChaserState : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef ChaserState ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 Position;
        float TimeStamp;
        System::String Animation;
        Facings Facing;
        bool OnGround;
        Microsoft::Xna::Framework::Color HairColor;
        int32_t Depth;
        Microsoft::Xna::Framework::Vector2 Scale;
        Microsoft::Xna::Framework::Vector2 DashDirection;
        int32_t Sounds;
        
        ChaserState(System::SharedPtr<Player> player);
        
        Player::ChaserStateSound idx_get(int32_t index);
        
        ChaserState();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        Player::ChaserStateSound sound0;
        Player::ChaserStateSound sound1;
        Player::ChaserStateSound sound2;
        Player::ChaserStateSound sound3;
        Player::ChaserStateSound sound4;
        
    };
    
    
public:

    bool get_Dead();
    Microsoft::Xna::Framework::Vector2 get_CameraTarget();
    bool get_CanRetry();
    bool get_TimePaused();
    bool get_InControl();
    PlayerInventory get_Inventory();
    bool get_OnSafeGround();
    bool get_LoseShards();
    int32_t get_MaxDashes();
    bool get_Ducking();
    void set_Ducking(bool value);
    bool get_CanUnDuck();
    System::SharedPtr<Holdable> get_Holding();
    void set_Holding(System::SharedPtr<Holdable> value);
    bool get_DashAttacking();
    bool get_CanDash();
    bool get_StartedDashing();
    bool get_AtAttractTarget();
    
    static System::SharedPtr<Monocle::ParticleType> P_DashA;
    static System::SharedPtr<Monocle::ParticleType> P_DashB;
    static System::SharedPtr<Monocle::ParticleType> P_DashBadB;
    static System::SharedPtr<Monocle::ParticleType> P_CassetteFly;
    static System::SharedPtr<Monocle::ParticleType> P_Split;
    static System::SharedPtr<Monocle::ParticleType> P_SummitLandA;
    static System::SharedPtr<Monocle::ParticleType> P_SummitLandB;
    static System::SharedPtr<Monocle::ParticleType> P_SummitLandC;
    static const float MaxFall;
    static const float MaxRun;
    static const float RunAccel;
    static const float WallSlideStartMax;
    static const float BoostTime;
    static const float ClimbMaxStamina;
    static const float ClimbTiredThreshold;
    static const float WalkSpeed;
    static const float GliderFastFall;
    static const int32_t StNormal;
    static const int32_t StClimb;
    static const int32_t StDash;
    static const int32_t StSwim;
    static const int32_t StBoost;
    static const int32_t StRedDash;
    static const int32_t StHitSquash;
    static const int32_t StLaunch;
    static const int32_t StPickup;
    static const int32_t StDreamDash;
    static const int32_t StSummitLaunch;
    static const int32_t StDummy;
    static const int32_t StIntroWalk;
    static const int32_t StIntroJump;
    static const int32_t StIntroRespawn;
    static const int32_t StIntroWakeUp;
    static const int32_t StBirdDashTutorial;
    static const int32_t StFrozen;
    static const int32_t StReflectionFall;
    static const int32_t StStarFly;
    static const int32_t StTempleFall;
    static const int32_t StCassetteFly;
    static const int32_t StAttract;
    static const int32_t StIntroMoonJump;
    static const int32_t StFlingBird;
    static const int32_t StIntroThinkForABit;
    static const System::String TalkSfx;
    Microsoft::Xna::Framework::Vector2 Speed;
    Facings Facing;
    System::SharedPtr<PlayerSprite> Sprite;
    System::SharedPtr<PlayerHair> Hair;
    System::SharedPtr<Monocle::StateMachine> StateMachine;
    Microsoft::Xna::Framework::Vector2 CameraAnchor;
    bool CameraAnchorIgnoreX;
    bool CameraAnchorIgnoreY;
    Microsoft::Xna::Framework::Vector2 CameraAnchorLerp;
    bool ForceCameraUpdate;
    System::SharedPtr<Celeste::Leader> Leader;
    System::SharedPtr<VertexLight> Light;
    int32_t Dashes;
    float Stamina;
    bool StrawberriesBlocked;
    Microsoft::Xna::Framework::Vector2 PreviousPosition;
    bool DummyAutoAnimate;
    Microsoft::Xna::Framework::Vector2 ForceStrongWindHair;
    System::Nullable<Microsoft::Xna::Framework::Vector2> OverrideDashDirection;
    bool FlipInReflection;
    bool JustRespawned;
    bool EnforceLevelBounds;
    int32_t StrawberryCollectIndex;
    float StrawberryCollectResetTimer;
    bool AutoJump;
    float AutoJumpTimer;
    Microsoft::Xna::Framework::Vector2 DashDir;
    System::SharedPtr<System::Collections::Generic::List<Player::ChaserState>> ChaserStates;
    System::SharedPtr<Booster> CurrentBooster;
    System::SharedPtr<Booster> LastBooster;
    bool MuffleLanding;
    static Microsoft::Xna::Framework::Color NormalHairColor;
    static Microsoft::Xna::Framework::Color FlyPowerHairColor;
    static Microsoft::Xna::Framework::Color UsedHairColor;
    static Microsoft::Xna::Framework::Color FlashHairColor;
    static Microsoft::Xna::Framework::Color TwoDashesHairColor;
    static Microsoft::Xna::Framework::Color NormalBadelineHairColor;
    static Microsoft::Xna::Framework::Color UsedBadelineHairColor;
    static Microsoft::Xna::Framework::Color TwoDashesBadelineHairColor;
    System::Nullable<Microsoft::Xna::Framework::Color> OverrideHairColor;
    Player::IntroTypes IntroType;
    PlayerSpriteMode DefaultSpriteMode;
    bool DummyMoving;
    bool DummyGravity;
    bool DummyFriction;
    bool DummyMaxspeed;
    
    void _anonymous_method_0(System::SharedPtr<Player> self, System::String anim);
    void _anonymous_method_1(System::SharedPtr<Player> self, System::String anim);
    void _anonymous_method_2(System::SharedPtr<Player> self, System::String last, System::String next);
    
    Player(Microsoft::Xna::Framework::Vector2 position, PlayerSpriteMode spriteMode);
    
    void ResetSpriteNextFrame(PlayerSpriteMode mode);
    void ResetSprite(PlayerSpriteMode mode);
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void StartTempleMirrorVoidSleep();
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    void Render() override;
    void DebugRender(System::SharedPtr<Monocle::Camera> camera) override;
    void Update() override;
    void CleanUpTriggers();
    void UpdateHair(bool applyGravity);
    void CreateSplitParticles();
    bool GetChasePosition(float sceneTime, float timeAgo, Player::ChaserState& chaseState);
    void OnTransition();
    bool TransitionTo(Microsoft::Xna::Framework::Vector2 target, Microsoft::Xna::Framework::Vector2 direction);
    void BeforeSideTransition();
    void BeforeDownTransition();
    void BeforeUpTransition();
    void HiccupJump();
    void Jump(bool particles = true, bool playSfx = true);
    void Bounce(float fromY);
    void SuperBounce(float fromY);
    bool SideBounce(int32_t dir, float fromX, float fromY);
    void Rebound(int32_t direction = 0);
    void ReflectBounce(Microsoft::Xna::Framework::Vector2 direction);
    bool RefillDash();
    bool UseRefill(bool twoDashes);
    void RefillStamina();
    System::SharedPtr<PlayerDeadBody> Die(Microsoft::Xna::Framework::Vector2 direction, bool evenIfInvincible = false, bool registerDeathInStats = true);
    bool CanUnDuckAt(Microsoft::Xna::Framework::Vector2 at);
    bool DuckFreeAt(Microsoft::Xna::Framework::Vector2 at);
    void UpdateCarry();
    void Swat(int32_t dir);
    void Throw();
    void Drop();
    void StartJumpGraceTime();
    bool IsRiding(System::SharedPtr<Solid> solid) override;
    bool IsRiding(System::SharedPtr<JumpThru> jumpThru) override;
    bool BounceCheck(float y);
    void PointBounce(Microsoft::Xna::Framework::Vector2 from);
    void OnBoundsH();
    void OnBoundsV();
    bool ClimbBoundsCheck(int32_t dir);
    void ClimbTrigger(int32_t dir);
    bool ClimbCheck(int32_t dir, int32_t yAdd = 0);
    void CreateWallSlideParticles(int32_t dir);
    int32_t StartDash();
    void Boost(System::SharedPtr<Booster> booster);
    void RedBoost(System::SharedPtr<Booster> booster);
    Microsoft::Xna::Framework::Vector2 ExplodeLaunch(Microsoft::Xna::Framework::Vector2 from, bool snapUp = true, bool sidesOnly = false);
    void FinalBossPushLaunch(int32_t dir);
    void BadelineBoostLaunch(float atX);
    void SummitLaunch(float targetX);
    void StopSummitLaunch();
    bool StartStarFly();
    bool DoFlingBird(System::SharedPtr<FlingBird> bird);
    void FinishFlingBird();
    void StartCassetteFly(Microsoft::Xna::Framework::Vector2 targetPosition, Microsoft::Xna::Framework::Vector2 control);
    void StartAttract(Microsoft::Xna::Framework::Vector2 attractTo);
    System::SharedPtr<System::Collections::IEnumerator> DummyWalkTo(float x, bool walkBackwards = false, float speedMultiplier = 1.f, bool keepWalkingIntoWalls = false);
    System::SharedPtr<System::Collections::IEnumerator> DummyWalkToExact(int32_t x, bool walkBackwards = false, float speedMultiplier = 1.f, bool cancelOnFall = false);
    System::SharedPtr<System::Collections::IEnumerator> DummyRunTo(float x, bool fastAnim = false);
    System::SharedPtr<System::Collections::IEnumerator> IntroWalkCoroutine();
    System::SharedPtr<System::Collections::IEnumerator> MoonLanding(Microsoft::Xna::Framework::Vector2 groundPosition);
    void _anonymous_method_3(System::SharedPtr<Player> self, System::SharedPtr<Monocle::Tween> t);
    System::SharedPtr<System::Collections::IEnumerator> IntroThinkForABitCoroutine();
    System::SharedPtr<FMOD::Studio::EventInstance> Play(System::String sound, System::String param = nullptr, float value = 0.f);
    void Loop(System::SharedPtr<SoundSource> sfx, System::String sound);
    void Stop(System::SharedPtr<SoundSource> sfx);
    
protected:

    void OnSquish(CollisionData data) override;
    
    virtual ~Player();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_Dead;
    
    void set_Dead(bool value);
    
    bool pr_OnSafeGround;
    
    void set_OnSafeGround(bool value);
    Microsoft::Xna::Framework::Vector2 get_LiftBoost();
    
    System::SharedPtr<Holdable> pr_Holding;
    
    bool get_IsTired();
    float get_CheckStamina();
    
    bool pr_StartedDashing;
    
    void set_StartedDashing(bool value);
    bool get_SuperWallJumpAngleCheck();
    
    static const float Gravity;
    static const float HalfGravThreshold;
    static const float FastMaxFall;
    static const float FastMaxAccel;
    static const float RunReduce;
    static const float AirMult;
    static const float HoldingMaxRun;
    static const float HoldMinTime;
    static const float BounceAutoJumpTime;
    static const float DuckFriction;
    static const int32_t DuckCorrectCheck;
    static const float DuckCorrectSlide;
    static const float DodgeSlideSpeedMult;
    static const float DuckSuperJumpXMult;
    static const float DuckSuperJumpYMult;
    static const float JumpGraceTime;
    static const float JumpSpeed;
    static const float JumpHBoost;
    static const float VarJumpTime;
    static const float CeilingVarJumpGrace;
    static const int32_t UpwardCornerCorrection;
    static const int32_t DashingUpwardCornerCorrection;
    static const float WallSpeedRetentionTime;
    static const int32_t WallJumpCheckDist;
    static const int32_t SuperWallJumpCheckDist;
    static const float WallJumpForceTime;
    static const float WallJumpHSpeed;
    static const float WallSlideTime;
    static const float BounceVarJumpTime;
    static const float BounceSpeed;
    static const float SuperBounceVarJumpTime;
    static const float SuperBounceSpeed;
    static const float SuperJumpSpeed;
    static const float SuperJumpH;
    static const float SuperWallJumpSpeed;
    static const float SuperWallJumpVarTime;
    static const float SuperWallJumpForceTime;
    static const float SuperWallJumpH;
    static const float DashSpeed;
    static const float EndDashSpeed;
    static const float EndDashUpMult;
    static const float DashTime;
    static const float SuperDashTime;
    static const float DashCooldown;
    static const float DashRefillCooldown;
    static const int32_t DashHJumpThruNudge;
    static const int32_t DashCornerCorrection;
    static const int32_t DashVFloorSnapDist;
    static const float DashAttackTime;
    static const float BoostMoveSpeed;
    static const float DuckWindMult;
    static const int32_t WindWallDistance;
    static const float ReboundSpeedX;
    static const float ReboundSpeedY;
    static const float ReboundVarJumpTime;
    static const float ReflectBoundSpeed;
    static const float DreamDashSpeed;
    static const int32_t DreamDashEndWiggle;
    static const float DreamDashMinTime;
    static const float ClimbUpCost;
    static const float ClimbStillCost;
    static const float ClimbJumpCost;
    static const int32_t ClimbCheckDist;
    static const int32_t ClimbUpCheckDist;
    static const float ClimbNoMoveTime;
    static const float ClimbUpSpeed;
    static const float ClimbDownSpeed;
    static const float ClimbSlipSpeed;
    static const float ClimbAccel;
    static const float ClimbGrabYMult;
    static const float ClimbHopY;
    static const float ClimbHopX;
    static const float ClimbHopForceTime;
    static const float ClimbJumpBoostTime;
    static const float ClimbHopNoWindTime;
    static const float LaunchSpeed;
    static const float LaunchCancelThreshold;
    static const float LiftYCap;
    static const float LiftXCap;
    static const float JumpThruAssistSpeed;
    static const float FlyPowerFlashTime;
    static const float ThrowRecoil;
    static Microsoft::Xna::Framework::Vector2 CarryOffsetTarget;
    static const float ChaserStateMaxTime;
    static const float LowFrictionMult;
    static const float LowFrictionAirMult;
    static const float LowFrictionStopTime;
    static const float HiccupTimeMin;
    static const float HiccupTimeMax;
    static const float HiccupDuckMult;
    static const float HiccupAirBoost;
    static const float HiccupAirVarTime;
    static const float GliderMaxFall;
    static const float GliderWindMaxFall;
    static const float GliderWindUpFall;
    static const float GliderSlowFall;
    static const float GliderGravMult;
    static const float GliderMaxRun;
    static const float GliderRunMult;
    static const float GliderUpMinPickupSpeed;
    static const float GliderDashMinPickupSpeed;
    static const float GliderWallJumpForceTime;
    static const float DashGliderBoostTime;
    System::SharedPtr<Level> level;
    Collision onCollideH;
    Collision onCollideV;
    bool onGround;
    bool wasOnGround;
    int32_t moveX;
    bool flash;
    bool wasDucking;
    int32_t climbTriggerDir;
    bool holdCannotDuck;
    bool windMovedUp;
    float idleTimer;
    static System::SharedPtr<Monocle::Chooser<System::String>> idleColdOptions;
    static System::SharedPtr<Monocle::Chooser<System::String>> idleNoBackpackOptions;
    static System::SharedPtr<Monocle::Chooser<System::String>> idleWarmOptions;
    System::SharedPtr<Monocle::Hitbox> hurtbox;
    float jumpGraceTimer;
    float varJumpSpeed;
    float varJumpTimer;
    int32_t forceMoveX;
    float forceMoveXTimer;
    int32_t hopWaitX;
    float hopWaitXSpeed;
    Microsoft::Xna::Framework::Vector2 lastAim;
    float dashCooldownTimer;
    float dashRefillCooldownTimer;
    float wallSlideTimer;
    int32_t wallSlideDir;
    float climbNoMoveTimer;
    Microsoft::Xna::Framework::Vector2 carryOffset;
    Microsoft::Xna::Framework::Vector2 deadOffset;
    float introEase;
    float wallSpeedRetentionTimer;
    float wallSpeedRetained;
    int32_t wallBoostDir;
    float wallBoostTimer;
    float maxFall;
    float dashAttackTimer;
    float gliderBoostTimer;
    bool wasTired;
    System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<Trigger>>> triggersInside;
    float highestAirY;
    bool dashStartedOnGround;
    bool fastJump;
    int32_t lastClimbMove;
    float noWindTimer;
    float dreamDashCanEndTimer;
    System::SharedPtr<Solid> climbHopSolid;
    Microsoft::Xna::Framework::Vector2 climbHopSolidPosition;
    System::SharedPtr<SoundSource> wallSlideSfx;
    System::SharedPtr<SoundSource> swimSurfaceLoopSfx;
    float playFootstepOnLand;
    float minHoldTimer;
    bool calledDashEvents;
    int32_t lastDashes;
    System::SharedPtr<Monocle::Sprite> sweatSprite;
    int32_t startHairCount;
    bool launched;
    float launchedTimer;
    float dashTrailTimer;
    int32_t dashTrailCounter;
    bool canCurveDash;
    float lowFrictionStopTimer;
    float hiccupTimer;
    System::SharedPtr<System::Collections::Generic::List<Player::ChaserStateSound>> activeSounds;
    System::SharedPtr<FMOD::Studio::EventInstance> idleSfx;
    Microsoft::Xna::Framework::Vector2 gliderBoostDir;
    float explodeLaunchBoostTimer;
    float explodeLaunchBoostSpeed;
    bool demoDashed;
    System::SharedPtr<Monocle::Hitbox> normalHitbox;
    System::SharedPtr<Monocle::Hitbox> duckHitbox;
    System::SharedPtr<Monocle::Hitbox> normalHurtbox;
    System::SharedPtr<Monocle::Hitbox> duckHurtbox;
    System::SharedPtr<Monocle::Hitbox> starFlyHitbox;
    System::SharedPtr<Monocle::Hitbox> starFlyHurtbox;
    Microsoft::Xna::Framework::Vector2 normalLightOffset;
    Microsoft::Xna::Framework::Vector2 duckingLightOffset;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Entity>>> temp;
    float hairFlashTimer;
    bool startHairCalled;
    Microsoft::Xna::Framework::Vector2 windDirection;
    float windTimeout;
    float windHairTimer;
    System::SharedPtr<MirrorReflection> reflection;
    System::Nullable<PlayerSpriteMode> nextSpriteMode;
    static const float LaunchedBoostCheckSpeedSq;
    static const float LaunchedJumpCheckSpeedSq;
    static const float LaunchedMinSpeedSq;
    static const float LaunchedDoubleSpeedSq;
    static const float SideBounceSpeed;
    static const float SideBounceThreshold;
    static const float SideBounceForceMoveXTime;
    static const float SpacePhysicsMult;
    System::SharedPtr<FMOD::Studio::EventInstance> conveyorLoopSfx;
    static const float WallBoosterSpeed;
    static const float WallBoosterLiftSpeed;
    static const float WallBoosterAccel;
    static const float WallBoostingHopHSpeed;
    static const float WallBoosterOverTopSpeed;
    static const float IceBoosterSpeed;
    static const float IceBoosterAccel;
    bool wallBoosting;
    Microsoft::Xna::Framework::Vector2 beforeDashSpeed;
    bool wasDashB;
    static const float SwimYSpeedMult;
    static const float SwimMaxRise;
    static const float SwimVDeccel;
    static const float SwimMax;
    static const float SwimUnderwaterMax;
    static const float SwimAccel;
    static const float SwimReduce;
    static const float SwimDashSpeedMult;
    Microsoft::Xna::Framework::Vector2 boostTarget;
    bool boostRed;
    static const float HitSquashNoMoveTime;
    static const float HitSquashFriction;
    float hitSquashNoMoveTimer;
    System::Nullable<float> launchApproachX;
    float summitLaunchTargetX;
    float summitLaunchParticleTimer;
    System::SharedPtr<DreamBlock> dreamBlock;
    System::SharedPtr<SoundSource> dreamSfxLoop;
    bool dreamJump;
    static const float StarFlyTransformDeccel;
    static const float StarFlyTime;
    static const float StarFlyStartSpeed;
    static const float StarFlyTargetSpeed;
    static const float StarFlyMaxSpeed;
    static const float StarFlyMaxLerpTime;
    static const float StarFlySlowSpeed;
    static const float StarFlyAccel;
    static const float StarFlyRotateSpeed;
    static const float StarFlyEndX;
    static const float StarFlyEndXVarJumpTime;
    static const float StarFlyEndFlashDuration;
    static const float StarFlyEndNoBounceTime;
    static const float StarFlyWallBounce;
    static const float StarFlyMaxExitY;
    static const float StarFlyMaxExitX;
    static const float StarFlyExitUp;
    Microsoft::Xna::Framework::Color starFlyColor;
    System::SharedPtr<BloomPoint> starFlyBloom;
    float starFlyTimer;
    bool starFlyTransforming;
    float starFlySpeedLerp;
    Microsoft::Xna::Framework::Vector2 starFlyLastDir;
    System::SharedPtr<SoundSource> starFlyLoopSfx;
    System::SharedPtr<SoundSource> starFlyWarningSfx;
    System::SharedPtr<FlingBird> flingBird;
    Monocle::SimpleCurve cassetteFlyCurve;
    float cassetteFlyLerp;
    Microsoft::Xna::Framework::Vector2 attractTo;
    Facings IntroWalkDirection;
    System::SharedPtr<Monocle::Tween> respawnTween;
    
    void CreateTrail();
    void UpdateChaserStates();
    void StartHair();
    void UpdateSprite();
    bool LaunchedBoostCheck();
    void SuperJump();
    bool WallJumpCheck(int32_t dir);
    void WallJump(int32_t dir);
    void SuperWallJump(int32_t dir);
    void ClimbJump();
    void Duck();
    void UnDuck();
    bool Pickup(System::SharedPtr<Holdable> pickup);
    void WindMove(Microsoft::Xna::Framework::Vector2 move);
    void OnCollideH(CollisionData data);
    void OnCollideV(CollisionData data);
    bool DreamDashCheck(Microsoft::Xna::Framework::Vector2 dir);
    void NormalBegin();
    void NormalEnd();
    int32_t NormalUpdate();
    void PlaySweatEffectDangerOverride(System::String state);
    void ClimbBegin();
    void ClimbEnd();
    int32_t ClimbUpdate();
    System::SharedPtr<WallBooster> WallBoosterCheck();
    void ClimbHop();
    bool SlipCheck(float addY = 0.f);
    bool ClimbHopBlockedCheck();
    bool JumpThruBoostBlockedCheck();
    bool DashCorrectCheck(Microsoft::Xna::Framework::Vector2 add);
    void CallDashEvents();
    void DashBegin();
    void DashAssistInit();
    void DashEnd();
    int32_t DashUpdate();
    Microsoft::Xna::Framework::Vector2 CorrectDashPrecision(Microsoft::Xna::Framework::Vector2 dir);
    System::SharedPtr<System::Collections::IEnumerator> DashCoroutine();
    bool SwimCheck();
    bool SwimUnderwaterCheck();
    bool SwimJumpCheck();
    bool SwimRiseCheck();
    bool UnderwaterMusicCheck();
    void SwimBegin();
    int32_t SwimUpdate();
    void BoostBegin();
    void BoostEnd();
    int32_t BoostUpdate();
    System::SharedPtr<System::Collections::IEnumerator> BoostCoroutine();
    void RedDashBegin();
    void RedDashEnd();
    int32_t RedDashUpdate();
    System::SharedPtr<System::Collections::IEnumerator> RedDashCoroutine();
    void HitSquashBegin();
    int32_t HitSquashUpdate();
    void LaunchBegin();
    int32_t LaunchUpdate();
    void SummitLaunchBegin();
    int32_t SummitLaunchUpdate();
    System::SharedPtr<System::Collections::IEnumerator> PickupCoroutine();
    void DreamDashBegin();
    void DreamDashEnd();
    int32_t DreamDashUpdate();
    bool DreamDashedIntoSolid();
    void StarFlyBegin();
    void StarFlyEnd();
    void StarFlyReturnToNormalHitbox();
    System::SharedPtr<System::Collections::IEnumerator> StarFlyCoroutine();
    int32_t StarFlyUpdate();
    void FlingBirdBegin();
    void FlingBirdEnd();
    int32_t FlingBirdUpdate();
    System::SharedPtr<System::Collections::IEnumerator> FlingBirdCoroutine();
    void CassetteFlyBegin();
    void CassetteFlyEnd();
    int32_t CassetteFlyUpdate();
    System::SharedPtr<System::Collections::IEnumerator> CassetteFlyCoroutine();
    void AttractBegin();
    void AttractEnd();
    int32_t AttractUpdate();
    void DummyBegin();
    int32_t DummyUpdate();
    int32_t FrozenUpdate();
    int32_t TempleFallUpdate();
    System::SharedPtr<System::Collections::IEnumerator> TempleFallCoroutine();
    void ReflectionFallBegin();
    void ReflectionFallEnd();
    int32_t ReflectionFallUpdate();
    System::SharedPtr<System::Collections::IEnumerator> ReflectionFallCoroutine();
    void OnReflectionFallSkip(System::SharedPtr<Level> level);
    System::SharedPtr<System::Collections::IEnumerator> IntroJumpCoroutine();
    System::SharedPtr<System::Collections::IEnumerator> IntroMoonJumpCoroutine();
    System::SharedPtr<System::Collections::IEnumerator> IntroWakeUpCoroutine();
    void IntroRespawnBegin();
    void IntroRespawnEnd();
    void BirdDashTutorialBegin();
    int32_t BirdDashTutorialUpdate();
    System::SharedPtr<System::Collections::IEnumerator> BirdDashTutorialCoroutine();
    void AddChaserStateSound(System::String sound, Player::ChaserStateSound::Actions action);
    void AddChaserStateSound(System::String sound, System::String param = nullptr, float value = 0.f, Player::ChaserStateSound::Actions action = Celeste::Player::ChaserStateSound::Actions::Oneshot);
    System::SharedPtr<Monocle::ParticleType> DustParticleFromSurfaceIndex(int32_t index);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


