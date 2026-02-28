#include "DisplacementRenderHook.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3843694681u, ::Celeste::DisplacementRenderHook, ThisTypeBaseTypesInfo);

DisplacementRenderHook::DisplacementRenderHook(System::Action<> render) : Component(false, true)
{
    this->RenderDisplacement = render;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DisplacementRenderHook::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::DisplacementRenderHook::RenderDisplacement", this->RenderDisplacement);
}
#endif

} // namespace Celeste
