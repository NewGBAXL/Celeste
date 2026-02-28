#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001D4 RID: 468
class GrabbyIcon : public Monocle::Entity
{
    typedef GrabbyIcon ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    GrabbyIcon();
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~GrabbyIcon();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool enabled;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    
};

} // namespace Celeste


