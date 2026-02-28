#pragma once

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001EC RID: 492
class GameplayStats : public Monocle::Entity
{
    typedef GameplayStats ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float DrawLerp;
    
    GameplayStats();
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~GameplayStats();
    
};

} // namespace Celeste


