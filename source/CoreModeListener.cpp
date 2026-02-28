#include "CoreModeListener.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2137613439u, ::Celeste::CoreModeListener, ThisTypeBaseTypesInfo);

CoreModeListener::CoreModeListener(System::Action<Session::CoreModes> onChange) : Component(false, false)
{
    this->OnChange = onChange;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CoreModeListener::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::CoreModeListener::OnChange", this->OnChange);
}
#endif

} // namespace Celeste
