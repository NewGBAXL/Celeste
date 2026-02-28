#include "CustomBloom.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2720168777u, ::Celeste::CustomBloom, ThisTypeBaseTypesInfo);

CustomBloom::CustomBloom(System::Action<> onRenderBloom) : Component(false, true)
{
    this->OnRenderBloom = onRenderBloom;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CustomBloom::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::CustomBloom::OnRenderBloom", this->OnRenderBloom);
}
#endif

} // namespace Celeste
