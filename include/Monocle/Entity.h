#pragma once

#include <system/type_info.h>
#include <system/object_ext.h>
#include <system/constraints.h>
#include <system/collections/ienumerable.h>
#include <system/collections/dictionary.h>
#include <system/action.h>

#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/ComponentList.h"
#include "Monocle/Component.h"
#include "Monocle/Collide.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Rectangle;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class BitTag;
class Camera;
class Collider;
class Component;
class EntityList;
class Scene;
class Tracker;
} // namespace Monocle

namespace Monocle {

// Token: 0x02000106 RID: 262
class Entity : public System::Collections::Generic::IEnumerable<System::SharedPtr<Monocle::Component>>
{
    typedef Entity ThisType;
    typedef System::Collections::Generic::IEnumerable<System::SharedPtr<Monocle::Component>> BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend class Scene;
    friend class EntityList;
    
public:
    /// A collection type whose iterator types is used as iterator types in the current collection.
    using iterator_holder_type = System::Collections::Generic::List<System::SharedPtr<Component>>;
    /// Iterator type.
    using iterator = typename iterator_holder_type::iterator;
    /// Const iterator type.
    using const_iterator = typename iterator_holder_type::const_iterator;
    /// Virtualized element type.
    using virtualized_iterator_element = typename iterator_holder_type::virtualized_iterator_element;
    /// Virtualized type.
    using virtualized_iterator = typename iterator_holder_type::virtualized_iterator;
    
public:

    System::SharedPtr<Monocle::Scene> get_Scene();
    System::SharedPtr<ComponentList> get_Components();
    int32_t get_Depth();
    void set_Depth(int32_t value);
    float get_X();
    void set_X(float value);
    float get_Y();
    void set_Y(float value);
    System::SharedPtr<Monocle::Collider> get_Collider();
    void set_Collider(System::SharedPtr<Monocle::Collider> value);
    float get_Width();
    float get_Height();
    float get_Left();
    void set_Left(float value);
    float get_Right();
    void set_Right(float value);
    float get_Top();
    void set_Top(float value);
    float get_Bottom();
    void set_Bottom(float value);
    float get_CenterX();
    void set_CenterX(float value);
    float get_CenterY();
    void set_CenterY(float value);
    Microsoft::Xna::Framework::Vector2 get_TopLeft();
    void set_TopLeft(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Vector2 get_TopRight();
    void set_TopRight(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Vector2 get_BottomLeft();
    void set_BottomLeft(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Vector2 get_BottomRight();
    void set_BottomRight(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Vector2 get_Center();
    void set_Center(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Vector2 get_CenterLeft();
    void set_CenterLeft(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Vector2 get_CenterRight();
    void set_CenterRight(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Vector2 get_TopCenter();
    void set_TopCenter(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Vector2 get_BottomCenter();
    void set_BottomCenter(Microsoft::Xna::Framework::Vector2 value);
    int32_t get_Tag();
    void set_Tag(int32_t value);
    
    bool Active;
    bool Visible;
    bool Collidable;
    Microsoft::Xna::Framework::Vector2 Position;
    
    Entity(Microsoft::Xna::Framework::Vector2 position);
    Entity();
    
    virtual void SceneBegin(System::SharedPtr<Monocle::Scene> scene);
    virtual void SceneEnd(System::SharedPtr<Monocle::Scene> scene);
    virtual void Awake(System::SharedPtr<Monocle::Scene> scene);
    virtual void Added(System::SharedPtr<Monocle::Scene> scene);
    virtual void Removed(System::SharedPtr<Monocle::Scene> scene);
    virtual void Update();
    virtual void Render();
    virtual void DebugRender(System::SharedPtr<Camera> camera);
    virtual void HandleGraphicsReset();
    virtual void HandleGraphicsCreate();
    void RemoveSelf();
    bool TagFullCheck(int32_t tag);
    bool TagCheck(int32_t tag);
    void AddTag(int32_t tag);
    void RemoveTag(int32_t tag);
    bool CollideCheck(System::SharedPtr<Entity> other);
    bool CollideCheck(System::SharedPtr<Entity> other, Microsoft::Xna::Framework::Vector2 at);
    bool CollideCheck(System::SharedPtr<BitTag> tag);
    bool CollideCheck(System::SharedPtr<BitTag> tag, Microsoft::Xna::Framework::Vector2 at);
    template <typename T>
    bool CollideCheck()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        return Collide::Check(System::MakeSharedPtr(this), this->get_Scene()->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>()));
    }
    
    template <typename T>
    bool CollideCheck(Microsoft::Xna::Framework::Vector2 at)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        return Collide::Check(System::MakeSharedPtr(this), this->get_Scene()->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>()), at);
    }
    
    template <typename T, typename Exclude>
    bool CollideCheck()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, Exclude);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Scene()->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<Exclude>());
        
        {
            auto entity_enumerator = (this->get_Scene()->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>()))->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                if (!list->Contains(entity) && Collide::Check(System::MakeSharedPtr(this), entity))
                {
                    return true;
                }
            }
        }
        return false;
    }
    
    template <typename T, typename Exclude>
    bool CollideCheck(Microsoft::Xna::Framework::Vector2 at)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, Exclude);
        
        Microsoft::Xna::Framework::Vector2 position = this->Position;
        this->Position = at;
        bool result = this->template CollideCheck<T,Exclude>();
        this->Position = position;
        return result;
    }
    
    template <typename T, typename Exclude1, typename Exclude2>
    bool CollideCheck()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, Exclude1);
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, Exclude2);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Scene()->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<Exclude1>());
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list2 = this->get_Scene()->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<Exclude2>());
        
        {
            auto entity_enumerator = (this->get_Scene()->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>()))->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                if (!list->Contains(entity) && !list2->Contains(entity) && Collide::Check(System::MakeSharedPtr(this), entity))
                {
                    return true;
                }
            }
        }
        return false;
    }
    
    template <typename T, typename Exclude1, typename Exclude2>
    bool CollideCheck(Microsoft::Xna::Framework::Vector2 at)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, Exclude1);
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, Exclude2);
        
        Microsoft::Xna::Framework::Vector2 position = this->Position;
        this->Position = at;
        bool result = this->template CollideCheck<T,Exclude1,Exclude2>();
        this->Position = position;
        return result;
    }
    
    template <typename T>
    bool CollideCheckByComponent()
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        
        {
            auto component_enumerator = (this->get_Scene()->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>()))->GetEnumerator();
            while (component_enumerator->MoveNext())
            {
                auto&& component = component_enumerator->get_Current();
                
                if (Collide::Check(System::MakeSharedPtr(this), component->get_Entity()))
                {
                    return true;
                }
            }
        }
        return false;
    }
    
    template <typename T>
    bool CollideCheckByComponent(Microsoft::Xna::Framework::Vector2 at)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        Microsoft::Xna::Framework::Vector2 position = this->Position;
        this->Position = at;
        bool result = this->template CollideCheckByComponent<T>();
        this->Position = position;
        return result;
    }
    
    bool CollideCheckOutside(System::SharedPtr<Entity> other, Microsoft::Xna::Framework::Vector2 at);
    bool CollideCheckOutside(System::SharedPtr<BitTag> tag, Microsoft::Xna::Framework::Vector2 at);
    template <typename T>
    bool CollideCheckOutside(Microsoft::Xna::Framework::Vector2 at)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        
        {
            auto b_enumerator = (this->get_Scene()->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>()))->GetEnumerator();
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
    
    template <typename T>
    bool CollideCheckOutsideByComponent(Microsoft::Xna::Framework::Vector2 at)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        
        {
            auto component_enumerator = (this->get_Scene()->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>()))->GetEnumerator();
            while (component_enumerator->MoveNext())
            {
                auto&& component = component_enumerator->get_Current();
                
                if (!Collide::Check(System::MakeSharedPtr(this), component->get_Entity()) && Collide::Check(System::MakeSharedPtr(this), component->get_Entity(), at))
                {
                    return true;
                }
            }
        }
        return false;
    }
    
    System::SharedPtr<Entity> CollideFirst(System::SharedPtr<BitTag> tag);
    System::SharedPtr<Entity> CollideFirst(System::SharedPtr<BitTag> tag, Microsoft::Xna::Framework::Vector2 at);
    template <typename T>
    T CollideFirst()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        return System::AsCast<T>(Collide::First(System::MakeSharedPtr(this), this->get_Scene()->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>())));
    }
    
    template <typename T>
    T CollideFirst(Microsoft::Xna::Framework::Vector2 at)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        return System::AsCast<T>(Collide::First(System::MakeSharedPtr(this), this->get_Scene()->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>()), at));
    }
    
    template <typename T>
    T CollideFirstByComponent()
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        
        {
            auto component_enumerator = (this->get_Scene()->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>()))->GetEnumerator();
            while (component_enumerator->MoveNext())
            {
                auto&& component = component_enumerator->get_Current();
                
                if (Collide::Check(System::MakeSharedPtr(this), component->get_Entity()))
                {
                    return System::AsCast<T>(component);
                }
            }
        }
        return System::Default<T>();
    }
    
    template <typename T>
    T CollideFirstByComponent(Microsoft::Xna::Framework::Vector2 at)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        
        {
            auto component_enumerator = (this->get_Scene()->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>()))->GetEnumerator();
            while (component_enumerator->MoveNext())
            {
                auto&& component = component_enumerator->get_Current();
                
                if (Collide::Check(System::MakeSharedPtr(this), component->get_Entity(), at))
                {
                    return System::AsCast<T>(component);
                }
            }
        }
        return System::Default<T>();
    }
    
    System::SharedPtr<Entity> CollideFirstOutside(System::SharedPtr<BitTag> tag, Microsoft::Xna::Framework::Vector2 at);
    template <typename T>
    T CollideFirstOutside(Microsoft::Xna::Framework::Vector2 at)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        
        {
            auto entity_enumerator = (this->get_Scene()->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>()))->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                if (!Collide::Check(System::MakeSharedPtr(this), entity) && Collide::Check(System::MakeSharedPtr(this), entity, at))
                {
                    return System::AsCast<T>(entity);
                }
            }
        }
        return System::Default<T>();
    }
    
    template <typename T>
    T CollideFirstOutsideByComponent(Microsoft::Xna::Framework::Vector2 at)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        
        {
            auto component_enumerator = (this->get_Scene()->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>()))->GetEnumerator();
            while (component_enumerator->MoveNext())
            {
                auto&& component = component_enumerator->get_Current();
                
                if (!Collide::Check(System::MakeSharedPtr(this), component->get_Entity()) && Collide::Check(System::MakeSharedPtr(this), component->get_Entity(), at))
                {
                    return System::AsCast<T>(component);
                }
            }
        }
        return System::Default<T>();
    }
    
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> CollideAll(System::SharedPtr<BitTag> tag);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> CollideAll(System::SharedPtr<BitTag> tag, Microsoft::Xna::Framework::Vector2 at);
    template <typename T>
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> CollideAll()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        return Collide::All(System::MakeSharedPtr(this), this->get_Scene()->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>()));
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> CollideAll(Microsoft::Xna::Framework::Vector2 at)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        return Collide::All(System::MakeSharedPtr(this), this->get_Scene()->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>()), at);
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> CollideAll(Microsoft::Xna::Framework::Vector2 at, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> into)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        into->Clear();
        return Collide::All(System::MakeSharedPtr(this), this->get_Scene()->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>()), into, at);
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::List<T>> CollideAllByComponent()
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<T>> list = System::MakeObject<System::Collections::Generic::List<T>>();
        
        {
            auto component_enumerator = (this->get_Scene()->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>()))->GetEnumerator();
            while (component_enumerator->MoveNext())
            {
                auto&& component = component_enumerator->get_Current();
                
                if (Collide::Check(System::MakeSharedPtr(this), component->get_Entity()))
                {
                    list->Add(System::AsCast<T>(component));
                }
            }
        }
        return list;
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::List<T>> CollideAllByComponent(Microsoft::Xna::Framework::Vector2 at)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        Microsoft::Xna::Framework::Vector2 position = this->Position;
        this->Position = at;
        System::SharedPtr<System::Collections::Generic::List<T>> result = this->template CollideAllByComponent<T>();
        this->Position = position;
        return result;
    }
    
    bool CollideDo(System::SharedPtr<BitTag> tag, System::Action<System::SharedPtr<Entity>> action);
    bool CollideDo(System::SharedPtr<BitTag> tag, System::Action<System::SharedPtr<Entity>> action, Microsoft::Xna::Framework::Vector2 at);
    template <typename T>
    bool CollideDo(System::Action<T> action)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        bool result = false;
        
        {
            auto entity_enumerator = (this->get_Scene()->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>()))->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                if (this->CollideCheck(entity))
                {
                    action(System::AsCast<T>(entity));
                    result = true;
                }
            }
        }
        return result;
    }
    
    template <typename T>
    bool CollideDo(System::Action<T> action, Microsoft::Xna::Framework::Vector2 at)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        bool result = false;
        Microsoft::Xna::Framework::Vector2 position = this->Position;
        this->Position = at;
        
        {
            auto entity_enumerator = (this->get_Scene()->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>()))->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                if (this->CollideCheck(entity))
                {
                    action(System::AsCast<T>(entity));
                    result = true;
                }
            }
        }
        this->Position = position;
        return result;
    }
    
    template <typename T>
    bool CollideDoByComponent(System::Action<T> action)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        bool result = false;
        
        {
            auto component_enumerator = (this->get_Scene()->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>()))->GetEnumerator();
            while (component_enumerator->MoveNext())
            {
                auto&& component = component_enumerator->get_Current();
                
                if (this->CollideCheck(component->get_Entity()))
                {
                    action(System::AsCast<T>(component));
                    result = true;
                }
            }
        }
        return result;
    }
    
    template <typename T>
    bool CollideDoByComponent(System::Action<T> action, Microsoft::Xna::Framework::Vector2 at)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        bool result = false;
        Microsoft::Xna::Framework::Vector2 position = this->Position;
        this->Position = at;
        
        {
            auto component_enumerator = (this->get_Scene()->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>()))->GetEnumerator();
            while (component_enumerator->MoveNext())
            {
                auto&& component = component_enumerator->get_Current();
                
                if (this->CollideCheck(component->get_Entity()))
                {
                    action(System::AsCast<T>(component));
                    result = true;
                }
            }
        }
        this->Position = position;
        return result;
    }
    
    bool CollidePoint(Microsoft::Xna::Framework::Vector2 point);
    bool CollidePoint(Microsoft::Xna::Framework::Vector2 point, Microsoft::Xna::Framework::Vector2 at);
    bool CollideLine(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to);
    bool CollideLine(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, Microsoft::Xna::Framework::Vector2 at);
    bool CollideRect(Microsoft::Xna::Framework::Rectangle rect);
    bool CollideRect(Microsoft::Xna::Framework::Rectangle rect, Microsoft::Xna::Framework::Vector2 at);
    void Add(System::SharedPtr<Component> component);
    void Remove(System::SharedPtr<Component> component);
    void Add(const System::ArrayPtr<System::SharedPtr<Component>>& components);
    void Remove(const System::ArrayPtr<System::SharedPtr<Component>>& components);
    template <typename T>
    T Get()
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        return this->get_Components()->template Get<T>();
    }
    
    System::SharedPtr<System::Collections::Generic::IEnumerator<System::SharedPtr<Component>>> GetEnumerator() override;
    System::SharedPtr<Entity> Closest(const System::ArrayPtr<System::SharedPtr<Entity>>& entities);
    System::SharedPtr<Entity> Closest(System::SharedPtr<BitTag> tag);
    template <typename T>
    T SceneAs()
    {
        typedef Monocle::Scene BaseT_Scene;
        assert_is_base_of(BaseT_Scene, T);
        
        return System::AsCast<T>(this->get_Scene());
    }
    
    /// Gets iterator pointing to the first element (if any) of the collection.
    /// @return An iterator pointing to the first element (if any) of the collection
    iterator begin() noexcept;
    /// Gets iterator pointing right after the last element (if any) of the collection.
    /// @return An iterator pointing right after the last element (if any) of the collection
    iterator end() noexcept;
    /// Gets iterator pointing to the first element (if any) of the const-qualified instance of the collection.
    /// @return An iterator pointing to the first element (if any) of the const-qualified instance of the collection
    const_iterator begin() const noexcept;
    /// Gets iterator pointing right after the last element (if any) of the const-qualified instance of the collection.
    /// @return An iterator pointing right after the last element (if any) of the const-qualified instance of the collection
    const_iterator end() const noexcept;
    /// Gets iterator pointing to the first const-qualified element (if any) of the collection.
    /// @return An iterator pointing to the first const-qualified element (if any) of the collection
    const_iterator cbegin() const noexcept;
    /// Gets iterator pointing right after the last const-qualified element (if any) of the collection.
    /// @return An iterator pointing right after the last const-qualified element (if any) of the collection
    const_iterator cend() const noexcept;
    /// Gets iterator pointing to the first element (if any) of the collection.
    /// @return An iterator pointing to the first element (if any) of the collection
    /// Provides iterator implementation to container's first element.
    /// @return Newly-created iterator object.
    virtualized_iterator* virtualizeBeginIterator() override;
    /// Gets iterator pointing right after the last element (if any) of the collection.
    /// @return An iterator pointing right after the last element (if any) of the collection
    /// Provides iterator implementation to container's end.
    /// @return Newly-created iterator object.
    virtualized_iterator* virtualizeEndIterator() override;
    /// Gets iterator pointing to the first element (if any)of the const-qualified instance of the collection.
    /// @return An iterator pointing to the first element (if any)of the const-qualified instance of the collection
    /// Provides const iterator implementation to container's first element.
    /// @return Newly-created iterator object.
    virtualized_iterator* virtualizeBeginConstIterator() const override;
    /// Gets iterator pointing right after the last element (if any)of the const-qualified instance of the collection.
    /// @return An iterator pointing right after the last element (if any)of the const-qualified instance of the collection
    /// Provides const iterator implementation to container's end.
    /// @return Newly-created iterator object.
    virtualized_iterator* virtualizeEndConstIterator() const override;
    
protected:

    int32_t depth;
    double actualDepth;
    
    virtual ~Entity();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Scene> pr_Scene;
    
    void set_Scene(System::SharedPtr<Monocle::Scene> value);
    
    System::SharedPtr<ComponentList> pr_Components;
    
    void set_Components(System::SharedPtr<ComponentList> value);
    
    int32_t tag;
    System::SharedPtr<Monocle::Collider> collider;
    
};

} // namespace Monocle


