#pragma once

#include <system/collections/queue.h>
#include <system/collections/dictionary.h>
#include <system/activator.h>

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
class EntityList;
} // namespace Monocle

namespace Monocle {

// Token: 0x02000131 RID: 305
class Pooler : public System::Object
{
    typedef Pooler ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend class EntityList;
    
public:

    Pooler();
    
    template <typename T>
    T Create()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        assert_is_constructable(T);
        
        if (!this->get_Pools()->ContainsKey(System::ObjectExt::GetType<T>()))
        {
            return System::Activator::CreateInstance<T>();
        }
        System::SharedPtr<System::Collections::Generic::Queue<System::SharedPtr<Entity>>> queue = this->get_Pools()->idx_get(System::ObjectExt::GetType<T>());
        if (queue->get_Count() == 0)
        {
            return System::Activator::CreateInstance<T>();
        }
        return System::AsCast<T>(queue->Dequeue());
    }
    
    void Log();
    
protected:

    System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::Queue<System::SharedPtr<Entity>>>>> get_Pools();
    
    void EntityRemoved(System::SharedPtr<Entity> entity);
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::Queue<System::SharedPtr<Entity>>>>> pr_Pools;
    
    void set_Pools(System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::Queue<System::SharedPtr<Entity>>>>> value);
    
};

} // namespace Monocle


