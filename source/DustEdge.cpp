#include "DustEdge.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3606303832u, ::Celeste::DustEdge, ThisTypeBaseTypesInfo);

DustEdge::DustEdge(System::Action<> onRenderDust) : Component(false, true)
{
    this->RenderDust = onRenderDust;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DustEdge::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::DustEdge::RenderDust", this->RenderDust);
}
#endif

} // namespace Celeste
