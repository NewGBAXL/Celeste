#include "PostUpdateHook.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3618184277u, ::Celeste::PostUpdateHook, ThisTypeBaseTypesInfo);

PostUpdateHook::PostUpdateHook(System::Action<> onPostUpdate) : Component(false, false)
{
    this->OnPostUpdate = onPostUpdate;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PostUpdateHook::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::PostUpdateHook::OnPostUpdate", this->OnPostUpdate);
}
#endif

} // namespace Celeste
