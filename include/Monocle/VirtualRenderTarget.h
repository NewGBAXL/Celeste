#pragma once

#include <system/shared_ptr.h>

#include "Monocle/VirtualAsset.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class RenderTarget2D;
} // namespace Graphics
class Rectangle;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class VirtualContent;
} // namespace Monocle
namespace System
{
class String;
} // namespace System

namespace Monocle {

// Token: 0x0200013C RID: 316
class VirtualRenderTarget : public VirtualAsset
{
    typedef VirtualRenderTarget ThisType;
    typedef VirtualAsset BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend class VirtualContent;
    
public:

    bool get_Depth();
    bool get_Preserve();
    bool get_IsDisposed();
    Microsoft::Xna::Framework::Rectangle get_Bounds();
    
    System::SharedPtr<Microsoft::Xna::Framework::Graphics::RenderTarget2D> Target;
    int32_t MultiSampleCount;
    
    void Dispose() override;
    
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::RenderTarget2D> to_RenderTarget2D(System::SharedPtr<VirtualRenderTarget> target);
    
protected:

    VirtualRenderTarget(System::String name, int32_t width, int32_t height, int32_t multiSampleCount, bool depth, bool preserve);
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(VirtualRenderTarget, CODEPORTING_ARGS(System::String name, int32_t width, int32_t height, int32_t multiSampleCount, bool depth, bool preserve));
    void Unload() override;
    void Reload() override;
    
    virtual ~VirtualRenderTarget();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_Depth;
    
    void set_Depth(bool value);
    
    bool pr_Preserve;
    
    void set_Preserve(bool value);
    
};

} // namespace Monocle


