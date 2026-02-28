#pragma once

#include <system/array.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class Level;
class Player;
class PlayerCollider;
class SoundSource;
class VertexLight;
} // namespace Celeste
namespace Monocle
{
class Entity;
class Scene;
class Shaker;
class SineWave;
class Sprite;
class StateMachine;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200028B RID: 651
class AngryOshiro : public Monocle::Entity
{
    typedef AngryOshiro ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_DummyMode();
    
    System::SharedPtr<Monocle::Sprite> Sprite;
    
    void _anonymous_method_0(System::SharedPtr<AngryOshiro> self, System::String s);
    void _anonymous_method_1(System::SharedPtr<AngryOshiro> self);
    void _anonymous_method_2(System::SharedPtr<AngryOshiro> self, float f);
    
    AngryOshiro(Microsoft::Xna::Framework::Vector2 position, bool fromCutscene);
    AngryOshiro(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void StopControllingTime();
    void Render() override;
    void Leave();
    void Squish();
    void _anonymous_method_3(System::SharedPtr<AngryOshiro> self);
    void EnterDummyMode();
    void LeaveDummyMode();
    
protected:

    virtual ~AngryOshiro();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float get_TargetY();
    
    static const int32_t StChase;
    static const int32_t StChargeUp;
    static const int32_t StAttack;
    static const int32_t StDummy;
    static const int32_t StWaiting;
    static const int32_t StHurt;
    static const float HitboxBackRange;
    System::SharedPtr<Monocle::Sprite> lightning;
    bool lightningVisible;
    System::SharedPtr<VertexLight> light;
    System::SharedPtr<Level> level;
    System::SharedPtr<Monocle::SineWave> sine;
    float cameraXOffset;
    System::SharedPtr<Monocle::StateMachine> state;
    int32_t attackIndex;
    float targetAnxiety;
    float anxietySpeed;
    bool easeBackFromRightEdge;
    bool fromCutscene;
    bool doRespawnAnim;
    bool leaving;
    System::SharedPtr<Monocle::Shaker> shaker;
    System::SharedPtr<PlayerCollider> bounceCollider;
    Microsoft::Xna::Framework::Vector2 colliderTargetPosition;
    bool canControlTimeRate;
    System::SharedPtr<SoundSource> prechargeSfx;
    System::SharedPtr<SoundSource> chargeSfx;
    bool hasEnteredSfx;
    static const float minCameraOffsetX;
    static const float yApproachTargetSpeed;
    float yApproachSpeed;
    static System::ArrayPtr<float> ChaseWaitTimes;
    float attackSpeed;
    static const float HurtXSpeed;
    static const float HurtYSpeed;
    
    void OnPlayer(System::SharedPtr<Player> player);
    void OnPlayerBounce(System::SharedPtr<Player> player);
    void ChaseBegin();
    int32_t ChaseUpdate();
    System::SharedPtr<System::Collections::IEnumerator> ChaseCoroutine();
    int32_t ChargeUpUpdate();
    void ChargeUpEnd();
    System::SharedPtr<System::Collections::IEnumerator> ChargeUpCoroutine();
    void AttackBegin();
    void AttackEnd();
    int32_t AttackUpdate();
    System::SharedPtr<System::Collections::IEnumerator> AttackCoroutine();
    int32_t WaitingUpdate();
    void HurtBegin();
    int32_t HurtUpdate();
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


