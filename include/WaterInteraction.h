#pragma once

#include <system/shared_ptr.h>
#include <system/func.h>

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class ParticleType;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200015E RID: 350
class WaterInteraction : public Monocle::Component
{
    typedef WaterInteraction ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Drip;
    System::Func<bool> IsDashing;
    float DrippingTimer;
    float DrippingOffset;
    
    WaterInteraction(System::Func<bool> isDashing);
    
    void Update() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


