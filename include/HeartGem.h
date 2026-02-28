#pragma once

#include <system/string.h>

#include "Monocle/Entity.h"
#include "EntityID.h"

namespace Celeste
{
class BirdNPC;
class BloomPoint;
class EntityData;
class Holdable;
class HoldableCollider;
class InvisibleBarrier;
class Level;
class Player;
class Poem;
class SoundEmitter;
class VertexLight;
} // namespace Celeste
namespace Monocle
{
class Entity;
class ParticleType;
class Scene;
class Sprite;
class Wiggler;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000261 RID: 609
class HeartGem : public Monocle::Entity
{
    typedef HeartGem ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_BlueShine;
    static System::SharedPtr<Monocle::ParticleType> P_RedShine;
    static System::SharedPtr<Monocle::ParticleType> P_GoldShine;
    static System::SharedPtr<Monocle::ParticleType> P_FakeShine;
    bool IsGhost;
    static const float GhostAlpha;
    bool IsFake;
    System::SharedPtr<Monocle::Wiggler> ScaleWiggler;
    
    HeartGem(Microsoft::Xna::Framework::Vector2 position);
    HeartGem(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void _anonymous_method_0(System::SharedPtr<HeartGem> self, System::String anim);
    void _anonymous_method_1(System::SharedPtr<HeartGem> self, float f);
    void _anonymous_method_2(System::SharedPtr<HeartGem> self);
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void OnHoldable(System::SharedPtr<Holdable> h);
    void OnPlayer(System::SharedPtr<Player> player);
    void _anonymous_method_3(System::SharedPtr<HeartGem> self);
    
protected:

    virtual ~HeartGem();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const System::String FAKE_HEART_FLAG;
    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Sprite> white;
    System::SharedPtr<Monocle::ParticleType> shineParticle;
    System::SharedPtr<Monocle::Wiggler> moveWiggler;
    Microsoft::Xna::Framework::Vector2 moveWiggleDir;
    System::SharedPtr<BloomPoint> bloom;
    System::SharedPtr<VertexLight> light;
    System::SharedPtr<Poem> poem;
    System::SharedPtr<BirdNPC> bird;
    float timer;
    bool collected;
    bool autoPulse;
    float bounceSfxDelay;
    bool removeCameraTriggers;
    System::SharedPtr<SoundEmitter> sfx;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<InvisibleBarrier>>> walls;
    System::SharedPtr<HoldableCollider> holdableCollider;
    EntityID entityID;
    System::SharedPtr<InvisibleBarrier> fakeRightWall;
    
    void Collect(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> CollectRoutine(System::SharedPtr<Player> player);
    void EndCutscene();
    void RegisterAsCollected(System::SharedPtr<Level> level, System::String poemID);
    System::SharedPtr<System::Collections::IEnumerator> DoFakeRoutineWithBird(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> PlayerStepForward();
    void SkipFakeHeartCutscene(System::SharedPtr<Level> level);
    void FakeRemoveCameraTrigger();
    
};

} // namespace Celeste


