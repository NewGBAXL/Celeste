#pragma once

#include <system/object.h>

#include "Monocle/Component.h"

namespace Celeste
{
class Player;
} // namespace Celeste
namespace Monocle
{
class Camera;
class Collider;
class Component;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002BA RID: 698
class SafeGroundBlocker : public Monocle::Component
{
    typedef SafeGroundBlocker ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool Blocking;
    System::SharedPtr<Monocle::Collider> CheckWith;
    
    SafeGroundBlocker(System::SharedPtr<Monocle::Collider> checkWith = nullptr);
    
    bool Check(System::SharedPtr<Player> player);
    void DebugRender(System::SharedPtr<Monocle::Camera> camera) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


