#pragma once

#include <system/object.h>

#include "Monocle/Renderer.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class BlendState;
class SamplerState;
} // namespace Graphics
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Scene;
class VirtualRenderTarget;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000218 RID: 536
class HiresRenderer : public Monocle::Renderer
{
    typedef HiresRenderer ThisType;
    typedef Monocle::Renderer BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::VirtualRenderTarget> get_Buffer();
    static bool get_DrawToBuffer();
    
    static void BeginRender(System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> blend = nullptr, System::SharedPtr<Microsoft::Xna::Framework::Graphics::SamplerState> sampler = nullptr);
    static void EndRender();
    void BeforeRender(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    virtual void RenderContent(System::SharedPtr<Monocle::Scene> scene);
    
};

} // namespace Celeste


