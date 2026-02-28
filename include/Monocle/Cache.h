#pragma once

#include <system/type_info.h>
#include <system/object_ext.h>
#include <system/constraints.h>
#include <system/collections/stack.h>
#include <system/collections/dictionary.h>
#include <system/activator.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
} // namespace Monocle

namespace Monocle {

// Token: 0x02000120 RID: 288
class Cache
{
    typedef Cache ThisType;
    
public:

    static System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::Stack<System::SharedPtr<Entity>>>>> cache;
    
    template <typename T>
    static void Store(T instance)
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        assert_is_constructable(T);
        
        Cache::Init<T>();
        Cache::cache->idx_get(System::ObjectExt::GetType<T>())->Push(instance);
    }
    
    template <typename T>
    static T Create()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        assert_is_constructable(T);
        
        Cache::Init<T>();
        if (Cache::cache->idx_get(System::ObjectExt::GetType<T>())->get_Count() > 0)
        {
            return System::AsCast<T>(Cache::cache->idx_get(System::ObjectExt::GetType<T>())->Pop());
        }
        return System::Activator::CreateInstance<T>();
    }
    
    template <typename T>
    static void Clear()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        assert_is_constructable(T);
        
        if (Cache::cache != nullptr && Cache::cache->ContainsKey(System::ObjectExt::GetType<T>()))
        {
            Cache::cache->idx_get(System::ObjectExt::GetType<T>())->Clear();
        }
    }
    
    static void ClearAll();
    
private:

    template <typename T>
    static void Init()
    {
        typedef Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        assert_is_constructable(T);
        
        if (Cache::cache == nullptr)
        {
            Cache::cache = System::MakeObject<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::Stack<System::SharedPtr<Entity>>>>>();
        }
        if (!Cache::cache->ContainsKey(System::ObjectExt::GetType<T>()))
        {
            Cache::cache->Add(System::ObjectExt::GetType<T>(), System::MakeObject<System::Collections::Generic::Stack<System::SharedPtr<Entity>>>());
        }
    }
    
    
public:
    Cache() = delete;
};

} // namespace Monocle


