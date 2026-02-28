#pragma once

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000228 RID: 552
class SeekerEffectsController : public Monocle::Entity
{
    typedef SeekerEffectsController ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool enabled;
    
    SeekerEffectsController();
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~SeekerEffectsController();
    
private:

    float randomAnxietyOffset;
    
};

} // namespace Celeste


