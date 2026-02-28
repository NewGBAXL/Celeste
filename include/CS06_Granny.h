#pragma once

#include <system/string.h>
#include <cstdint>

#include "CutsceneEntity.h"

namespace Celeste
{
class Level;
class NPC06_Granny;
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

// Token: 0x02000195 RID: 405
class CS06_Granny : public CutsceneEntity
{
    typedef CS06_Granny ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String FlagPrefix;
    
    CS06_Granny(System::SharedPtr<NPC06_Granny> granny, System::SharedPtr<Player> player, int32_t index);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS06_Granny();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<NPC06_Granny> granny;
    System::SharedPtr<Player> player;
    float startX;
    int32_t index;
    bool firstLaugh;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> ZoomIn();
    System::SharedPtr<System::Collections::IEnumerator> Laughs();
    System::SharedPtr<System::Collections::IEnumerator> StopLaughing();
    System::SharedPtr<System::Collections::IEnumerator> MaddyWalksLeft();
    System::SharedPtr<System::Collections::IEnumerator> MaddyWalksRight();
    System::SharedPtr<System::Collections::IEnumerator> WaitABit();
    System::SharedPtr<System::Collections::IEnumerator> MaddyTurnsRight();
    
};

} // namespace Celeste


