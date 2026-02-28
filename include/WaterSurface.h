#pragma once

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000295 RID: 661
class WaterSurface : public Monocle::Entity
{
    typedef WaterSurface ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    void Update() override;
    void Render() override;
    
protected:

    virtual ~WaterSurface();
    
};

} // namespace Celeste


