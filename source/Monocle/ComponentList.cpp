#include "Monocle/ComponentList.h"

#include <system/scope_guard.h>
#include <system/linq/enumerable.h>
#include <system/exceptions.h>
#include <system/collections/hashset.h>

#include "Monocle/Entity.h"
#include "Monocle/Camera.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(1439880930u, ::Monocle::ComponentList, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::Entity> ComponentList::get_Entity()
{
    return pr_Entity;
}

void ComponentList::set_Entity(System::SharedPtr<Monocle::Entity> value)
{
    pr_Entity = value;
}

ComponentList::LockModes ComponentList::get_LockMode()
{
    return this->lockMode;
}

void ComponentList::set_LockMode(ComponentList::LockModes value)
{
    this->lockMode = value;
    if (this->toAdd->get_Count() > 0)
    {
        
        {
            auto component_enumerator = (this->toAdd)->GetEnumerator();
            while (component_enumerator->MoveNext())
            {
                auto&& component = component_enumerator->get_Current();
                
                if (!this->current->Contains(component))
                {
                    this->current->TryAdd(component);
                    this->components->Add(component);
                    component->Added(this->get_Entity());
                }
            }
        }
        this->adding->Clear();
        this->toAdd->Clear();
    }
    if (this->toRemove->get_Count() > 0)
    {
        
        {
            auto component2_enumerator = (this->toRemove)->GetEnumerator();
            while (component2_enumerator->MoveNext())
            {
                auto&& component2 = component2_enumerator->get_Current();
                
                if (this->current->Contains(component2))
                {
                    this->current->Remove(component2);
                    this->components->Remove(component2);
                    component2->Removed(this->get_Entity());
                }
            }
        }
        this->removing->Clear();
        this->toRemove->Clear();
    }
}

int32_t ComponentList::get_Count()
{
    return this->components->get_Count();
}

ComponentList::ComponentList(System::SharedPtr<Monocle::Entity> entity)
    : lockMode(((Monocle::ComponentList::LockModes)0))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_Entity(entity);
    this->components = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Component>>>();
    this->toAdd = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Component>>>();
    this->toRemove = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Component>>>();
    this->current = System::MakeObject<System::Collections::Generic::HashSet<System::SharedPtr<Component>>>();
    this->adding = System::MakeObject<System::Collections::Generic::HashSet<System::SharedPtr<Component>>>();
    this->removing = System::MakeObject<System::Collections::Generic::HashSet<System::SharedPtr<Component>>>();
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(ComponentList, CODEPORTING_ARGS(System::SharedPtr<Monocle::Entity> entity), CODEPORTING_ARGS(entity));

void ComponentList::Add(System::SharedPtr<Component> component)
{
    switch (this->lockMode)
    {
        case Monocle::ComponentList::LockModes::Open:
            if (!this->current->Contains(component))
            {
                this->current->TryAdd(component);
                this->components->Add(component);
                component->Added(this->get_Entity());
                return;
            }
            break;
        
        case Monocle::ComponentList::LockModes::Locked:
            if (!this->current->Contains(component) && !this->adding->Contains(component))
            {
                this->adding->TryAdd(component);
                this->toAdd->Add(component);
                return;
            }
            break;
        
        case Monocle::ComponentList::LockModes::Error:
            throw System::Exception(u"Cannot add or remove Entities at this time!");
        
        default: 
            return;
        
    }
}

void ComponentList::Remove(System::SharedPtr<Component> component)
{
    switch (this->lockMode)
    {
        case Monocle::ComponentList::LockModes::Open:
            if (this->current->Contains(component))
            {
                this->current->Remove(component);
                this->components->Remove(component);
                component->Removed(this->get_Entity());
                return;
            }
            break;
        
        case Monocle::ComponentList::LockModes::Locked:
            if (this->current->Contains(component) && !this->removing->Contains(component))
            {
                this->removing->TryAdd(component);
                this->toRemove->Add(component);
                return;
            }
            break;
        
        case Monocle::ComponentList::LockModes::Error:
            throw System::Exception(u"Cannot add or remove Entities at this time!");
        
        default: 
            return;
        
    }
}

void ComponentList::Add(System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Component>>> components)
{
    auto component_enumerator = (components)->GetEnumerator();
    while (component_enumerator->MoveNext())
    {
        auto&& component = component_enumerator->get_Current();
        
        this->Add(component);
    }
}

void ComponentList::Remove(System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Component>>> components)
{
    auto component_enumerator = (components)->GetEnumerator();
    while (component_enumerator->MoveNext())
    {
        auto&& component = component_enumerator->get_Current();
        
        this->Remove(component);
    }
}

void ComponentList::Add(const System::ArrayPtr<System::SharedPtr<Component>>& components)
{
    for (System::SharedPtr<Component> component : components)
    {
        this->Add(component);
    }
    
}

void ComponentList::Remove(const System::ArrayPtr<System::SharedPtr<Component>>& components)
{
    for (System::SharedPtr<Component> component : components)
    {
        this->Remove(component);
    }
    
}

System::SharedPtr<Component> ComponentList::idx_get(int32_t index)
{
    if (index < 0 || index >= this->components->get_Count())
    {
        throw System::IndexOutOfRangeException();
    }
    return this->components->idx_get(index);
}

System::SharedPtr<System::Collections::Generic::IEnumerator<System::SharedPtr<Component>>> ComponentList::GetEnumerator()
{
    return this->components->GetEnumerator();
}

System::ArrayPtr<System::SharedPtr<Component>> ComponentList::ToArray()
{
    return this->components->LINQ_ToArray<System::SharedPtr<Component> >();
}

void ComponentList::Update()
{
    this->set_LockMode(Monocle::ComponentList::LockModes::Locked);
    
    {
        auto component_enumerator = (this->components)->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            if (component->Active)
            {
                component->Update();
            }
        }
    }
    this->set_LockMode(Monocle::ComponentList::LockModes::Open);
}

void ComponentList::Render()
{
    this->set_LockMode(Monocle::ComponentList::LockModes::Error);
    
    {
        auto component_enumerator = (this->components)->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            if (component->Visible)
            {
                component->Render();
            }
        }
    }
    this->set_LockMode(Monocle::ComponentList::LockModes::Open);
}

void ComponentList::DebugRender(System::SharedPtr<Camera> camera)
{
    this->set_LockMode(Monocle::ComponentList::LockModes::Error);
    
    {
        auto component_enumerator = (this->components)->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            component->DebugRender(camera);
        }
    }
    this->set_LockMode(Monocle::ComponentList::LockModes::Open);
}

void ComponentList::HandleGraphicsReset()
{
    this->set_LockMode(Monocle::ComponentList::LockModes::Error);
    
    {
        auto component_enumerator = (this->components)->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            component->HandleGraphicsReset();
        }
    }
    this->set_LockMode(Monocle::ComponentList::LockModes::Open);
}

void ComponentList::HandleGraphicsCreate()
{
    this->set_LockMode(Monocle::ComponentList::LockModes::Error);
    
    {
        auto component_enumerator = (this->components)->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            component->HandleGraphicsCreate();
        }
    }
    this->set_LockMode(Monocle::ComponentList::LockModes::Open);
}

ComponentList::~ComponentList()
{
}

ComponentList::iterator ComponentList::begin() noexcept
{
    return this->components->begin();
}

ComponentList::iterator ComponentList::end() noexcept
{
    return this->components->end();
}

ComponentList::const_iterator ComponentList::begin() const noexcept
{
    return this->components->cbegin();
}

ComponentList::const_iterator ComponentList::end() const noexcept
{
    return this->components->cend();
}

ComponentList::const_iterator ComponentList::cbegin() const noexcept
{
    return this->components->cbegin();
}

ComponentList::const_iterator ComponentList::cend() const noexcept
{
    return this->components->cend();
}

ComponentList::virtualized_iterator* ComponentList::virtualizeBeginIterator()
{
    return this->components->virtualizeBeginIterator();
}

ComponentList::virtualized_iterator* ComponentList::virtualizeEndIterator()
{
    return this->components->virtualizeEndIterator();
}

ComponentList::virtualized_iterator* ComponentList::virtualizeBeginConstIterator() const
{
    return this->components->virtualizeBeginConstIterator();
}

ComponentList::virtualized_iterator* ComponentList::virtualizeEndConstIterator() const
{
    return this->components->virtualizeEndConstIterator();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ComponentList::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::ComponentList::pr_Entity", this->pr_Entity);
    result.Add("Monocle::ComponentList::components", this->components);
    result.Add("Monocle::ComponentList::toAdd", this->toAdd);
    result.Add("Monocle::ComponentList::toRemove", this->toRemove);
    result.Add("Monocle::ComponentList::current", this->current);
    result.Add("Monocle::ComponentList::adding", this->adding);
    result.Add("Monocle::ComponentList::removing", this->removing);
    result.Add("Monocle::ComponentList::lockMode", this->lockMode);
}
#endif

} // namespace Monocle
