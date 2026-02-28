#pragma once

#include <system/shared_ptr.h>

#include "CutsceneEntity.h"

namespace Celeste
{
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

// Token: 0x0200016D RID: 365
class CS08_EnterDoor : public CutsceneEntity
{
    typedef CS08_EnterDoor ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CS08_EnterDoor(System::SharedPtr<Player> player, float targetX);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS08_EnterDoor();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    float targetX;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    
};

} // namespace Celeste


