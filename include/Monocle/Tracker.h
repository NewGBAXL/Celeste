#pragma once

#include <system/type_info.h>
#include <system/default.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/collections/hashset.h>
#include <system/collections/dictionary.h>
#include <cstdint>

#include "Monocle/Entity.h"
#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class Entity;
class EntityList;
} // namespace Monocle

namespace Monocle {

// Token: 0x02000138 RID: 312
class Tracker : public System::Object
{
    typedef Tracker ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend class Component;
    friend class EntityList;
    
public:

    static System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>>>> get_TrackedEntityTypes();
    static System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>>>> get_TrackedComponentTypes();
    static System::SharedPtr<System::Collections::Generic::HashSet<System::TypeInfo>> get_StoredEntityTypes();
    static System::SharedPtr<System::Collections::Generic::HashSet<System::TypeInfo>> get_StoredComponentTypes();
    System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>>>> get_Entities();
    System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>>>> get_Components();
    
    static void Initialize();
    
    Tracker();
    
    template <typename T>
    bool IsEntityTracked()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        return this->get_Entities()->ContainsKey(System::ObjectExt::GetType<T>());
    }
    
    template <typename T>
    bool IsComponentTracked()
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        return this->get_Components()->ContainsKey(System::ObjectExt::GetType<T>());
    }
    
    template <typename T>
    T GetEntity()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> list = this->get_Entities()->idx_get(System::ObjectExt::GetType<T>());
        if (list->get_Count() == 0)
        {
            return System::Default<T>();
        }
        return System::AsCast<T>(list->idx_get(0));
    }
    
    template <typename T>
    T GetNearestEntity(Microsoft::Xna::Framework::Vector2 nearestTo)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> entities = this->template GetEntities<T>();
        T t = System::Default<T>();
        float num = 0.f;
        
        {
            auto entity_enumerator = (entities)->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                T t2 = System::ExplicitCast<T>((System::ExplicitCast<System::Object>(entity)));
                float num2 = Microsoft::Xna::Framework::Vector2::DistanceSquared(nearestTo, t2->Position);
                if (System::ObjectExt::UnknownIsNull(t) || num2 < num)
                {
                    t = t2;
                    num = num2;
                }
            }
        }
        return t;
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> GetEntities()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        return this->get_Entities()->idx_get(System::ObjectExt::GetType<T>());
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> GetEntitiesCopy()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        return System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Entity>>>(this->template GetEntities<T>());
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::IEnumerator<T>> EnumerateEntities()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        
        {
            auto entity_enumerator = (this->get_Entities()->idx_get(System::ObjectExt::GetType<T>()))->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return entity as T;
                
            }
        }
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator> enumerator = System::Default<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator>>();
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
    }
    
    template <typename T>
    int32_t CountEntities()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        return this->get_Entities()->idx_get(System::ObjectExt::GetType<T>())->get_Count();
    }
    
    template <typename T>
    T GetComponent()
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> list = this->get_Components()->idx_get(System::ObjectExt::GetType<T>());
        if (list->get_Count() == 0)
        {
            return System::Default<T>();
        }
        return System::AsCast<T>(list->idx_get(0));
    }
    
    template <typename T>
    T GetNearestComponent(Microsoft::Xna::Framework::Vector2 nearestTo)
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> components = this->template GetComponents<T>();
        T t = System::Default<T>();
        float num = 0.f;
        
        {
            auto component_enumerator = (components)->GetEnumerator();
            while (component_enumerator->MoveNext())
            {
                auto&& component = component_enumerator->get_Current();
                
                T t2 = System::ExplicitCast<T>((System::ExplicitCast<System::Object>(component)));
                float num2 = Microsoft::Xna::Framework::Vector2::DistanceSquared(nearestTo, t2->get_Entity()->Position);
                if (System::ObjectExt::UnknownIsNull(t) || num2 < num)
                {
                    t = t2;
                    num = num2;
                }
            }
        }
        return t;
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> GetComponents()
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        return this->get_Components()->idx_get(System::ObjectExt::GetType<T>());
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> GetComponentsCopy()
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        return System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Component>>>(this->template GetComponents<T>());
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::IEnumerator<T>> EnumerateComponents()
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        
        {
            auto component_enumerator = (this->get_Components()->idx_get(System::ObjectExt::GetType<T>()))->GetEnumerator();
            while (component_enumerator->MoveNext())
            {
                auto&& component = component_enumerator->get_Current();
                
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return component as T;
                
            }
        }
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator> enumerator = System::Default<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator>>();
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
    }
    
    template <typename T>
    int32_t CountComponents()
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        return this->get_Components()->idx_get(System::ObjectExt::GetType<T>())->get_Count();
    }
    
    void LogEntities();
    void LogComponents();
    
protected:

    void EntityAdded(System::SharedPtr<Entity> entity);
    void EntityRemoved(System::SharedPtr<Entity> entity);
    void ComponentAdded(System::SharedPtr<Component> component);
    void ComponentRemoved(System::SharedPtr<Component> component);
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>>>> pr_TrackedEntityTypes;
    
    static void set_TrackedEntityTypes(System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>>>> value);
    
    static System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>>>> pr_TrackedComponentTypes;
    
    static void set_TrackedComponentTypes(System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>>>> value);
    
    static System::SharedPtr<System::Collections::Generic::HashSet<System::TypeInfo>> pr_StoredEntityTypes;
    
    static void set_StoredEntityTypes(System::SharedPtr<System::Collections::Generic::HashSet<System::TypeInfo>> value);
    
    static System::SharedPtr<System::Collections::Generic::HashSet<System::TypeInfo>> pr_StoredComponentTypes;
    
    static void set_StoredComponentTypes(System::SharedPtr<System::Collections::Generic::HashSet<System::TypeInfo>> value);
    
    System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>>>> pr_Entities;
    
    void set_Entities(System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>>>> value);
    
    System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>>>> pr_Components;
    
    void set_Components(System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>>>> value);
    
    static System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>> GetSubclasses(const System::TypeInfo& type);
    
};

} // namespace Monocle


