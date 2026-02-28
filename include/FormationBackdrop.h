#pragma once

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200022E RID: 558
class FormationBackdrop : public Monocle::Entity
{
    typedef FormationBackdrop ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool Display;
    float Alpha;
    
    FormationBackdrop();
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~FormationBackdrop();
    
private:

    bool wasDisplayed;
    float fade;
    
};

} // namespace Celeste


