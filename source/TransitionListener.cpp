#include "TransitionListener.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2560227602u, ::Celeste::TransitionListener, ThisTypeBaseTypesInfo);

TransitionListener::TransitionListener() : Component(false, false)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TransitionListener::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::TransitionListener::OnInBegin", this->OnInBegin);
    result.Add("Celeste::TransitionListener::OnInEnd", this->OnInEnd);
    result.Add("Celeste::TransitionListener::OnIn", this->OnIn);
    result.Add("Celeste::TransitionListener::OnOutBegin", this->OnOutBegin);
    result.Add("Celeste::TransitionListener::OnOut", this->OnOut);
}
#endif

} // namespace Celeste
