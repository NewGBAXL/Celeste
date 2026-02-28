#include "Monocle/Scene.h"

#include <system/scope_guard.h>

#include "Monocle/TagLists.h"
#include "Monocle/RendererList.h"
#include "Monocle/Renderer.h"
#include "Monocle/EntityList.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(4173696915u, ::Monocle::Scene, ThisTypeBaseTypesInfo);

bool Scene::get_Focused()
{
    return pr_Focused;
}

void Scene::set_Focused(bool value)
{
    pr_Focused = value;
}

System::SharedPtr<EntityList> Scene::get_Entities()
{
    return pr_Entities;
}

void Scene::set_Entities(System::SharedPtr<EntityList> value)
{
    pr_Entities = value;
}

System::SharedPtr<Monocle::TagLists> Scene::get_TagLists()
{
    return pr_TagLists;
}

void Scene::set_TagLists(System::SharedPtr<Monocle::TagLists> value)
{
    pr_TagLists = value;
}

System::SharedPtr<Monocle::RendererList> Scene::get_RendererList()
{
    return pr_RendererList;
}

void Scene::set_RendererList(System::SharedPtr<Monocle::RendererList> value)
{
    pr_RendererList = value;
}

System::SharedPtr<Entity> Scene::get_HelperEntity()
{
    return pr_HelperEntity;
}

void Scene::set_HelperEntity(System::SharedPtr<Entity> value)
{
    pr_HelperEntity = value;
}

System::SharedPtr<Monocle::Tracker> Scene::get_Tracker()
{
    return pr_Tracker;
}

void Scene::set_Tracker(System::SharedPtr<Monocle::Tracker> value)
{
    pr_Tracker = value;
}

Scene::Scene() : pr_Focused(false), Paused(false), TimeActive(0), RawTimeActive(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_Tracker(System::MakeObject<Monocle::Tracker>());
    this->set_Entities(EntityList::MakeObject(System::MakeSharedPtr(this)));
    this->set_TagLists(Monocle::TagLists::MakeObject());
    this->set_RendererList(Monocle::RendererList::MakeObject(System::MakeSharedPtr(this)));
    this->actualDepthLookup = System::MakeObject<System::Collections::Generic::Dictionary<int32_t, double>>();
    this->set_HelperEntity(System::MakeObject<Entity>());
    this->get_Entities()->Add(this->get_HelperEntity());
}

void Scene::Begin()
{
    this->set_Focused(true);
    
    {
        auto entity_enumerator = (this->get_Entities())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            entity->SceneBegin(System::MakeSharedPtr(this));
        }
    }
}

void Scene::End()
{
    this->set_Focused(false);
    
    {
        auto entity_enumerator = (this->get_Entities())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            entity->SceneEnd(System::MakeSharedPtr(this));
        }
    }
}

void Scene::BeforeUpdate()
{
    if (!this->Paused)
    {
        this->TimeActive += Engine::get_DeltaTime();
    }
    this->RawTimeActive += Engine::get_RawDeltaTime();
    this->get_Entities()->UpdateLists();
    this->get_TagLists()->UpdateLists();
    this->get_RendererList()->UpdateLists();
}

void Scene::Update()
{
    if (!this->Paused)
    {
        this->get_Entities()->Update();
        this->get_RendererList()->Update();
    }
}

void Scene::AfterUpdate()
{
    if (this->OnEndOfFrame != nullptr)
    {
        this->OnEndOfFrame();
        this->OnEndOfFrame = nullptr;
    }
}

void Scene::BeforeRender()
{
    this->get_RendererList()->BeforeRender();
}

void Scene::Render()
{
    this->get_RendererList()->Render();
}

void Scene::AfterRender()
{
    this->get_RendererList()->AfterRender();
}

void Scene::HandleGraphicsReset()
{
    this->get_Entities()->HandleGraphicsReset();
}

void Scene::HandleGraphicsCreate()
{
    this->get_Entities()->HandleGraphicsCreate();
}

void Scene::GainFocus()
{
}

void Scene::LoseFocus()
{
}

bool Scene::OnInterval(float interval)
{
    return (int32_t)((this->TimeActive - Engine::get_DeltaTime()) / interval) < (int32_t)(this->TimeActive / interval);
}

bool Scene::OnInterval(float interval, float offset)
{
    return System::Math::Floor((double)((this->TimeActive - offset - Engine::get_DeltaTime()) / interval)) < System::Math::Floor((double)((this->TimeActive - offset) / interval));
}

bool Scene::BetweenInterval(float interval)
{
    return Calc::BetweenInterval(this->TimeActive, interval);
}

bool Scene::OnRawInterval(float interval)
{
    return (int32_t)((this->RawTimeActive - Engine::get_RawDeltaTime()) / interval) < (int32_t)(this->RawTimeActive / interval);
}

bool Scene::OnRawInterval(float interval, float offset)
{
    return System::Math::Floor((double)((this->RawTimeActive - offset - Engine::get_RawDeltaTime()) / interval)) < System::Math::Floor((double)((this->RawTimeActive - offset) / interval));
}

bool Scene::BetweenRawInterval(float interval)
{
    return Calc::BetweenInterval(this->RawTimeActive, interval);
}

bool Scene::CollideCheck(Microsoft::Xna::Framework::Vector2 point, int32_t tag)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_TagLists()->idx_get(tag);
    for (int32_t i = 0; i < list->get_Count(); i++)
    {
        if (list->idx_get(i)->Collidable && list->idx_get(i)->CollidePoint(point))
        {
            return true;
        }
    }
    return false;
}

bool Scene::CollideCheck(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, int32_t tag)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_TagLists()->idx_get(tag);
    for (int32_t i = 0; i < list->get_Count(); i++)
    {
        if (list->idx_get(i)->Collidable && list->idx_get(i)->CollideLine(from, to))
        {
            return true;
        }
    }
    return false;
}

bool Scene::CollideCheck(Microsoft::Xna::Framework::Rectangle rect, int32_t tag)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_TagLists()->idx_get(tag);
    for (int32_t i = 0; i < list->get_Count(); i++)
    {
        if (list->idx_get(i)->Collidable && list->idx_get(i)->CollideRect(rect))
        {
            return true;
        }
    }
    return false;
}

bool Scene::CollideCheck(Microsoft::Xna::Framework::Rectangle rect, System::SharedPtr<Entity> entity)
{
    return entity->Collidable && entity->CollideRect(rect);
}

System::SharedPtr<Entity> Scene::CollideFirst(Microsoft::Xna::Framework::Vector2 point, int32_t tag)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_TagLists()->idx_get(tag);
    for (int32_t i = 0; i < list->get_Count(); i++)
    {
        if (list->idx_get(i)->Collidable && list->idx_get(i)->CollidePoint(point))
        {
            return list->idx_get(i);
        }
    }
    return nullptr;
}

System::SharedPtr<Entity> Scene::CollideFirst(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, int32_t tag)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_TagLists()->idx_get(tag);
    for (int32_t i = 0; i < list->get_Count(); i++)
    {
        if (list->idx_get(i)->Collidable && list->idx_get(i)->CollideLine(from, to))
        {
            return list->idx_get(i);
        }
    }
    return nullptr;
}

System::SharedPtr<Entity> Scene::CollideFirst(Microsoft::Xna::Framework::Rectangle rect, int32_t tag)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_TagLists()->idx_get(tag);
    for (int32_t i = 0; i < list->get_Count(); i++)
    {
        if (list->idx_get(i)->Collidable && list->idx_get(i)->CollideRect(rect))
        {
            return list->idx_get(i);
        }
    }
    return nullptr;
}

void Scene::CollideInto(Microsoft::Xna::Framework::Vector2 point, int32_t tag, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> hits)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_TagLists()->idx_get(tag);
    for (int32_t i = 0; i < list->get_Count(); i++)
    {
        if (list->idx_get(i)->Collidable && list->idx_get(i)->CollidePoint(point))
        {
            hits->Add(list->idx_get(i));
        }
    }
}

void Scene::CollideInto(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, int32_t tag, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> hits)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_TagLists()->idx_get(tag);
    for (int32_t i = 0; i < list->get_Count(); i++)
    {
        if (list->idx_get(i)->Collidable && list->idx_get(i)->CollideLine(from, to))
        {
            hits->Add(list->idx_get(i));
        }
    }
}

void Scene::CollideInto(Microsoft::Xna::Framework::Rectangle rect, int32_t tag, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> hits)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_TagLists()->idx_get(tag);
    for (int32_t i = 0; i < list->get_Count(); i++)
    {
        if (list->idx_get(i)->Collidable && list->idx_get(i)->CollideRect(rect))
        {
            list->Add(list->idx_get(i));
        }
    }
}

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> Scene::CollideAll(Microsoft::Xna::Framework::Vector2 point, int32_t tag)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Entity>>>();
    this->CollideInto(point, tag, list);
    return list;
}

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> Scene::CollideAll(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, int32_t tag)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Entity>>>();
    this->CollideInto(from, to, tag, list);
    return list;
}

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> Scene::CollideAll(Microsoft::Xna::Framework::Rectangle rect, int32_t tag)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Entity>>>();
    this->CollideInto(rect, tag, list);
    return list;
}

void Scene::CollideDo(Microsoft::Xna::Framework::Vector2 point, int32_t tag, System::Action<System::SharedPtr<Entity>> action)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_TagLists()->idx_get(tag);
    for (int32_t i = 0; i < list->get_Count(); i++)
    {
        if (list->idx_get(i)->Collidable && list->idx_get(i)->CollidePoint(point))
        {
            action(list->idx_get(i));
        }
    }
}

void Scene::CollideDo(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, int32_t tag, System::Action<System::SharedPtr<Entity>> action)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_TagLists()->idx_get(tag);
    for (int32_t i = 0; i < list->get_Count(); i++)
    {
        if (list->idx_get(i)->Collidable && list->idx_get(i)->CollideLine(from, to))
        {
            action(list->idx_get(i));
        }
    }
}

void Scene::CollideDo(Microsoft::Xna::Framework::Rectangle rect, int32_t tag, System::Action<System::SharedPtr<Entity>> action)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_TagLists()->idx_get(tag);
    for (int32_t i = 0; i < list->get_Count(); i++)
    {
        if (list->idx_get(i)->Collidable && list->idx_get(i)->CollideRect(rect))
        {
            action(list->idx_get(i));
        }
    }
}

Microsoft::Xna::Framework::Vector2 Scene::LineWalkCheck(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, int32_t tag, float precision)
{
    Microsoft::Xna::Framework::Vector2 vector = to - from;
    vector.Normalize();
    vector *= precision;
    int32_t num = (int32_t)System::Math::Floor((double)((from - to).Length() / precision));
    Microsoft::Xna::Framework::Vector2 result = from;
    Microsoft::Xna::Framework::Vector2 vector2 = from + vector;
    for (int32_t i = 0; i <= num; i++)
    {
        if (this->CollideCheck(vector2, tag))
        {
            return result;
        }
        result = vector2;
        vector2 += vector;
    }
    return to;
}

void Scene::SetActualDepth(System::SharedPtr<Entity> entity)
{
    double num = 0.0;
    if (this->actualDepthLookup->TryGetValue(entity->depth, num))
    {
        System::SharedPtr<System::Collections::Generic::Dictionary<int32_t, double>> dictionary = this->actualDepthLookup;
        int32_t depth = entity->depth;
        dictionary->idx_set(depth, dictionary->idx_get(depth) + 9.999999974752427E-07);
    }
    else
    {
        this->actualDepthLookup->Add(entity->depth, 9.999999974752427E-07);
    }
    entity->actualDepth = (double)entity->depth - num;
    this->get_Entities()->MarkUnsorted();
    for (int32_t i = 0; i < BitTag::TotalTags; i++)
    {
        if (entity->TagCheck(static_cast<int32_t>(1 << i)))
        {
            this->get_TagLists()->MarkUnsorted(i);
        }
    }
}

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> Scene::idx_get(System::SharedPtr<BitTag> tag)
{
    return this->get_TagLists()->idx_get(tag->ID);
}

void Scene::Add(System::SharedPtr<Entity> entity)
{
    this->get_Entities()->Add(entity);
}

void Scene::Remove(System::SharedPtr<Entity> entity)
{
    this->get_Entities()->Remove(entity);
}

void Scene::Add(System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> entities)
{
    this->get_Entities()->Add(entities);
}

void Scene::Remove(System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> entities)
{
    this->get_Entities()->Remove(entities);
}

void Scene::Add(const System::ArrayPtr<System::SharedPtr<Entity>>& entities)
{
    this->get_Entities()->Add(entities);
}

void Scene::Remove(const System::ArrayPtr<System::SharedPtr<Entity>>& entities)
{
    this->get_Entities()->Remove(entities);
}

System::SharedPtr<System::Collections::Generic::IEnumerator<System::SharedPtr<Entity>>> Scene::GetEnumerator()
{
    return this->get_Entities()->GetEnumerator();
}

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> Scene::GetEntitiesByTagMask(int32_t mask)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Entity>>>();
    
    {
        auto entity_enumerator = (this->get_Entities())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            if ((entity->get_Tag() & mask) != 0)
            {
                list->Add(entity);
            }
        }
    }
    return list;
}

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> Scene::GetEntitiesExcludingTagMask(int32_t mask)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Entity>>>();
    
    {
        auto entity_enumerator = (this->get_Entities())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            if ((entity->get_Tag() & mask) == 0)
            {
                list->Add(entity);
            }
        }
    }
    return list;
}

void Scene::Add(System::SharedPtr<Renderer> renderer)
{
    this->get_RendererList()->Add(renderer);
}

void Scene::Remove(System::SharedPtr<Renderer> renderer)
{
    this->get_RendererList()->Remove(renderer);
}

Scene::~Scene()
{
}

Scene::iterator Scene::begin() noexcept
{
    return this->get_Entities()->begin();
}

Scene::iterator Scene::end() noexcept
{
    return this->get_Entities()->end();
}

Scene::const_iterator Scene::begin() const noexcept
{
    return const_cast<Scene*>(this)->get_Entities()->cbegin();
}

Scene::const_iterator Scene::end() const noexcept
{
    return const_cast<Scene*>(this)->get_Entities()->cend();
}

Scene::const_iterator Scene::cbegin() const noexcept
{
    return const_cast<Scene*>(this)->get_Entities()->cbegin();
}

Scene::const_iterator Scene::cend() const noexcept
{
    return const_cast<Scene*>(this)->get_Entities()->cend();
}

Scene::virtualized_iterator* Scene::virtualizeBeginIterator()
{
    return this->get_Entities()->virtualizeBeginIterator();
}

Scene::virtualized_iterator* Scene::virtualizeEndIterator()
{
    return this->get_Entities()->virtualizeEndIterator();
}

Scene::virtualized_iterator* Scene::virtualizeBeginConstIterator() const
{
    return this->get_Entities()->virtualizeBeginConstIterator();
}

Scene::virtualized_iterator* Scene::virtualizeEndConstIterator() const
{
    return this->get_Entities()->virtualizeEndConstIterator();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Scene::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::Scene::pr_Entities", this->pr_Entities);
    result.Add("Monocle::Scene::pr_TagLists", this->pr_TagLists);
    result.Add("Monocle::Scene::pr_RendererList", this->pr_RendererList);
    result.Add("Monocle::Scene::pr_HelperEntity", this->pr_HelperEntity);
    result.Add("Monocle::Scene::pr_Tracker", this->pr_Tracker);
    result.Add("Monocle::Scene::actualDepthLookup", this->actualDepthLookup);
}
#endif

} // namespace Monocle
