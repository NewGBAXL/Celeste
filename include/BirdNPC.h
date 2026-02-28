#pragma once

#include <system/nullable.h>
#include <system/array.h>

#include "EntityID.h"
#include "Actor.h"

namespace Celeste
{
class BirdTutorialGui;
class EntityData;
enum class Facings;
class Level;
class Solid;
class StaticMover;
class VertexLight;
} // namespace Celeste
namespace Monocle
{
class Camera;
class Coroutine;
class ParticleType;
class Scene;
class Sprite;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000341 RID: 833
class BirdNPC : public Actor
{
    typedef BirdNPC ThisType;
    typedef Actor BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Modes
    {
        ClimbingTutorial,
        DashingTutorial,
        DreamJumpTutorial,
        SuperWallJumpTutorial,
        HyperJumpTutorial,
        FlyAway,
        None,
        Sleeping,
        MoveToNodes,
        WaitForLightningOff
    };
    
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Feather;
    Facings Facing;
    System::SharedPtr<Monocle::Sprite> Sprite;
    Microsoft::Xna::Framework::Vector2 StartPosition;
    System::SharedPtr<VertexLight> Light;
    bool AutoFly;
    Celeste::EntityID EntityID;
    bool FlyAwayUp;
    float WaitForLightningPostDelay;
    bool DisableFlapSfx;
    
    void _anonymous_method_0(System::SharedPtr<BirdNPC> self, System::String spr);
    
    BirdNPC(Microsoft::Xna::Framework::Vector2 position, BirdNPC::Modes mode);
    BirdNPC(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void SetMode(BirdNPC::Modes mode);
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    bool IsRiding(System::SharedPtr<Solid> solid) override;
    void Update() override;
    System::SharedPtr<System::Collections::IEnumerator> Caw();
    System::SharedPtr<System::Collections::IEnumerator> ShowTutorial(System::SharedPtr<BirdTutorialGui> gui, bool caw = false);
    System::SharedPtr<System::Collections::IEnumerator> HideTutorial();
    System::SharedPtr<System::Collections::IEnumerator> StartleAndFlyAway();
    System::SharedPtr<System::Collections::IEnumerator> FlyAway(float upwardsMultiplier = 1.f);
    System::SharedPtr<System::Collections::IEnumerator> Startle(System::String startleSound, float duration = 0.8f, System::Nullable<Microsoft::Xna::Framework::Vector2> multiplier = nullptr);
    System::SharedPtr<System::Collections::IEnumerator> FlyTo(Microsoft::Xna::Framework::Vector2 target, float durationMult = 1.f, bool relocateSfx = true);
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    void DebugRender(System::SharedPtr<Monocle::Camera> camera) override;
    static void FlapSfxCheck(System::SharedPtr<Monocle::Sprite> sprite);
    
protected:

    virtual ~BirdNPC();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::String FlownFlag;
    System::SharedPtr<Monocle::Coroutine> tutorialRoutine;
    BirdNPC::Modes mode;
    System::SharedPtr<BirdTutorialGui> gui;
    System::SharedPtr<Level> level;
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes;
    System::SharedPtr<StaticMover> staticMover;
    bool onlyOnce;
    bool onlyIfPlayerLeft;
    
    System::SharedPtr<System::Collections::IEnumerator> ClimbingTutorial();
    System::SharedPtr<System::Collections::IEnumerator> DashingTutorial();
    System::SharedPtr<System::Collections::IEnumerator> DreamJumpTutorial();
    System::SharedPtr<System::Collections::IEnumerator> SuperWallJumpTutorial();
    System::SharedPtr<System::Collections::IEnumerator> HyperJumpTutorial();
    System::SharedPtr<System::Collections::IEnumerator> WaitRoutine();
    System::SharedPtr<System::Collections::IEnumerator> MoveToNodesRoutine();
    System::SharedPtr<System::Collections::IEnumerator> WaitForLightningOffRoutine();
    
};

} // namespace Celeste


