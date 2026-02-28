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

// Token: 0x02000166 RID: 358
class CS05_TheoPhone : public CutsceneEntity
{
    typedef CS05_TheoPhone ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CS05_TheoPhone(System::SharedPtr<Player> player, float targetX);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS05_TheoPhone();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    float targetX;
    
    System::SharedPtr<System::Collections::IEnumerator> Routine();
    System::SharedPtr<System::Collections::IEnumerator> WalkToPhone();
    System::SharedPtr<System::Collections::IEnumerator> StandBackUp();
    void RemovePhone();
    
};

} // namespace Celeste


