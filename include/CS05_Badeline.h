#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

#include "CutsceneEntity.h"

namespace Celeste
{
class BadelineDummy;
class Level;
class NPC05_Badeline;
class Player;
} // namespace Celeste
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
class String;
} // namespace System

namespace Celeste {

// Token: 0x02000190 RID: 400
class CS05_Badeline : public CutsceneEntity
{
    typedef CS05_Badeline ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::String GetFlag(int32_t index);
    
    CS05_Badeline(System::SharedPtr<Player> player, System::SharedPtr<NPC05_Badeline> npc, System::SharedPtr<BadelineDummy> badeline, int32_t index);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS05_Badeline();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<NPC05_Badeline> npc;
    System::SharedPtr<BadelineDummy> badeline;
    int32_t index;
    bool moved;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> BadelineLeaves();
    
};

} // namespace Celeste


