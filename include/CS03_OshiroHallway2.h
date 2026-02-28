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

// Token: 0x02000286 RID: 646
class CS03_OshiroHallway2 : public CutsceneEntity
{
    typedef CS03_OshiroHallway2 ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    
    CS03_OshiroHallway2(System::SharedPtr<Player> player, System::SharedPtr<NPC> oshiro);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS03_OshiroHallway2();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<NPC> oshiro;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    
};

} // namespace Celeste


