#pragma once

#include "Seeker.h"
#include "Monocle/Component.h"

namespace Monocle
{
class Collider;
class Component;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200015C RID: 348
class SeekerCollider : public Monocle::Component
{
    typedef SeekerCollider ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::Action<System::SharedPtr<Seeker>> OnCollide;
    System::SharedPtr<Monocle::Collider> Collider;
    
    SeekerCollider(System::Action<System::SharedPtr<Seeker>> onCollide, System::SharedPtr<Monocle::Collider> collider = nullptr);
    
    void Check(System::SharedPtr<Seeker> seeker);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


