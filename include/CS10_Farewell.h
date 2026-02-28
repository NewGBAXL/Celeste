#pragma once

#include <system/string.h>

#include "CutsceneEntity.h"

namespace Celeste
{
class Level;
class NPC;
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

// Token: 0x02000145 RID: 325
class CS10_Farewell : public CutsceneEntity
{
    typedef CS10_Farewell ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CS10_Farewell(System::SharedPtr<Player> player);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void _anonymous_method_0(System::SharedPtr<CS10_Farewell> self, System::String anim);
    void _anonymous_method_1(System::SharedPtr<CS10_Farewell> self);
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void Render() override;
    
protected:

    virtual ~CS10_Farewell();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<NPC> granny;
    float fade;
    System::SharedPtr<Monocle::Coroutine> grannyWalk;
    System::SharedPtr<FMOD::Studio::EventInstance> snapshot;
    System::SharedPtr<FMOD::Studio::EventInstance> dissipate;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> WaitForGranny();
    System::SharedPtr<System::Collections::IEnumerator> Laugh();
    System::SharedPtr<System::Collections::IEnumerator> StopLaughing();
    System::SharedPtr<System::Collections::IEnumerator> StepForward();
    System::SharedPtr<System::Collections::IEnumerator> GrannyDisappear();
    System::SharedPtr<System::Collections::IEnumerator> FadeToWhite();
    System::SharedPtr<System::Collections::IEnumerator> DoFadeToWhite();
    void Dispose();
    
};

} // namespace Celeste


