#include "StaticMover.h"

#include "Monocle/Entity.h"

namespace System
{
template <typename> class SmartPtr;
} // namespace System


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(435208938u, ::Celeste::StaticMover, ThisTypeBaseTypesInfo);

StaticMover::StaticMover() : Component(false, false)
{
}

void StaticMover::Destroy()
{
    if (this->OnDestroy != nullptr)
    {
        this->OnDestroy();
        return;
    }
    Monocle::Component::get_Entity()->RemoveSelf();
}

void StaticMover::Shake(Microsoft::Xna::Framework::Vector2 amount)
{
    if (this->OnShake != nullptr)
    {
        this->OnShake(amount);
    }
}

void StaticMover::Move(Microsoft::Xna::Framework::Vector2 amount)
{
    if (this->OnMove != nullptr)
    {
        this->OnMove(amount);
        return;
    }
    Monocle::Component::get_Entity()->Position += amount;
}

bool StaticMover::IsRiding(System::SharedPtr<Solid> solid)
{
    return this->SolidChecker != nullptr && this->SolidChecker(solid);
}

bool StaticMover::IsRiding(System::SharedPtr<JumpThru> jumpThru)
{
    return this->JumpThruChecker != nullptr && this->JumpThruChecker(jumpThru);
}

void StaticMover::TriggerPlatform()
{
    if (this->Platform != nullptr)
    {
        this->Platform->OnStaticMoverTrigger(System::MakeSharedPtr(this));
    }
}

void StaticMover::Disable()
{
    if (this->OnDisable != nullptr)
    {
        this->OnDisable();
        return;
    }
    Monocle::Component::get_Entity()->Active = (Monocle::Component::get_Entity()->Visible = (Monocle::Component::get_Entity()->Collidable = false));
}

void StaticMover::Enable()
{
    if (this->OnEnable != nullptr)
    {
        this->OnEnable();
        return;
    }
    Monocle::Component::get_Entity()->Active = (Monocle::Component::get_Entity()->Visible = (Monocle::Component::get_Entity()->Collidable = true));
}

StaticMover::~StaticMover()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void StaticMover::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::StaticMover::SolidChecker", this->SolidChecker);
    result.Add("Celeste::StaticMover::JumpThruChecker", this->JumpThruChecker);
    result.Add("Celeste::StaticMover::OnMove", this->OnMove);
    result.Add("Celeste::StaticMover::OnShake", this->OnShake);
    result.Add("Celeste::StaticMover::OnAttach", this->OnAttach);
    result.Add("Celeste::StaticMover::OnDestroy", this->OnDestroy);
    result.Add("Celeste::StaticMover::OnDisable", this->OnDisable);
    result.Add("Celeste::StaticMover::OnEnable", this->OnEnable);
    result.Add("Celeste::StaticMover::Platform", this->Platform);
}
#endif

} // namespace Celeste
