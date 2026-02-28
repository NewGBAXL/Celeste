#pragma once

#include <system/string.h>

#include "CutsceneEntity.h"

namespace Celeste
{
class BadelineDummy;
class Level;
class NPC;
class Player;
class ResortMirror;
} // namespace Celeste
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000285 RID: 645
class CS03_OshiroMasterSuite : public CutsceneEntity
{
    typedef CS03_OshiroMasterSuite ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    
    CS03_OshiroMasterSuite(System::SharedPtr<NPC> oshiro);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS03_OshiroMasterSuite();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<NPC> oshiro;
    System::SharedPtr<BadelineDummy> evil;
    System::SharedPtr<ResortMirror> mirror;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> Wander();
    System::SharedPtr<System::Collections::IEnumerator> AwkwardPause();
    System::SharedPtr<System::Collections::IEnumerator> SuiteShadowAppear();
    System::SharedPtr<System::Collections::IEnumerator> SuiteShadowDisrupt();
    System::SharedPtr<System::Collections::IEnumerator> Collapse();
    System::SharedPtr<System::Collections::IEnumerator> Console();
    System::SharedPtr<System::Collections::IEnumerator> JumpBack();
    System::SharedPtr<System::Collections::IEnumerator> SuiteShadowCeiling();
    void SetMusic();
    
};

} // namespace Celeste


