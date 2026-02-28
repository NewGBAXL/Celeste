#pragma once

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002CF RID: 719
class OldSiteChaseMusicHandler : public Monocle::Entity
{
    typedef OldSiteChaseMusicHandler ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    OldSiteChaseMusicHandler();
    
    void Update() override;
    
protected:

    virtual ~OldSiteChaseMusicHandler();
    
};

} // namespace Celeste


