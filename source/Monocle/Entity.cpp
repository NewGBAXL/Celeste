#include "Monocle/Entity.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>

#include "Monocle/TagLists.h"
#include "Monocle/EntityList.h"
#include "Monocle/Collider.h"
#include "Monocle/Camera.h"
#include "Monocle/BitTag.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(879430300u, ::Monocle::Entity, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::Scene> Entity::get_Scene()
{
    return pr_Scene;
}

void Entity::set_Scene(System::SharedPtr<Monocle::Scene> value)
{
    pr_Scene = value;
}

System::SharedPtr<ComponentList> Entity::get_Components()
{
    return pr_Components;
}

void Entity::set_Components(System::SharedPtr<ComponentList> value)
{
    pr_Components = value;
}

int32_t Entity::get_Depth()
{
    return this->depth;
}

void Entity::set_Depth(int32_t value)
{
    if (this->depth != value)
    {
        this->depth = value;
        if (this->get_Scene() != nullptr)
        {
            this->get_Scene()->SetActualDepth(System::MakeSharedPtr(this));
        }
    }
}

float Entity::get_X()
{
    return this->Position.X;
}

void Entity::set_X(float value)
{
    this->Position.X = value;
}

float Entity::get_Y()
{
    return this->Position.Y;
}

void Entity::set_Y(float value)
{
    this->Position.Y = value;
}

System::SharedPtr<Monocle::Collider> Entity::get_Collider()
{
    return this->collider;
}

void Entity::set_Collider(System::SharedPtr<Monocle::Collider> value)
{
    if (value == this->collider)
    {
        return;
    }
    if (this->collider != nullptr)
    {
        this->collider->Removed();
    }
    this->collider = value;
    if (this->collider != nullptr)
    {
        this->collider->Added(System::MakeSharedPtr(this));
    }
}

float Entity::get_Width()
{
    if (this->get_Collider() == nullptr)
    {
        return 0.f;
    }
    return this->get_Collider()->get_Width();
}

float Entity::get_Height()
{
    if (this->get_Collider() == nullptr)
    {
        return 0.f;
    }
    return this->get_Collider()->get_Height();
}

float Entity::get_Left()
{
    if (this->get_Collider() == nullptr)
    {
        return this->get_X();
    }
    return this->Position.X + this->get_Collider()->get_Left();
}

void Entity::set_Left(float value)
{
    if (this->get_Collider() == nullptr)
    {
        this->Position.X = value;
        return;
    }
    this->Position.X = value - this->get_Collider()->get_Left();
}

float Entity::get_Right()
{
    if (this->get_Collider() == nullptr)
    {
        return this->Position.X;
    }
    return this->Position.X + this->get_Collider()->get_Right();
}

void Entity::set_Right(float value)
{
    if (this->get_Collider() == nullptr)
    {
        this->Position.X = value;
        return;
    }
    this->Position.X = value - this->get_Collider()->get_Right();
}

float Entity::get_Top()
{
    if (this->get_Collider() == nullptr)
    {
        return this->Position.Y;
    }
    return this->Position.Y + this->get_Collider()->get_Top();
}

void Entity::set_Top(float value)
{
    if (this->get_Collider() == nullptr)
    {
        this->Position.Y = value;
        return;
    }
    this->Position.Y = value - this->get_Collider()->get_Top();
}

float Entity::get_Bottom()
{
    if (this->get_Collider() == nullptr)
    {
        return this->Position.Y;
    }
    return this->Position.Y + this->get_Collider()->get_Bottom();
}

void Entity::set_Bottom(float value)
{
    if (this->get_Collider() == nullptr)
    {
        this->Position.Y = value;
        return;
    }
    this->Position.Y = value - this->get_Collider()->get_Bottom();
}

float Entity::get_CenterX()
{
    if (this->get_Collider() == nullptr)
    {
        return this->Position.X;
    }
    return this->Position.X + this->get_Collider()->get_CenterX();
}

void Entity::set_CenterX(float value)
{
    if (this->get_Collider() == nullptr)
    {
        this->Position.X = value;
        return;
    }
    this->Position.X = value - this->get_Collider()->get_CenterX();
}

float Entity::get_CenterY()
{
    if (this->get_Collider() == nullptr)
    {
        return this->Position.Y;
    }
    return this->Position.Y + this->get_Collider()->get_CenterY();
}

void Entity::set_CenterY(float value)
{
    if (this->get_Collider() == nullptr)
    {
        this->Position.Y = value;
        return;
    }
    this->Position.Y = value - this->get_Collider()->get_CenterY();
}

Microsoft::Xna::Framework::Vector2 Entity::get_TopLeft()
{
    return Microsoft::Xna::Framework::Vector2(this->get_Left(), this->get_Top());
}

void Entity::set_TopLeft(Microsoft::Xna::Framework::Vector2 value)
{
    this->set_Left(value.X);
    this->set_Top(value.Y);
}

Microsoft::Xna::Framework::Vector2 Entity::get_TopRight()
{
    return Microsoft::Xna::Framework::Vector2(this->get_Right(), this->get_Top());
}

void Entity::set_TopRight(Microsoft::Xna::Framework::Vector2 value)
{
    this->set_Right(value.X);
    this->set_Top(value.Y);
}

Microsoft::Xna::Framework::Vector2 Entity::get_BottomLeft()
{
    return Microsoft::Xna::Framework::Vector2(this->get_Left(), this->get_Bottom());
}

void Entity::set_BottomLeft(Microsoft::Xna::Framework::Vector2 value)
{
    this->set_Left(value.X);
    this->set_Bottom(value.Y);
}

Microsoft::Xna::Framework::Vector2 Entity::get_BottomRight()
{
    return Microsoft::Xna::Framework::Vector2(this->get_Right(), this->get_Bottom());
}

void Entity::set_BottomRight(Microsoft::Xna::Framework::Vector2 value)
{
    this->set_Right(value.X);
    this->set_Bottom(value.Y);
}

Microsoft::Xna::Framework::Vector2 Entity::get_Center()
{
    return Microsoft::Xna::Framework::Vector2(this->get_CenterX(), this->get_CenterY());
}

void Entity::set_Center(Microsoft::Xna::Framework::Vector2 value)
{
    this->set_CenterX(value.X);
    this->set_CenterY(value.Y);
}

Microsoft::Xna::Framework::Vector2 Entity::get_CenterLeft()
{
    return Microsoft::Xna::Framework::Vector2(this->get_Left(), this->get_CenterY());
}

void Entity::set_CenterLeft(Microsoft::Xna::Framework::Vector2 value)
{
    this->set_Left(value.X);
    this->set_CenterY(value.Y);
}

Microsoft::Xna::Framework::Vector2 Entity::get_CenterRight()
{
    return Microsoft::Xna::Framework::Vector2(this->get_Right(), this->get_CenterY());
}

void Entity::set_CenterRight(Microsoft::Xna::Framework::Vector2 value)
{
    this->set_Right(value.X);
    this->set_CenterY(value.Y);
}

Microsoft::Xna::Framework::Vector2 Entity::get_TopCenter()
{
    return Microsoft::Xna::Framework::Vector2(this->get_CenterX(), this->get_Top());
}

void Entity::set_TopCenter(Microsoft::Xna::Framework::Vector2 value)
{
    this->set_CenterX(value.X);
    this->set_Top(value.Y);
}

Microsoft::Xna::Framework::Vector2 Entity::get_BottomCenter()
{
    return Microsoft::Xna::Framework::Vector2(this->get_CenterX(), this->get_Bottom());
}

void Entity::set_BottomCenter(Microsoft::Xna::Framework::Vector2 value)
{
    this->set_CenterX(value.X);
    this->set_Bottom(value.Y);
}

int32_t Entity::get_Tag()
{
    return this->tag;
}

void Entity::set_Tag(int32_t value)
{
    if (this->tag != value)
    {
        if (this->get_Scene() != nullptr)
        {
            for (int32_t i = 0; i < BitTag::TotalTags; i++)
            {
                int32_t num = static_cast<int32_t>(1 << i);
                bool flag = (value & num) != 0;
                if ((this->get_Tag() & num) != 0 != flag)
                {
                    if (flag)
                    {
                        this->get_Scene()->get_TagLists()->idx_get(i)->Add(System::MakeSharedPtr(this));
                    }
                    else
                    {
                        this->get_Scene()->get_TagLists()->idx_get(i)->Remove(System::MakeSharedPtr(this));
                    }
                }
            }
        }
        this->tag = value;
    }
}

Entity::Entity(Microsoft::Xna::Framework::Vector2 position) : Active(true), Visible(true), Collidable(true), depth(0)
    , actualDepth(0), tag(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = position;
    this->set_Components(ComponentList::MakeObject(System::MakeSharedPtr(this)));
}

Entity::Entity() : Entity(Microsoft::Xna::Framework::Vector2::get_Zero())
{
}

void Entity::SceneBegin(System::SharedPtr<Monocle::Scene> scene)
{
}

void Entity::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->get_Components() != nullptr)
    {
        auto component_enumerator = (this->get_Components())->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            component->SceneEnd(scene);
        }
    }
}

void Entity::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->get_Components() != nullptr)
    {
        auto component_enumerator = (this->get_Components())->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            component->EntityAwake();
        }
    }
}

void Entity::Added(System::SharedPtr<Monocle::Scene> scene)
{
    this->set_Scene(scene);
    if (this->get_Components() != nullptr)
    {
        auto component_enumerator = (this->get_Components())->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            component->EntityAdded(scene);
        }
    }
    this->get_Scene()->SetActualDepth(System::MakeSharedPtr(this));
}

void Entity::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->get_Components() != nullptr)
    {
        auto component_enumerator = (this->get_Components())->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            component->EntityRemoved(scene);
        }
    }
    this->set_Scene(nullptr);
}

void Entity::Update()
{
    this->get_Components()->Update();
}

void Entity::Render()
{
    this->get_Components()->Render();
}

void Entity::DebugRender(System::SharedPtr<Camera> camera)
{
    if (this->get_Collider() != nullptr)
    {
        this->get_Collider()->Render(camera, this->Collidable ? Microsoft::Xna::Framework::Color::get_Red() : Microsoft::Xna::Framework::Color::get_DarkRed());
    }
    this->get_Components()->DebugRender(camera);
}

void Entity::HandleGraphicsReset()
{
    this->get_Components()->HandleGraphicsReset();
}

void Entity::HandleGraphicsCreate()
{
    this->get_Components()->HandleGraphicsCreate();
}

void Entity::RemoveSelf()
{
    if (this->get_Scene() != nullptr)
    {
        this->get_Scene()->get_Entities()->Remove(System::MakeSharedPtr(this));
    }
}

bool Entity::TagFullCheck(int32_t tag)
{
    return (this->tag & tag) == tag;
}

bool Entity::TagCheck(int32_t tag)
{
    return (this->tag & tag) != 0;
}

void Entity::AddTag(int32_t tag)
{
    System::setter_or_wrap(static_cast<Entity*>(this), &Entity::get_Tag, &Entity::set_Tag, tag);
}

void Entity::RemoveTag(int32_t tag)
{
    System::setter_and_wrap(static_cast<Entity*>(this), &Entity::get_Tag, &Entity::set_Tag, ~tag);
}

bool Entity::CollideCheck(System::SharedPtr<Entity> other)
{
    return Collide::Check(System::MakeSharedPtr(this), other);
}

bool Entity::CollideCheck(System::SharedPtr<Entity> other, Microsoft::Xna::Framework::Vector2 at)
{
    return Collide::Check(System::MakeSharedPtr(this), other, at);
}

bool Entity::CollideCheck(System::SharedPtr<BitTag> tag)
{
    return Collide::Check(System::MakeSharedPtr(this), this->get_Scene()->idx_get(tag));
}

bool Entity::CollideCheck(System::SharedPtr<BitTag> tag, Microsoft::Xna::Framework::Vector2 at)
{
    return Collide::Check(System::MakeSharedPtr(this), this->get_Scene()->idx_get(tag), at);
}

bool Entity::CollideCheckOutside(System::SharedPtr<Entity> other, Microsoft::Xna::Framework::Vector2 at)
{
    return !Collide::Check(System::MakeSharedPtr(this), other) && Collide::Check(System::MakeSharedPtr(this), other, at);
}

bool Entity::CollideCheckOutside(System::SharedPtr<BitTag> tag, Microsoft::Xna::Framework::Vector2 at)
{
    
    {
        auto b_enumerator = (this->get_Scene()->idx_get(tag))->GetEnumerator();
        while (b_enumerator->MoveNext())
        {
            auto&& b = b_enumerator->get_Current();
            
            if (!Collide::Check(System::MakeSharedPtr(this), b) && Collide::Check(System::MakeSharedPtr(this), b, at))
            {
                return true;
            }
        }
    }
    return false;
}

System::SharedPtr<Entity> Entity::CollideFirst(System::SharedPtr<BitTag> tag)
{
    return Collide::First(System::MakeSharedPtr(this), this->get_Scene()->idx_get(tag));
}

System::SharedPtr<Entity> Entity::CollideFirst(System::SharedPtr<BitTag> tag, Microsoft::Xna::Framework::Vector2 at)
{
    return Collide::First(System::MakeSharedPtr(this), this->get_Scene()->idx_get(tag), at);
}

System::SharedPtr<Entity> Entity::CollideFirstOutside(System::SharedPtr<BitTag> tag, Microsoft::Xna::Framework::Vector2 at)
{
    
    {
        auto entity_enumerator = (this->get_Scene()->idx_get(tag))->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            if (!Collide::Check(System::MakeSharedPtr(this), entity) && Collide::Check(System::MakeSharedPtr(this), entity, at))
            {
                return entity;
            }
        }
    }
    return nullptr;
}

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> Entity::CollideAll(System::SharedPtr<BitTag> tag)
{
    return Collide::All(System::MakeSharedPtr(this), this->get_Scene()->idx_get(tag));
}

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> Entity::CollideAll(System::SharedPtr<BitTag> tag, Microsoft::Xna::Framework::Vector2 at)
{
    return Collide::All(System::MakeSharedPtr(this), this->get_Scene()->idx_get(tag), at);
}

bool Entity::CollideDo(System::SharedPtr<BitTag> tag, System::Action<System::SharedPtr<Entity>> action)
{
    bool result = false;
    
    {
        auto entity_enumerator = (this->get_Scene()->idx_get(tag))->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            if (this->CollideCheck(entity))
            {
                action(entity);
                result = true;
            }
        }
    }
    return result;
}

bool Entity::CollideDo(System::SharedPtr<BitTag> tag, System::Action<System::SharedPtr<Entity>> action, Microsoft::Xna::Framework::Vector2 at)
{
    bool result = false;
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    this->Position = at;
    
    {
        auto entity_enumerator = (this->get_Scene()->idx_get(tag))->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            if (this->CollideCheck(entity))
            {
                action(entity);
                result = true;
            }
        }
    }
    this->Position = position;
    return result;
}

bool Entity::CollidePoint(Microsoft::Xna::Framework::Vector2 point)
{
    return Collide::CheckPoint(System::MakeSharedPtr(this), point);
}

bool Entity::CollidePoint(Microsoft::Xna::Framework::Vector2 point, Microsoft::Xna::Framework::Vector2 at)
{
    return Collide::CheckPoint(System::MakeSharedPtr(this), point, at);
}

bool Entity::CollideLine(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to)
{
    return Collide::CheckLine(System::MakeSharedPtr(this), from, to);
}

bool Entity::CollideLine(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, Microsoft::Xna::Framework::Vector2 at)
{
    return Collide::CheckLine(System::MakeSharedPtr(this), from, to, at);
}

bool Entity::CollideRect(Microsoft::Xna::Framework::Rectangle rect)
{
    return Collide::CheckRect(System::MakeSharedPtr(this), rect);
}

bool Entity::CollideRect(Microsoft::Xna::Framework::Rectangle rect, Microsoft::Xna::Framework::Vector2 at)
{
    return Collide::CheckRect(System::MakeSharedPtr(this), rect, at);
}

void Entity::Add(System::SharedPtr<Component> component)
{
    this->get_Components()->Add(component);
}

void Entity::Remove(System::SharedPtr<Component> component)
{
    this->get_Components()->Remove(component);
}

void Entity::Add(const System::ArrayPtr<System::SharedPtr<Component>>& components)
{
    this->get_Components()->Add(components);
}

void Entity::Remove(const System::ArrayPtr<System::SharedPtr<Component>>& components)
{
    this->get_Components()->Remove(components);
}

System::SharedPtr<System::Collections::Generic::IEnumerator<System::SharedPtr<Component>>> Entity::GetEnumerator()
{
    return this->get_Components()->GetEnumerator();
}

System::SharedPtr<Entity> Entity::Closest(const System::ArrayPtr<System::SharedPtr<Entity>>& entities)
{
    System::SharedPtr<Entity> entity = entities[0];
    float num = Microsoft::Xna::Framework::Vector2::DistanceSquared(this->Position, entity->Position);
    for (int32_t i = 1; i < entities->get_Length(); i++)
    {
        float num2 = Microsoft::Xna::Framework::Vector2::DistanceSquared(this->Position, entities[i]->Position);
        if (num2 < num)
        {
            entity = entities[i];
            num = num2;
        }
    }
    return entity;
}

System::SharedPtr<Entity> Entity::Closest(System::SharedPtr<BitTag> tag)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Scene()->idx_get(tag);
    System::SharedPtr<Entity> entity;
    if (list->get_Count() >= 1)
    {
        entity = list->idx_get(0);
        float num = Microsoft::Xna::Framework::Vector2::DistanceSquared(this->Position, entity->Position);
        for (int32_t i = 1; i < list->get_Count(); i++)
        {
            float num2 = Microsoft::Xna::Framework::Vector2::DistanceSquared(this->Position, list->idx_get(i)->Position);
            if (num2 < num)
            {
                entity = list->idx_get(i);
                num = num2;
            }
        }
    }
    return entity;
}

Entity::~Entity()
{
}

Entity::iterator Entity::begin() noexcept
{
    return this->get_Components()->begin();
}

Entity::iterator Entity::end() noexcept
{
    return this->get_Components()->end();
}

Entity::const_iterator Entity::begin() const noexcept
{
    return const_cast<Entity*>(this)->get_Components()->cbegin();
}

Entity::const_iterator Entity::end() const noexcept
{
    return const_cast<Entity*>(this)->get_Components()->cend();
}

Entity::const_iterator Entity::cbegin() const noexcept
{
    return const_cast<Entity*>(this)->get_Components()->cbegin();
}

Entity::const_iterator Entity::cend() const noexcept
{
    return const_cast<Entity*>(this)->get_Components()->cend();
}

Entity::virtualized_iterator* Entity::virtualizeBeginIterator()
{
    return this->get_Components()->virtualizeBeginIterator();
}

Entity::virtualized_iterator* Entity::virtualizeEndIterator()
{
    return this->get_Components()->virtualizeEndIterator();
}

Entity::virtualized_iterator* Entity::virtualizeBeginConstIterator() const
{
    return this->get_Components()->virtualizeBeginConstIterator();
}

Entity::virtualized_iterator* Entity::virtualizeEndConstIterator() const
{
    return this->get_Components()->virtualizeEndConstIterator();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Entity::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::Entity::Position", this->Position);
    result.Add("Monocle::Entity::pr_Scene", this->pr_Scene);
    result.Add("Monocle::Entity::pr_Components", this->pr_Components);
    result.Add("Monocle::Entity::collider", this->collider);
}
#endif

} // namespace Monocle
