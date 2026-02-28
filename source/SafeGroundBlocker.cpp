#include "SafeGroundBlocker.h"

#include "Player.h"
#include "Monocle/Entity.h"
#include "Monocle/Collider.h"
#include "Monocle/Camera.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3648732765u, ::Celeste::SafeGroundBlocker, ThisTypeBaseTypesInfo);

SafeGroundBlocker::SafeGroundBlocker(System::SharedPtr<Monocle::Collider> checkWith /* = nullptr*/)
    : Component(false, false), Blocking(true)
{
    this->CheckWith = checkWith;
}

bool SafeGroundBlocker::Check(System::SharedPtr<Player> player)
{
    if (!this->Blocking)
    {
        return false;
    }
    System::SharedPtr<Collider> collider = Monocle::Component::get_Entity()->get_Collider();
    if (this->CheckWith != nullptr)
    {
        Monocle::Component::get_Entity()->set_Collider(this->CheckWith);
    }
    bool result = player->CollideCheck(Monocle::Component::get_Entity());
    Monocle::Component::get_Entity()->set_Collider(collider);
    return result;
}

void SafeGroundBlocker::DebugRender(System::SharedPtr<Monocle::Camera> camera)
{
    System::SharedPtr<Collider> collider = Monocle::Component::get_Entity()->get_Collider();
    if (this->CheckWith != nullptr)
    {
        Monocle::Component::get_Entity()->set_Collider(this->CheckWith);
    }
    Monocle::Component::get_Entity()->get_Collider()->Render(camera, Microsoft::Xna::Framework::Color::get_Aqua());
    Monocle::Component::get_Entity()->set_Collider(collider);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SafeGroundBlocker::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::SafeGroundBlocker::CheckWith", this->CheckWith);
}
#endif

} // namespace Celeste
