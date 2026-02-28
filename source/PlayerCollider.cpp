#include "PlayerCollider.h"

#include "Monocle/StateMachine.h"
#include "Monocle/Entity.h"
#include "Monocle/Collider.h"
#include "Monocle/Camera.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(399311742u, ::Celeste::PlayerCollider, ThisTypeBaseTypesInfo);

PlayerCollider::PlayerCollider(System::Action<System::SharedPtr<Player>> onCollide, System::SharedPtr<Monocle::Collider> collider /* = nullptr*/, System::SharedPtr<Monocle::Collider> featherCollider /* = nullptr*/)
    : Component(false, false)
{
    this->OnCollide = onCollide;
    this->Collider = collider;
    this->FeatherCollider = featherCollider;
}

bool PlayerCollider::Check(System::SharedPtr<Player> player)
{
    System::SharedPtr<Monocle::Collider> collider = this->Collider;
    if (this->FeatherCollider != nullptr && player->StateMachine->get_State() == 19)
    {
        collider = this->FeatherCollider;
    }
    if (collider == nullptr)
    {
        if (player->CollideCheck(Monocle::Component::get_Entity()))
        {
            this->OnCollide(player);
            return true;
        }
        return false;
    }
    else
    {
        System::SharedPtr<Monocle::Collider> collider2 = Monocle::Component::get_Entity()->get_Collider();
        Monocle::Component::get_Entity()->set_Collider(collider);
        bool flag = player->CollideCheck(Monocle::Component::get_Entity());
        Monocle::Component::get_Entity()->set_Collider(collider2);
        if (flag)
        {
            this->OnCollide(player);
            return true;
        }
        return false;
    }
}

void PlayerCollider::DebugRender(System::SharedPtr<Monocle::Camera> camera)
{
    if (this->Collider != nullptr)
    {
        System::SharedPtr<Monocle::Collider> collider = Monocle::Component::get_Entity()->get_Collider();
        Monocle::Component::get_Entity()->set_Collider(this->Collider);
        this->Collider->Render(camera, Microsoft::Xna::Framework::Color::get_HotPink());
        Monocle::Component::get_Entity()->set_Collider(collider);
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PlayerCollider::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::PlayerCollider::OnCollide", this->OnCollide);
    result.Add("Celeste::PlayerCollider::Collider", this->Collider);
    result.Add("Celeste::PlayerCollider::FeatherCollider", this->FeatherCollider);
}
#endif

} // namespace Celeste
