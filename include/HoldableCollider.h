#pragma once

#include <system/object.h>
#include <system/action.h>

#include "Monocle/Component.h"
#include "Holdable.h"

namespace Celeste
{
class Holdable;
} // namespace Celeste
namespace Monocle
{
class Collider;
class Component;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200021E RID: 542
class HoldableCollider : public Monocle::Component
{
    typedef HoldableCollider ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::Action<System::SharedPtr<Holdable>> OnCollide;
    
    HoldableCollider(System::Action<System::SharedPtr<Holdable>> onCollide, System::SharedPtr<Monocle::Collider> collider = nullptr);
    
    bool Check(System::SharedPtr<Holdable> holdable);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Collider> collider;
    
};

} // namespace Celeste


