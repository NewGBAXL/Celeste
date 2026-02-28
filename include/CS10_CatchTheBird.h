#pragma once

#include <system/string.h>

#include "CutsceneEntity.h"

namespace Celeste
{
class BadelineDummy;
class BirdNPC;
class FlingBirdIntro;
class Level;
class Player;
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
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000169 RID: 361
class CS10_CatchTheBird : public CutsceneEntity
{
    typedef CS10_CatchTheBird ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CS10_CatchTheBird(System::SharedPtr<Player> player, System::SharedPtr<FlingBirdIntro> flingBird);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    static void HandlePostCutsceneSpawn(System::SharedPtr<FlingBirdIntro> flingBird, System::SharedPtr<Celeste::Level> level);
    
protected:

    virtual ~CS10_CatchTheBird();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<FlingBirdIntro> flingBird;
    System::SharedPtr<BadelineDummy> badeline;
    System::SharedPtr<BirdNPC> bird;
    Microsoft::Xna::Framework::Vector2 birdWaitPosition;
    System::SharedPtr<FMOD::Studio::EventInstance> snapshot;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> BirdTwitches(System::String sfx = nullptr);
    System::SharedPtr<System::Collections::IEnumerator> BirdLooksHurt();
    System::SharedPtr<System::Collections::IEnumerator> BirdSquakOnGround();
    System::SharedPtr<System::Collections::IEnumerator> ApproachBird();
    System::SharedPtr<System::Collections::IEnumerator> ApproachBirdAgain();
    System::SharedPtr<System::Collections::IEnumerator> BadelineAppears();
    System::SharedPtr<System::Collections::IEnumerator> WaitABeat();
    System::SharedPtr<System::Collections::IEnumerator> MadelineSits();
    System::SharedPtr<System::Collections::IEnumerator> BadelineHugs();
    System::SharedPtr<System::Collections::IEnumerator> StandUp();
    System::SharedPtr<System::Collections::IEnumerator> ShiftCameraToBird();
    
};

} // namespace Celeste


