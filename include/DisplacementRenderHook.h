#pragma once

#include <system/action.h>

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200018E RID: 398
class DisplacementRenderHook : public Monocle::Component
{
    typedef DisplacementRenderHook ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::Action<> RenderDisplacement;
    
    DisplacementRenderHook(System::Action<> render);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


