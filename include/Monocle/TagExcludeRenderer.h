#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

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
class Effect;
class SamplerState;
} // namespace Graphics
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Camera;
class Scene;
} // namespace Monocle

namespace Monocle {

// Token: 0x0200011D RID: 285
class TagExcludeRenderer : public Renderer
{
    typedef TagExcludeRenderer ThisType;
    typedef Renderer BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> BlendState;
    System::SharedPtr<Microsoft::Xna::Framework::Graphics::SamplerState> SamplerState;
    System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> Effect;
    System::SharedPtr<Monocle::Camera> Camera;
    int32_t ExcludeTag;
    
    TagExcludeRenderer(int32_t excludeTag);
    
    void BeforeRender(System::SharedPtr<Scene> scene) override;
    void Render(System::SharedPtr<Scene> scene) override;
    void AfterRender(System::SharedPtr<Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Monocle


