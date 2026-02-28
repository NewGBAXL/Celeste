#include "SeekerCollider.h"

#include "Monocle/Entity.h"
#include "Monocle/Collider.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1873260578u, ::Celeste::SeekerCollider, ThisTypeBaseTypesInfo);

SeekerCollider::SeekerCollider(System::Action<System::SharedPtr<Seeker>> onCollide, System::SharedPtr<Monocle::Collider> collider /* = nullptr*/)
    : Component(false, false)
{
    this->OnCollide = onCollide;
    this->Collider.reset();
}

void SeekerCollider::Check(System::SharedPtr<Seeker> seeker)
{
    if (this->OnCollide != nullptr)
    {
        System::SharedPtr<Monocle::Collider> collider = Monocle::Component::get_Entity()->get_Collider();
        if (this->Collider != nullptr)
        {
            Monocle::Component::get_Entity()->set_Collider(this->Collider);
        }
        if (seeker->CollideCheck(Monocle::Component::get_Entity()))
        {
            this->OnCollide(seeker);
        }
        Monocle::Component::get_Entity()->set_Collider(collider);
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SeekerCollider::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::SeekerCollider::OnCollide", this->OnCollide);
    result.Add("Celeste::SeekerCollider::Collider", this->Collider);
}
#endif

} // namespace Celeste
