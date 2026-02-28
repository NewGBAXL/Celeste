#pragma once

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001BF RID: 447
class BreathingRumbler : public Monocle::Entity
{
    typedef BreathingRumbler ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float Strength;
    
    BreathingRumbler();
    
    void Update() override;
    
protected:

    virtual ~BreathingRumbler();
    
private:

    static const float MaxRumble;
    float currentRumble;
    
};

} // namespace Celeste


