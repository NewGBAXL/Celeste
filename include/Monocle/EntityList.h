#pragma once

#include <system/details/dispose_guard.h>
#include <system/comparison.h>
#include <system/collections/ienumerable.h>

#include "Monocle/Entity.h"

namespace Monocle
{
class Camera;
class Entity;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class HashSet;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Monocle {

// Token: 0x02000114 RID: 276
class EntityList : public System::Collections::Generic::IEnumerable<System::SharedPtr<Monocle::Entity>>
{
    typedef EntityList ThisType;
    typedef System::Collections::Generic::IEnumerable<System::SharedPtr<Monocle::Entity>> BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend class Scene;
    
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

    System::SharedPtr<Monocle::Scene> get_Scene();
    int32_t get_Count();
    
    static System::Comparison<System::SharedPtr<Entity>> CompareDepth;
    
    void UpdateLists();
    void Add(System::SharedPtr<Entity> entity);
    void Remove(System::SharedPtr<Entity> entity);
    void Add(System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> entities);
    void Remove(System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> entities);
    void Add(const System::ArrayPtr<System::SharedPtr<Entity>>& entities);
    void Remove(const System::ArrayPtr<System::SharedPtr<Entity>>& entities);
    
    System::SharedPtr<Entity> idx_get(int32_t index);
    
    // Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
    // We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
    #if defined(__MSVC__)
    #pragma warning( push )
    #pragma warning(disable : 4715)
    #pragma warning(disable : 4700)
    #pragma warning(disable : 4701)
    #elif defined(__GNUC__)
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wreturn-type"
    #endif
    template <typename T>
    int32_t AmountOf()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        int32_t num = 0;
        {
            System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator>(this->entities->GetEnumerator());
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
            // ------------------------------------------
            
            try
            {
                while (enumerator->MoveNext())
                {
                    if (System::ObjectExt::Is<T>(enumerator->get_Current()))
                    {
                        num++;
                    }
                }
            }
            catch(...)
            {
                __dispose_guard_0.SetCurrentException(std::current_exception());
            }
        }
        return num;
    }
    #if defined(__MSVC__)
    #pragma warning( pop )
    #elif defined(__GNUC__)
    #pragma GCC diagnostic pop
    #endif
    
    template <typename T>
    T FindFirst()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        
        {
            auto entity_enumerator = (this->entities)->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                if (System::ObjectExt::Is<T>(entity))
                {
                    return System::AsCast<T>(entity);
                }
            }
        }
        return System::Default<T>();
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::List<T>> FindAll()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        System::SharedPtr<System::Collections::Generic::List<T>> list = System::MakeObject<System::Collections::Generic::List<T>>();
        
        {
            auto entity_enumerator = (this->entities)->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                if (System::ObjectExt::Is<T>(entity))
                {
                    list->Add(System::AsCast<T>(entity));
                }
            }
        }
        return list;
    }
    
    template <typename T>
    void With(System::Action<T> action)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        auto entity_enumerator = (this->entities)->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            if (System::ObjectExt::Is<T>(entity))
            {
                action(System::AsCast<T>(entity));
            }
        }
    }
    
    System::SharedPtr<System::Collections::Generic::IEnumerator<System::SharedPtr<Entity>>> GetEnumerator() override;
    System::ArrayPtr<System::SharedPtr<Entity>> ToArray();
    bool HasVisibleEntities(int32_t matchTags);
    void Render();
    void RenderOnly(int32_t matchTags);
    void RenderOnlyFullMatch(int32_t matchTags);
    void RenderExcept(int32_t excludeTags);
    void DebugRender(System::SharedPtr<Camera> camera);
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

    EntityList(System::SharedPtr<Monocle::Scene> scene);
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(EntityList, CODEPORTING_ARGS(System::SharedPtr<Monocle::Scene> scene));
    void MarkUnsorted();
    void Update();
    void HandleGraphicsReset();
    void HandleGraphicsCreate();
    
    virtual ~EntityList();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Scene> pr_Scene;
    
    void set_Scene(System::SharedPtr<Monocle::Scene> value);
    
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> entities;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> toAdd;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> toAwake;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> toRemove;
    System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<Entity>>> current;
    System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<Entity>>> adding;
    System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<Entity>>> removing;
    bool unsorted;
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Monocle


