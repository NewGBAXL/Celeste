#pragma once

#include <system/default.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/collections/ienumerable.h>
#include <system/array.h>
#include <cstdint>

#include "Monocle/Component.h"

namespace Monocle
{
class Camera;
class Component;
class Entity;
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

// Token: 0x02000113 RID: 275
class ComponentList : public System::Collections::Generic::IEnumerable<System::SharedPtr<Monocle::Component>>
{
    typedef ComponentList ThisType;
    typedef System::Collections::Generic::IEnumerable<System::SharedPtr<Monocle::Component>> BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend class Entity;
    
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

    enum class LockModes
    {
        Open,
        Locked,
        Error
    };
    
    
public:

    System::SharedPtr<Monocle::Entity> get_Entity();
    int32_t get_Count();
    
    void Add(System::SharedPtr<Component> component);
    void Remove(System::SharedPtr<Component> component);
    void Add(System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Component>>> components);
    void Remove(System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Component>>> components);
    template <typename T>
    void RemoveAll()
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        this->Remove(this->template GetAll<T>());
    }
    
    void Add(const System::ArrayPtr<System::SharedPtr<Component>>& components);
    void Remove(const System::ArrayPtr<System::SharedPtr<Component>>& components);
    
    System::SharedPtr<Component> idx_get(int32_t index);
    
    System::SharedPtr<System::Collections::Generic::IEnumerator<System::SharedPtr<Component>>> GetEnumerator() override;
    System::ArrayPtr<System::SharedPtr<Component>> ToArray();
    template <typename T>
    T Get()
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        
        {
            auto component_enumerator = (this->components)->GetEnumerator();
            while (component_enumerator->MoveNext())
            {
                auto&& component = component_enumerator->get_Current();
                
                if (System::ObjectExt::Is<T>(component))
                {
                    return System::AsCast<T>(component);
                }
            }
        }
        return System::Default<T>();
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::IEnumerable<T>> GetAll()
    {
        typedef Component BaseT_Component;
        assert_is_base_of(BaseT_Component, T);
        
        
        {
            auto component_enumerator = (this->components)->GetEnumerator();
            while (component_enumerator->MoveNext())
            {
                auto&& component = component_enumerator->get_Current();
                
                if (System::ObjectExt::Is<T>(component))
                {
                    // CSPORTCPP: Unsupported statement type YieldReturnStatement
                    //yield return component as T;
                    
                }
            }
        }
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator> enumerator = System::Default<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator>>();
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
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

    void set_Entity(System::SharedPtr<Monocle::Entity> value);
    ComponentList::LockModes get_LockMode();
    void set_LockMode(ComponentList::LockModes value);
    
    ComponentList(System::SharedPtr<Monocle::Entity> entity);
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(ComponentList, CODEPORTING_ARGS(System::SharedPtr<Monocle::Entity> entity));
    void Update();
    void Render();
    void DebugRender(System::SharedPtr<Camera> camera);
    void HandleGraphicsReset();
    void HandleGraphicsCreate();
    
    virtual ~ComponentList();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Entity> pr_Entity;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> components;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> toAdd;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> toRemove;
    System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<Component>>> current;
    System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<Component>>> adding;
    System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<Component>>> removing;
    ComponentList::LockModes lockMode;
    
};

} // namespace Monocle


