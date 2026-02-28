#pragma once

#include <system/string.h>

#include "CutsceneEntity.h"

namespace Celeste
{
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
class Coroutine;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000160 RID: 352
class CS10_MissTheBird : public CutsceneEntity
{
    typedef CS10_MissTheBird ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    
    void _anonymous_method_0(System::SharedPtr<CS10_MissTheBird> self);
    
    CS10_MissTheBird(System::SharedPtr<Player> player, System::SharedPtr<FlingBirdIntro> flingBird);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void _anonymous_method_2(System::SharedPtr<CS10_MissTheBird> self);
    void _anonymous_method_1(System::SharedPtr<CS10_MissTheBird> self);
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS10_MissTheBird();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<FlingBirdIntro> flingBird;
    System::SharedPtr<BirdNPC> bird;
    System::SharedPtr<Monocle::Coroutine> zoomRoutine;
    System::SharedPtr<FMOD::Studio::EventInstance> crashMusicSfx;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> StandUpFaceLeft();
    System::SharedPtr<System::Collections::IEnumerator> TakeStepLeft();
    System::SharedPtr<System::Collections::IEnumerator> TakeStepRight();
    System::SharedPtr<System::Collections::IEnumerator> FlickerBlackhole();
    System::SharedPtr<System::Collections::IEnumerator> OpenBlackhole();
    void StartMusic();
    void TriggerEnvironmentalEvents();
    
};

} // namespace Celeste


