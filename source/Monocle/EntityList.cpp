#include "Monocle/EntityList.h"

#include <system/scope_guard.h>
#include <system/math.h>
#include <system/linq/enumerable.h>
#include <system/exceptions.h>
#include <system/collections/hashset.h>
#include <functional>

#include "Monocle/Tracker.h"
#include "Monocle/TagLists.h"
#include "Monocle/Scene.h"
#include "Monocle/Pooler.h"
#include "Monocle/Engine.h"
#include "Monocle/Camera.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(2371379194u, ::Monocle::EntityList, ThisTypeBaseTypesInfo);

System::Comparison<System::SharedPtr<Entity>> EntityList::CompareDepth;

EntityList::__StaticConstructor__ EntityList::s_constructor__;

System::SharedPtr<Monocle::Scene> EntityList::get_Scene()
{
    return pr_Scene;
}

void EntityList::set_Scene(System::SharedPtr<Monocle::Scene> value)
{
    pr_Scene = value;
}

int32_t EntityList::get_Count()
{
    return this->entities->get_Count();
}

EntityList::EntityList(System::SharedPtr<Monocle::Scene> scene) : unsorted(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_Scene(scene);
    this->entities = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Entity>>>();
    this->toAdd = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Entity>>>();
    this->toAwake = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Entity>>>();
    this->toRemove = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Entity>>>();
    this->current = System::MakeObject<System::Collections::Generic::HashSet<System::SharedPtr<Entity>>>();
    this->adding = System::MakeObject<System::Collections::Generic::HashSet<System::SharedPtr<Entity>>>();
    this->removing = System::MakeObject<System::Collections::Generic::HashSet<System::SharedPtr<Entity>>>();
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(EntityList, CODEPORTING_ARGS(System::SharedPtr<Monocle::Scene> scene), CODEPORTING_ARGS(scene));

void EntityList::MarkUnsorted()
{
    this->unsorted = true;
}

void EntityList::UpdateLists()
{
    if (this->toAdd->get_Count() > 0)
    {
        for (int32_t i = 0; i < this->toAdd->get_Count(); i++)
        {
            System::SharedPtr<Entity> entity = this->toAdd->idx_get(i);
            if (!this->current->Contains(entity))
            {
                this->current->TryAdd(entity);
                this->entities->Add(entity);
                if (this->get_Scene() != nullptr)
                {
                    this->get_Scene()->get_TagLists()->EntityAdded(entity);
                    this->get_Scene()->get_Tracker()->EntityAdded(entity);
                    entity->Added(this->get_Scene());
                }
            }
        }
        this->unsorted = true;
    }
    if (this->toRemove->get_Count() > 0)
    {
        for (int32_t j = 0; j < this->toRemove->get_Count(); j++)
        {
            System::SharedPtr<Entity> entity2 = this->toRemove->idx_get(j);
            if (this->entities->Contains(entity2))
            {
                this->current->Remove(entity2);
                this->entities->Remove(entity2);
                if (this->get_Scene() != nullptr)
                {
                    entity2->Removed(this->get_Scene());
                    this->get_Scene()->get_TagLists()->EntityRemoved(entity2);
                    this->get_Scene()->get_Tracker()->EntityRemoved(entity2);
                    Engine::get_Pooler()->EntityRemoved(entity2);
                }
            }
        }
        this->toRemove->Clear();
        this->removing->Clear();
    }
    if (this->unsorted)
    {
        this->unsorted = false;
        this->entities->Sort(EntityList::CompareDepth, true);
    }
    if (this->toAdd->get_Count() > 0)
    {
        this->toAwake->AddRange(this->toAdd);
        this->toAdd->Clear();
        this->adding->Clear();
        
        {
            auto entity3_enumerator = (this->toAwake)->GetEnumerator();
            while (entity3_enumerator->MoveNext())
            {
                auto&& entity3 = entity3_enumerator->get_Current();
                
                if (entity3->get_Scene() == this->get_Scene())
                {
                    entity3->Awake(this->get_Scene());
                }
            }
        }
        this->toAwake->Clear();
    }
}

void EntityList::Add(System::SharedPtr<Entity> entity)
{
    if (!this->adding->Contains(entity) && !this->current->Contains(entity))
    {
        this->adding->TryAdd(entity);
        this->toAdd->Add(entity);
    }
}

void EntityList::Remove(System::SharedPtr<Entity> entity)
{
    if (!this->removing->Contains(entity) && this->current->Contains(entity))
    {
        this->removing->TryAdd(entity);
        this->toRemove->Add(entity);
    }
}

void EntityList::Add(System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> entities)
{
    auto entity_enumerator = (entities)->GetEnumerator();
    while (entity_enumerator->MoveNext())
    {
        auto&& entity = entity_enumerator->get_Current();
        
        this->Add(entity);
    }
}

void EntityList::Remove(System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> entities)
{
    auto entity_enumerator = (entities)->GetEnumerator();
    while (entity_enumerator->MoveNext())
    {
        auto&& entity = entity_enumerator->get_Current();
        
        this->Remove(entity);
    }
}

void EntityList::Add(const System::ArrayPtr<System::SharedPtr<Entity>>& entities)
{
    for (int32_t i = 0; i < entities->get_Length(); i++)
    {
        this->Add(entities[i]);
    }
}

void EntityList::Remove(const System::ArrayPtr<System::SharedPtr<Entity>>& entities)
{
    for (int32_t i = 0; i < entities->get_Length(); i++)
    {
        this->Remove(entities[i]);
    }
}

System::SharedPtr<Entity> EntityList::idx_get(int32_t index)
{
    if (index < 0 || index >= this->entities->get_Count())
    {
        throw System::IndexOutOfRangeException();
    }
    return this->entities->idx_get(index);
}

System::SharedPtr<System::Collections::Generic::IEnumerator<System::SharedPtr<Entity>>> EntityList::GetEnumerator()
{
    return this->entities->GetEnumerator();
}

System::ArrayPtr<System::SharedPtr<Entity>> EntityList::ToArray()
{
    return this->entities->LINQ_ToArray<System::SharedPtr<Entity> >();
}

bool EntityList::HasVisibleEntities(int32_t matchTags)
{
    
    {
        auto entity_enumerator = (this->entities)->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            if (entity->Visible && entity->TagCheck(matchTags))
            {
                return true;
            }
        }
    }
    return false;
}

void EntityList::Update()
{
    auto entity_enumerator = (this->entities)->GetEnumerator();
    while (entity_enumerator->MoveNext())
    {
        auto&& entity = entity_enumerator->get_Current();
        
        if (entity->Active)
        {
            entity->Update();
        }
    }
}

void EntityList::Render()
{
    auto entity_enumerator = (this->entities)->GetEnumerator();
    while (entity_enumerator->MoveNext())
    {
        auto&& entity = entity_enumerator->get_Current();
        
        if (entity->Visible)
        {
            entity->Render();
        }
    }
}

void EntityList::RenderOnly(int32_t matchTags)
{
    auto entity_enumerator = (this->entities)->GetEnumerator();
    while (entity_enumerator->MoveNext())
    {
        auto&& entity = entity_enumerator->get_Current();
        
        if (entity->Visible && entity->TagCheck(matchTags))
        {
            entity->Render();
        }
    }
}

void EntityList::RenderOnlyFullMatch(int32_t matchTags)
{
    auto entity_enumerator = (this->entities)->GetEnumerator();
    while (entity_enumerator->MoveNext())
    {
        auto&& entity = entity_enumerator->get_Current();
        
        if (entity->Visible && entity->TagFullCheck(matchTags))
        {
            entity->Render();
        }
    }
}

void EntityList::RenderExcept(int32_t excludeTags)
{
    auto entity_enumerator = (this->entities)->GetEnumerator();
    while (entity_enumerator->MoveNext())
    {
        auto&& entity = entity_enumerator->get_Current();
        
        if (entity->Visible && !entity->TagCheck(excludeTags))
        {
            entity->Render();
        }
    }
}

void EntityList::DebugRender(System::SharedPtr<Camera> camera)
{
    auto entity_enumerator = (this->entities)->GetEnumerator();
    while (entity_enumerator->MoveNext())
    {
        auto&& entity = entity_enumerator->get_Current();
        
        entity->DebugRender(camera);
    }
}

void EntityList::HandleGraphicsReset()
{
    auto entity_enumerator = (this->entities)->GetEnumerator();
    while (entity_enumerator->MoveNext())
    {
        auto&& entity = entity_enumerator->get_Current();
        
        entity->HandleGraphicsReset();
    }
}

void EntityList::HandleGraphicsCreate()
{
    auto entity_enumerator = (this->entities)->GetEnumerator();
    while (entity_enumerator->MoveNext())
    {
        auto&& entity = entity_enumerator->get_Current();
        
        entity->HandleGraphicsCreate();
    }
}

EntityList::__StaticConstructor__::__StaticConstructor__()
{
    CompareDepth = static_cast<std::function<int32_t(System::SharedPtr<Entity> a, System::SharedPtr<Entity> b)>>([](System::SharedPtr<Entity> a, System::SharedPtr<Entity> b) -> int32_t
    {
        return System::Math::Sign(b->actualDepth - a->actualDepth);
    });
}

EntityList::~EntityList()
{
}

EntityList::iterator EntityList::begin() noexcept
{
    return this->entities->begin();
}

EntityList::iterator EntityList::end() noexcept
{
    return this->entities->end();
}

EntityList::const_iterator EntityList::begin() const noexcept
{
    return this->entities->cbegin();
}

EntityList::const_iterator EntityList::end() const noexcept
{
    return this->entities->cend();
}

EntityList::const_iterator EntityList::cbegin() const noexcept
{
    return this->entities->cbegin();
}

EntityList::const_iterator EntityList::cend() const noexcept
{
    return this->entities->cend();
}

EntityList::virtualized_iterator* EntityList::virtualizeBeginIterator()
{
    return this->entities->virtualizeBeginIterator();
}

EntityList::virtualized_iterator* EntityList::virtualizeEndIterator()
{
    return this->entities->virtualizeEndIterator();
}

EntityList::virtualized_iterator* EntityList::virtualizeBeginConstIterator() const
{
    return this->entities->virtualizeBeginConstIterator();
}

EntityList::virtualized_iterator* EntityList::virtualizeEndConstIterator() const
{
    return this->entities->virtualizeEndConstIterator();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void EntityList::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::EntityList::pr_Scene", this->pr_Scene);
    result.Add("Monocle::EntityList::entities", this->entities);
    result.Add("Monocle::EntityList::toAdd", this->toAdd);
    result.Add("Monocle::EntityList::toAwake", this->toAwake);
    result.Add("Monocle::EntityList::toRemove", this->toRemove);
    result.Add("Monocle::EntityList::current", this->current);
    result.Add("Monocle::EntityList::adding", this->adding);
    result.Add("Monocle::EntityList::removing", this->removing);
}
#endif

} // namespace Monocle
