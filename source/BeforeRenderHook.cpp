#include "BeforeRenderHook.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1253147809u, ::Celeste::BeforeRenderHook, ThisTypeBaseTypesInfo);

BeforeRenderHook::BeforeRenderHook(System::Action<> callback) : Component(false, true)
{
    this->Callback = callback;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BeforeRenderHook::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::BeforeRenderHook::Callback", this->Callback);
}
#endif

} // namespace Celeste
