#include "PufferCollider.h"

#include "Monocle/Entity.h"
#include "Monocle/Collider.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3972572591u, ::Celeste::PufferCollider, ThisTypeBaseTypesInfo);

PufferCollider::PufferCollider(System::Action<System::SharedPtr<Puffer>> onCollide, System::SharedPtr<Monocle::Collider> collider /* = nullptr*/)
    : Component(false, false)
{
    this->OnCollide = onCollide;
    this->Collider.reset();
}

void PufferCollider::Check(System::SharedPtr<Puffer> puffer)
{
    if (this->OnCollide != nullptr)
    {
        System::SharedPtr<Monocle::Collider> collider = Monocle::Component::get_Entity()->get_Collider();
        if (this->Collider != nullptr)
        {
            Monocle::Component::get_Entity()->set_Collider(this->Collider);
        }
        if (puffer->CollideCheck(Monocle::Component::get_Entity()))
        {
            this->OnCollide(puffer);
        }
        Monocle::Component::get_Entity()->set_Collider(collider);
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PufferCollider::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::PufferCollider::OnCollide", this->OnCollide);
    result.Add("Celeste::PufferCollider::Collider", this->Collider);
}
#endif

} // namespace Celeste
