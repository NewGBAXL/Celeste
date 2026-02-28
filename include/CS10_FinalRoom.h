#pragma once

#include <system/shared_ptr.h>

#include "CutsceneEntity.h"

namespace Celeste
{
class BadelineDummy;
class Level;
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

// Token: 0x02000147 RID: 327
class CS10_FinalRoom : public CutsceneEntity
{
    typedef CS10_FinalRoom ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CS10_FinalRoom(System::SharedPtr<Player> player, bool first);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS10_FinalRoom();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<BadelineDummy> badeline;
    bool first;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> BadelineAppears();
    System::SharedPtr<System::Collections::IEnumerator> BadelineVanishes();
    
};

} // namespace Celeste


