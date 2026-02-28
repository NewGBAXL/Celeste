#pragma once

#include <system/shared_ptr.h>

#include "CutsceneEntity.h"

namespace Celeste
{
class BadelineDummy;
class Level;
class NPC;
class Player;
} // namespace Celeste
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000192 RID: 402
class CS06_Ending : public CutsceneEntity
{
    typedef CS06_Ending ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CS06_Ending(System::SharedPtr<Player> player, System::SharedPtr<NPC> granny);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void _anonymous_method_0(System::SharedPtr<CS06_Ending> self);
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS06_Ending();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<BadelineDummy> badeline;
    System::SharedPtr<NPC> granny;
    System::SharedPtr<NPC> theo;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> GrannyEnter();
    System::SharedPtr<System::Collections::IEnumerator> TheoEnter();
    System::SharedPtr<System::Collections::IEnumerator> MaddyTurnsRight();
    System::SharedPtr<System::Collections::IEnumerator> BadelineTurnsRight();
    System::SharedPtr<System::Collections::IEnumerator> BadelineTurnsLeft();
    System::SharedPtr<System::Collections::IEnumerator> WaitAbit();
    System::SharedPtr<System::Collections::IEnumerator> TurnToLeft();
    System::SharedPtr<System::Collections::IEnumerator> TheoRaiseFist();
    System::SharedPtr<System::Collections::IEnumerator> TheoStopTired();
    
};

} // namespace Celeste


