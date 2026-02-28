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

// Token: 0x0200016E RID: 366
class CS07_Ending : public CutsceneEntity
{
    typedef CS07_Ending ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CS07_Ending(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 target);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS07_Ending();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<BadelineDummy> badeline;
    Microsoft::Xna::Framework::Vector2 target;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> WaitABit();
    System::SharedPtr<System::Collections::IEnumerator> SitDown();
    System::SharedPtr<System::Collections::IEnumerator> BadelineApproaches();
    
};

} // namespace Celeste


