#pragma once

#include <system/string.h>

#include "CutsceneEntity.h"

namespace Celeste
{
class Level;
class NPC04_Granny;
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

// Token: 0x0200028A RID: 650
class CS04_Granny : public CutsceneEntity
{
    typedef CS04_Granny ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    
    CS04_Granny(System::SharedPtr<NPC04_Granny> granny, System::SharedPtr<Player> player);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS04_Granny();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<NPC04_Granny> granny;
    System::SharedPtr<Player> player;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> Laughs();
    System::SharedPtr<System::Collections::IEnumerator> StopLaughing();
    System::SharedPtr<System::Collections::IEnumerator> WaitABeat();
    System::SharedPtr<System::Collections::IEnumerator> ZoomIn();
    System::SharedPtr<System::Collections::IEnumerator> MaddyTurnsAround();
    System::SharedPtr<System::Collections::IEnumerator> MaddyApproaches();
    System::SharedPtr<System::Collections::IEnumerator> MaddyWalksPastGranny();
    
};

} // namespace Celeste


