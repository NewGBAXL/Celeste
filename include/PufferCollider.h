#pragma once

#include "Puffer.h"
#include "Monocle/Component.h"

namespace Monocle
{
class Collider;
class Component;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200015B RID: 347
class PufferCollider : public Monocle::Component
{
    typedef PufferCollider ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::Action<System::SharedPtr<Puffer>> OnCollide;
    System::SharedPtr<Monocle::Collider> Collider;
    
    PufferCollider(System::Action<System::SharedPtr<Puffer>> onCollide, System::SharedPtr<Monocle::Collider> collider = nullptr);
    
    void Check(System::SharedPtr<Puffer> puffer);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


