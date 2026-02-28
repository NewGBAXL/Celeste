#pragma once

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200021D RID: 541
class MirrorReflection : public Monocle::Component
{
    typedef MirrorReflection ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool IgnoreEntityVisible;
    bool IsRendering;
    
    MirrorReflection();
    
};

} // namespace Celeste


