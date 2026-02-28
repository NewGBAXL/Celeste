#pragma once

#include <system/shared_ptr.h>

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
} // namespace Graphics
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class MTexture;
class Scene;
class VirtualRenderTarget;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000366 RID: 870
class BloomRenderer : public Monocle::Renderer
{
    typedef BloomRenderer ThisType;
    typedef Monocle::Renderer BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float Strength;
    float Base;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> BlurredScreenToMask;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> AdditiveMaskToScreen;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> CutoutBlendstate;
    
    BloomRenderer();
    
    void Apply(System::SharedPtr<Monocle::VirtualRenderTarget> target, System::SharedPtr<Monocle::Scene> scene);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::MTexture> gradient;
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


