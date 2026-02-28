#include "Monocle/Component.h"

#include "Monocle/Tracker.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(1171089796u, ::Monocle::Component, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::Entity> Component::get_Entity()
{
    return pr_Entity;
}

void Component::set_Entity(System::SharedPtr<Monocle::Entity> value)
{
    pr_Entity = value;
}

System::SharedPtr<Monocle::Scene> Component::get_Scene()
{
    if (this->get_Entity() == nullptr)
    {
        return nullptr;
    }
    return this->get_Entity()->get_Scene();
}

Component::Component(bool active, bool visible) : Active(false), Visible(false)
{
    this->Active = active;
    this->Visible = visible;
}

void Component::Added(System::SharedPtr<Monocle::Entity> entity)
{
    this->set_Entity(entity);
    if (this->get_Scene() != nullptr)
    {
        this->get_Scene()->get_Tracker()->ComponentAdded(System::MakeSharedPtr(this));
    }
}

void Component::Removed(System::SharedPtr<Monocle::Entity> entity)
{
    if (this->get_Scene() != nullptr)
    {
        this->get_Scene()->get_Tracker()->ComponentRemoved(System::MakeSharedPtr(this));
    }
    this->set_Entity(nullptr);
}

void Component::EntityAdded(System::SharedPtr<Monocle::Scene> scene)
{
    scene->get_Tracker()->ComponentAdded(System::MakeSharedPtr(this));
}

void Component::EntityRemoved(System::SharedPtr<Monocle::Scene> scene)
{
    scene->get_Tracker()->ComponentRemoved(System::MakeSharedPtr(this));
}

void Component::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
}

void Component::EntityAwake()
{
}

void Component::Update()
{
}

void Component::Render()
{
}

void Component::DebugRender(System::SharedPtr<Camera> camera)
{
}

void Component::HandleGraphicsReset()
{
}

void Component::HandleGraphicsCreate()
{
}

void Component::RemoveSelf()
{
    if (this->get_Entity() != nullptr)
    {
        this->get_Entity()->Remove(System::MakeSharedPtr(this));
    }
}

Component::~Component()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Component::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::Component::pr_Entity", this->pr_Entity);
}
#endif

} // namespace Monocle
