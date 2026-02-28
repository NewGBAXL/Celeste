#include "DashListener.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1841056015u, ::Celeste::DashListener, ThisTypeBaseTypesInfo);

DashListener::DashListener() : Component(false, false)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DashListener::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::DashListener::OnDash", this->OnDash);
    result.Add("Celeste::DashListener::OnSet", this->OnSet);
}
#endif

} // namespace Celeste
