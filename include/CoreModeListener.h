#pragma once

#include <system/action.h>

#include "Session.h"
#include "Monocle/Component.h"

namespace Celeste
{
class Session;
} // namespace Celeste
namespace Monocle
{
class Component;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000155 RID: 341
class CoreModeListener : public Monocle::Component
{
    typedef CoreModeListener ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::Action<Session::CoreModes> OnChange;
    
    CoreModeListener(System::Action<Session::CoreModes> onChange);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


