#pragma once

#include "HiresRenderer.h"

namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000312 RID: 786
class HudRenderer : public HiresRenderer
{
    typedef HudRenderer ThisType;
    typedef HiresRenderer BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float BackgroundFade;
    
    void RenderContent(System::SharedPtr<Monocle::Scene> scene) override;
    
    HudRenderer();
    
};

} // namespace Celeste


