#include "Monocle/VirtualRenderTarget.h"

#include <system/scope_guard.h>

#include "Monocle/VirtualContent.h"
#include "Monocle/Engine.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(676759705u, ::Monocle::VirtualRenderTarget, ThisTypeBaseTypesInfo);

bool VirtualRenderTarget::get_Depth()
{
    return pr_Depth;
}

void VirtualRenderTarget::set_Depth(bool value)
{
    pr_Depth = value;
}

bool VirtualRenderTarget::get_Preserve()
{
    return pr_Preserve;
}

void VirtualRenderTarget::set_Preserve(bool value)
{
    pr_Preserve = value;
}

bool VirtualRenderTarget::get_IsDisposed()
{
    return this->Target == nullptr || this->Target->get_IsDisposed() || this->Target->get_GraphicsDevice()->get_IsDisposed();
}

Microsoft::Xna::Framework::Rectangle VirtualRenderTarget::get_Bounds()
{
    return this->Target->get_Bounds();
}

VirtualRenderTarget::VirtualRenderTarget(System::String name, int32_t width, int32_t height, int32_t multiSampleCount, bool depth, bool preserve)
    : pr_Depth(false), pr_Preserve(false), MultiSampleCount(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::VirtualAsset::set_Name(name);
    Monocle::VirtualAsset::set_Width(width);
    Monocle::VirtualAsset::set_Height(height);
    this->MultiSampleCount = multiSampleCount;
    this->set_Depth(depth);
    this->set_Preserve(preserve);
    this->Reload();
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(VirtualRenderTarget, CODEPORTING_ARGS(System::String name, int32_t width, int32_t height, int32_t multiSampleCount, bool depth, bool preserve), CODEPORTING_ARGS(name,width,height,multiSampleCount,depth,preserve));

void VirtualRenderTarget::Unload()
{
    if (this->Target != nullptr && !this->Target->get_IsDisposed())
    {
        this->Target->Dispose();
    }
}

void VirtualRenderTarget::Reload()
{
    this->Unload();
    this->Target = System::MakeObject<Microsoft::Xna::Framework::Graphics::RenderTarget2D>(Engine::get_Instance()->get_GraphicsDevice(), Monocle::VirtualAsset::get_Width(), Monocle::VirtualAsset::get_Height(), false, Microsoft::Xna::Framework::Graphics::SurfaceFormat::Color, this->get_Depth() ? Microsoft::Xna::Framework::Graphics::DepthFormat::Depth24Stencil8 : Microsoft::Xna::Framework::Graphics::DepthFormat::None, this->MultiSampleCount, this->get_Preserve() ? Microsoft::Xna::Framework::Graphics::RenderTargetUsage::PreserveContents : Microsoft::Xna::Framework::Graphics::RenderTargetUsage::DiscardContents);
}

void VirtualRenderTarget::Dispose()
{
    this->Unload();
    this->Target.reset();
    VirtualContent::Remove(System::MakeSharedPtr(this));
}

System::SharedPtr<Microsoft::Xna::Framework::Graphics::RenderTarget2D> VirtualRenderTarget::to_RenderTarget2D(System::SharedPtr<VirtualRenderTarget> target)
{
    return target->Target;
}

VirtualRenderTarget::~VirtualRenderTarget()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void VirtualRenderTarget::GetSharedMembers(System::Object::shared_members_type& result) const
{
    VirtualAsset::GetSharedMembers(result);
    
    result.Add("Monocle::VirtualRenderTarget::Target", this->Target);
}
#endif

} // namespace Monocle
