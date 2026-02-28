#include "MirrorSurface.h"

#include "Monocle/Calc.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1351300453u, ::Celeste::MirrorSurface, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Vector2 MirrorSurface::get_ReflectionOffset()
{
    return this->reflectionOffset;
}

void MirrorSurface::set_ReflectionOffset(Microsoft::Xna::Framework::Vector2 value)
{
    this->reflectionOffset = value;
    this->set_ReflectionColor(Microsoft::Xna::Framework::Color(0.5f + Calc::Clamp(this->reflectionOffset.X / 32.f, -1.f, 1.f) * 0.5f, 0.5f + Calc::Clamp(this->reflectionOffset.Y / 32.f, -1.f, 1.f) * 0.5f, 0.f, 1.f));
}

Microsoft::Xna::Framework::Color MirrorSurface::get_ReflectionColor()
{
    return pr_ReflectionColor;
}

void MirrorSurface::set_ReflectionColor(Microsoft::Xna::Framework::Color value)
{
    pr_ReflectionColor = value;
}

MirrorSurface::MirrorSurface(System::Action<> onRender /* = nullptr*/) : Component(false, true)
{
    this->OnRender = onRender;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MirrorSurface::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::MirrorSurface::OnRender", this->OnRender);
    result.Add("Celeste::MirrorSurface::pr_ReflectionColor", this->pr_ReflectionColor);
    result.Add("Celeste::MirrorSurface::reflectionOffset", this->reflectionOffset);
}
#endif

} // namespace Celeste
