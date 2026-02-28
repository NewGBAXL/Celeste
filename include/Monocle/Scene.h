#pragma once

#include <system/type_info.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/event.h>
#include <system/default.h>
#include <system/constraints.h>
#include <system/collections/list.h>
#include <system/collections/ienumerable.h>
#include <system/collections/dictionary.h>
#include <system/array.h>
#include <system/action.h>
#include <cstdint>

#include "Monocle/Tracker.h"
#include "Monocle/Pooler.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Component.h"

namespace Monocle
{
class BitTag;
class Component;
class Entity;
class EntityList;
class Renderer;
class RendererList;
class TagLists;
class Tracker;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class IEnumerator;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Monocle {

// Token: 0x0200011E RID: 286
class Scene : public System::Collections::Generic::IEnumerable<System::SharedPtr<Monocle::Entity>>
{
    typedef Scene ThisType;
    typedef System::Collections::Generic::IEnumerable<System::SharedPtr<Monocle::Entity>> BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend class Entity;
    
public:
    /// A collection type whose iterator types is used as iterator types in the current collection.
    using iterator_holder_type = System::Collections::Generic::List<System::SharedPtr<Entity>>;
    /// Iterator type.
    using iterator = typename iterator_holder_type::iterator;
    /// Const iterator type.
    using const_iterator = typename iterator_holder_type::const_iterator;
    /// Virtualized element type.
    using virtualized_iterator_element = typename iterator_holder_type::virtualized_iterator_element;
    /// Virtualized type.
    using virtualized_iterator = typename iterator_holder_type::virtualized_iterator;
    
public:

    bool get_Focused();
    System::SharedPtr<EntityList> get_Entities();
    System::SharedPtr<Monocle::TagLists> get_TagLists();
    System::SharedPtr<Monocle::RendererList> get_RendererList();
    System::SharedPtr<Entity> get_HelperEntity();
    System::SharedPtr<Monocle::Tracker> get_Tracker();
    
    bool Paused;
    float TimeActive;
    float RawTimeActive;
    
    System::Event<void()> OnEndOfFrame;
    
    Scene();
    
    virtual void Begin();
    virtual void End();
    virtual void BeforeUpdate();
    virtual void Update();
    virtual void AfterUpdate();
    virtual void BeforeRender();
    virtual void Render();
    virtual void AfterRender();
    virtual void HandleGraphicsReset();
    virtual void HandleGraphicsCreate();
    virtual void GainFocus();
    virtual void LoseFocus();
    bool OnInterval(float interval);
    bool OnInterval(float interval, float offset);
    bool BetweenInterval(float interval);
    bool OnRawInterval(float interval);
    bool OnRawInterval(float interval, float offset);
    bool BetweenRawInterval(float interval);
    bool CollideCheck(Microsoft::Xna::Framework::Vector2 point, int32_t tag);
    bool CollideCheck(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, int32_t tag);
    bool CollideCheck(Microsoft::Xna::Framework::Rectangle rect, int32_t tag);
    bool CollideCheck(Microsoft::Xna::Framework::Rectangle rect, System::SharedPtr<Entity> entity);
    System::SharedPtr<Entity> CollideFirst(Microsoft::Xna::Framework::Vector2 point, int32_t tag);
    System::SharedPtr<Entity> CollideFirst(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, int32_t tag);
    System::SharedPtr<Entity> CollideFirst(Microsoft::Xna::Framework::Rectangle rect, int32_t tag);
    void CollideInto(Microsoft::Xna::Framework::Vector2 point, int32_t tag, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> hits);
    void CollideInto(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, int32_t tag, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> hits);
    void CollideInto(Microsoft::Xna::Framework::Rectangle rect, int32_t tag, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> hits);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> CollideAll(Microsoft::Xna::Framework::Vector2 point, int32_t tag);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> CollideAll(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, int32_t tag);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> CollideAll(Microsoft::Xna::Framework::Rectangle rect, int32_t tag);
    void CollideDo(Microsoft::Xna::Framework::Vector2 point, int32_t tag, System::Action<System::SharedPtr<Entity>> action);
    void CollideDo(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, int32_t tag, System::Action<System::SharedPtr<Entity>> action);
    void CollideDo(Microsoft::Xna::Framework::Rectangle rect, int32_t tag, System::Action<System::SharedPtr<Entity>> action);
    Microsoft::Xna::Framework::Vector2 LineWalkCheck(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, int32_t tag, float precision);
    template <typename T>
    bool CollideCheck(Microsoft::Xna::Framework::Vector2 point)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->Collidable && list->idx_get(i)->CollidePoint(point))
            {
                return true;
            }
        }
        return false;
    }
    
    template <typename T>
    bool CollideCheck(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->Collidable && list->idx_get(i)->CollideLine(from, to))
            {
                return true;
            }
        }
        return false;
    }
    
    template <typename T>
    bool CollideCheck(Microsoft::Xna::Framework::Rectangle rect)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->Collidable && list->idx_get(i)->CollideRect(rect))
            {
                return true;
            }
        }
        return false;
    }
    
    template <typename T>
    T CollideFirst(Microsoft::Xna::Framework::Vector2 point)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->Collidable && list->idx_get(i)->CollidePoint(point))
            {
                return System::AsCast<T>(list->idx_get(i));
            }
        }
        return System::Default<T>();
    }
    
    template <typename T>
    T CollideFirst(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->Collidable && list->idx_get(i)->CollideLine(from, to))
            {
                return System::AsCast<T>(list->idx_get(i));
            }
        }
        return System::Default<T>();
    }
    
    template <typename T>
    T CollideFirst(Microsoft::Xna::Framework::Rectangle rect)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->Collidable && list->idx_get(i)->CollideRect(rect))
            {
                return System::AsCast<T>(list->idx_get(i));
            }
        }
        return System::Default<T>();
    }
    
    template <typename T>
    void CollideInto(Microsoft::Xna::Framework::Vector2 point, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> hits)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->Collidable && list->idx_get(i)->CollidePoint(point))
            {
                hits->Add(list->idx_get(i));
            }
        }
    }
    
    template <typename T>
    void CollideInto(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> hits)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->Collidable && list->idx_get(i)->CollideLine(from, to))
            {
                hits->Add(list->idx_get(i));
            }
        }
    }
    
    template <typename T>
    void CollideInto(Microsoft::Xna::Framework::Rectangle rect, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> hits)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        ASPOSE_UNUSED(hits);
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->Collidable && list->idx_get(i)->CollideRect(rect))
            {
                list->Add(list->idx_get(i));
            }
        }
    }
    
    template <typename T>
    void CollideInto(Microsoft::Xna::Framework::Vector2 point, System::SharedPtr<System::Collections::Generic::List<T>> hits)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->Collidable && list->idx_get(i)->CollidePoint(point))
            {
                hits->Add(System::AsCast<T>(list->idx_get(i)));
            }
        }
    }
    
    template <typename T>
    void CollideInto(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, System::SharedPtr<System::Collections::Generic::List<T>> hits)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->Collidable && list->idx_get(i)->CollideLine(from, to))
            {
                hits->Add(System::AsCast<T>(list->idx_get(i)));
            }
        }
    }
    
    template <typename T>
    void CollideInto(Microsoft::Xna::Framework::Rectangle rect, System::SharedPtr<System::Collections::Generic::List<T>> hits)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->Collidable && list->idx_get(i)->CollideRect(rect))
            {
                hits->Add(System::AsCast<T>(list->idx_get(i)));
            }
        }
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::List<T>> CollideAll(Microsoft::Xna::Framework::Vector2 point)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<T>> list = System::MakeObject<System::Collections::Generic::List<T>>();
        this->template CollideInto<T>(point, list);
        return list;
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::List<T>> CollideAll(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<T>> list = System::MakeObject<System::Collections::Generic::List<T>>();
        this->template CollideInto<T>(from, to, list);
        return list;
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::List<T>> CollideAll(Microsoft::Xna::Framework::Rectangle rect)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<T>> list = System::MakeObject<System::Collections::Generic::List<T>>();
        this->template CollideInto<T>(rect, list);
        return list;
    }
    
    template <typename T>
    void CollideDo(Microsoft::Xna::Framework::Vector2 point, System::Action<T> action)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->Collidable && list->idx_get(i)->CollidePoint(point))
            {
                action(System::AsCast<T>(list->idx_get(i)));
            }
        }
    }
    
    template <typename T>
    void CollideDo(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, System::Action<T> action)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->Collidable && list->idx_get(i)->CollideLine(from, to))
            {
                action(System::AsCast<T>(list->idx_get(i)));
            }
        }
    }
    
    template <typename T>
    void CollideDo(Microsoft::Xna::Framework::Rectangle rect, System::Action<T> action)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Tracker()->get_Entities()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->Collidable && list->idx_get(i)->CollideRect(rect))
            {
                action(System::AsCast<T>(list->idx_get(i)));
            }
        }
    }
    
    template <typename T>
    Microsoft::Xna::Framework::Vector2 LineWalkCheck(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, float precision)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        Microsoft::Xna::Framework::Vector2 vector = to - from;
        vector.Normalize();
        vector *= precision;
        int32_t num = (int32_t)System::Math::Floor((double)((from - to).Length() / precision));
        Microsoft::Xna::Framework::Vector2 result = from;
        Microsoft::Xna::Framework::Vector2 vector2 = from + vector;
        for (int32_t i = 0; i <= num; i++)
        {
            if (this->template CollideCheck<T>(vector2))
            {
                return result;
            }
            result = vector2;
            vector2 += vector;
        }
        return to;
    }
    
    template <typename T>
    bool CollideCheckByComponent(Microsoft::Xna::Framework::Vector2 point)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> list = this->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->get_Entity()->Collidable && list->idx_get(i)->get_Entity()->CollidePoint(point))
            {
                return true;
            }
        }
        return false;
    }
    
    template <typename T>
    bool CollideCheckByComponent(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> list = this->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->get_Entity()->Collidable && list->idx_get(i)->get_Entity()->CollideLine(from, to))
            {
                return true;
            }
        }
        return false;
    }
    
    template <typename T>
    bool CollideCheckByComponent(Microsoft::Xna::Framework::Rectangle rect)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> list = this->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->get_Entity()->Collidable && list->idx_get(i)->get_Entity()->CollideRect(rect))
            {
                return true;
            }
        }
        return false;
    }
    
    template <typename T>
    T CollideFirstByComponent(Microsoft::Xna::Framework::Vector2 point)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> list = this->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->get_Entity()->Collidable && list->idx_get(i)->get_Entity()->CollidePoint(point))
            {
                return System::AsCast<T>(list->idx_get(i));
            }
        }
        return System::Default<T>();
    }
    
    template <typename T>
    T CollideFirstByComponent(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> list = this->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->get_Entity()->Collidable && list->idx_get(i)->get_Entity()->CollideLine(from, to))
            {
                return System::AsCast<T>(list->idx_get(i));
            }
        }
        return System::Default<T>();
    }
    
    template <typename T>
    T CollideFirstByComponent(Microsoft::Xna::Framework::Rectangle rect)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> list = this->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->get_Entity()->Collidable && list->idx_get(i)->get_Entity()->CollideRect(rect))
            {
                return System::AsCast<T>(list->idx_get(i));
            }
        }
        return System::Default<T>();
    }
    
    template <typename T>
    void CollideIntoByComponent(Microsoft::Xna::Framework::Vector2 point, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> hits)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> list = this->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->get_Entity()->Collidable && list->idx_get(i)->get_Entity()->CollidePoint(point))
            {
                hits->Add(list->idx_get(i));
            }
        }
    }
    
    template <typename T>
    void CollideIntoByComponent(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> hits)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> list = this->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->get_Entity()->Collidable && list->idx_get(i)->get_Entity()->CollideLine(from, to))
            {
                hits->Add(list->idx_get(i));
            }
        }
    }
    
    template <typename T>
    void CollideIntoByComponent(Microsoft::Xna::Framework::Rectangle rect, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> hits)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        ASPOSE_UNUSED(hits);
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> list = this->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->get_Entity()->Collidable && list->idx_get(i)->get_Entity()->CollideRect(rect))
            {
                list->Add(list->idx_get(i));
            }
        }
    }
    
    template <typename T>
    void CollideIntoByComponent(Microsoft::Xna::Framework::Vector2 point, System::SharedPtr<System::Collections::Generic::List<T>> hits)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> list = this->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->get_Entity()->Collidable && list->idx_get(i)->get_Entity()->CollidePoint(point))
            {
                hits->Add(System::AsCast<T>(list->idx_get(i)));
            }
        }
    }
    
    template <typename T>
    void CollideIntoByComponent(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, System::SharedPtr<System::Collections::Generic::List<T>> hits)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> list = this->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->get_Entity()->Collidable && list->idx_get(i)->get_Entity()->CollideLine(from, to))
            {
                hits->Add(System::AsCast<T>(list->idx_get(i)));
            }
        }
    }
    
    template <typename T>
    void CollideIntoByComponent(Microsoft::Xna::Framework::Rectangle rect, System::SharedPtr<System::Collections::Generic::List<T>> hits)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        ASPOSE_UNUSED(hits);
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> list = this->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->get_Entity()->Collidable && list->idx_get(i)->get_Entity()->CollideRect(rect))
            {
                list->Add(System::AsCast<T>(list->idx_get(i)));
            }
        }
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::List<T>> CollideAllByComponent(Microsoft::Xna::Framework::Vector2 point)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<T>> list = System::MakeObject<System::Collections::Generic::List<T>>();
        this->template CollideIntoByComponent<T>(point, list);
        return list;
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::List<T>> CollideAllByComponent(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<T>> list = System::MakeObject<System::Collections::Generic::List<T>>();
        this->template CollideIntoByComponent<T>(from, to, list);
        return list;
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::List<T>> CollideAllByComponent(Microsoft::Xna::Framework::Rectangle rect)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<T>> list = System::MakeObject<System::Collections::Generic::List<T>>();
        this->template CollideIntoByComponent<T>(rect, list);
        return list;
    }
    
    template <typename T>
    void CollideDoByComponent(Microsoft::Xna::Framework::Vector2 point, System::Action<T> action)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> list = this->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->get_Entity()->Collidable && list->idx_get(i)->get_Entity()->CollidePoint(point))
            {
                action(System::AsCast<T>(list->idx_get(i)));
            }
        }
    }
    
    template <typename T>
    void CollideDoByComponent(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, System::Action<T> action)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> list = this->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->get_Entity()->Collidable && list->idx_get(i)->get_Entity()->CollideLine(from, to))
            {
                action(System::AsCast<T>(list->idx_get(i)));
            }
        }
    }
    
    template <typename T>
    void CollideDoByComponent(Microsoft::Xna::Framework::Rectangle rect, System::Action<T> action)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> list = this->get_Tracker()->get_Components()->idx_get(System::ObjectExt::GetType<T>());
        for (int32_t i = 0; i < list->get_Count(); i++)
        {
            if (list->idx_get(i)->get_Entity()->Collidable && list->idx_get(i)->get_Entity()->CollideRect(rect))
            {
                action(System::AsCast<T>(list->idx_get(i)));
            }
        }
    }
    
    template <typename T>
    Microsoft::Xna::Framework::Vector2 LineWalkCheckByComponent(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, float precision)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        Microsoft::Xna::Framework::Vector2 vector = to - from;
        vector.Normalize();
        vector *= precision;
        int32_t num = (int32_t)System::Math::Floor((double)((from - to).Length() / precision));
        Microsoft::Xna::Framework::Vector2 result = from;
        Microsoft::Xna::Framework::Vector2 vector2 = from + vector;
        for (int32_t i = 0; i <= num; i++)
        {
            if (this->template CollideCheckByComponent<T>(vector2))
            {
                return result;
            }
            result = vector2;
            vector2 += vector;
        }
        return to;
    }
    
    template <typename T>
    T CreateAndAdd()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        assert_is_constructable(T);
        
        T t = Engine::get_Pooler()->template Create<T>();
        this->Add(t);
        return t;
    }
    
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> idx_get(System::SharedPtr<BitTag> tag);
    
    void Add(System::SharedPtr<Entity> entity);
    void Remove(System::SharedPtr<Entity> entity);
    void Add(System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> entities);
    void Remove(System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> entities);
    void Add(const System::ArrayPtr<System::SharedPtr<Entity>>& entities);
    void Remove(const System::ArrayPtr<System::SharedPtr<Entity>>& entities);
    System::SharedPtr<System::Collections::Generic::IEnumerator<System::SharedPtr<Entity>>> GetEnumerator() override;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> GetEntitiesByTagMask(int32_t mask);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> GetEntitiesExcludingTagMask(int32_t mask);
    void Add(System::SharedPtr<Renderer> renderer);
    void Remove(System::SharedPtr<Renderer> renderer);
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

    void SetActualDepth(System::SharedPtr<Entity> entity);
    
    virtual ~Scene();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_Focused;
    
    void set_Focused(bool value);
    
    System::SharedPtr<EntityList> pr_Entities;
    
    void set_Entities(System::SharedPtr<EntityList> value);
    
    System::SharedPtr<Monocle::TagLists> pr_TagLists;
    
    void set_TagLists(System::SharedPtr<Monocle::TagLists> value);
    
    System::SharedPtr<Monocle::RendererList> pr_RendererList;
    
    void set_RendererList(System::SharedPtr<Monocle::RendererList> value);
    
    System::SharedPtr<Entity> pr_HelperEntity;
    
    void set_HelperEntity(System::SharedPtr<Entity> value);
    
    System::SharedPtr<Monocle::Tracker> pr_Tracker;
    
    void set_Tracker(System::SharedPtr<Monocle::Tracker> value);
    
    System::SharedPtr<System::Collections::Generic::Dictionary<int32_t, double>> actualDepthLookup;
    
};

} // namespace Monocle


