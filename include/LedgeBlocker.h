#pragma once

#include <system/func.h>

#include "Player.h"
#include "Monocle/Component.h"

namespace Celeste
{
class Player;
} // namespace Celeste
namespace Monocle
{
class Component;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002B8 RID: 696
class LedgeBlocker : public Monocle::Component
{
    typedef LedgeBlocker ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool Blocking;
    System::Func<System::SharedPtr<Player>, bool> BlockChecker;
    
    LedgeBlocker(System::Func<System::SharedPtr<Player>, bool> blockChecker = nullptr);
    
    bool HopBlockCheck(System::SharedPtr<Player> player);
    bool JumpThruBoostCheck(System::SharedPtr<Player> player);
    bool DashCorrectCheck(System::SharedPtr<Player> player);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


