#pragma once

#include <system/string.h>

#include "CutsceneEntity.h"

namespace Celeste
{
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

// Token: 0x02000222 RID: 546
class CS05_Entrance : public CutsceneEntity
{
    typedef CS05_Entrance ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    
    CS05_Entrance(System::SharedPtr<NPC> theo);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS05_Entrance();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<NPC> theo;
    System::SharedPtr<Player> player;
    Microsoft::Xna::Framework::Vector2 playerMoveTo;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> MaddyTurnsRight();
    System::SharedPtr<System::Collections::IEnumerator> TheoTurns();
    System::SharedPtr<System::Collections::IEnumerator> TheoLeaves();
    
};

} // namespace Celeste


