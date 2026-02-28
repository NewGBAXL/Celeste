#include "HoldableCollider.h"

#include "Monocle/Entity.h"
#include "Monocle/Collider.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1730752150u, ::Celeste::HoldableCollider, ThisTypeBaseTypesInfo);

HoldableCollider::HoldableCollider(System::Action<System::SharedPtr<Holdable>> onCollide, System::SharedPtr<Monocle::Collider> collider /* = nullptr*/)
    : Component(false, false)
{
    this->collider = collider;
    this->OnCollide = onCollide;
}

bool HoldableCollider::Check(System::SharedPtr<Holdable> holdable)
{
    System::SharedPtr<Collider> collider = Monocle::Component::get_Entity()->get_Collider();
    if (this->collider != nullptr)
    {
        Monocle::Component::get_Entity()->set_Collider(this->collider);
    }
    bool result = holdable->get_Entity()->CollideCheck(Monocle::Component::get_Entity());
    Monocle::Component::get_Entity()->set_Collider(collider);
    return result;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void HoldableCollider::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::HoldableCollider::OnCollide", this->OnCollide);
    result.Add("Celeste::HoldableCollider::collider", this->collider);
}
#endif

} // namespace Celeste
