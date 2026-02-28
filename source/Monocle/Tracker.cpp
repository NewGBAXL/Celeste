#include "Monocle/Tracker.h"

#include <system/scope_guard.h>
#include <system/reflection/assembly.h>
#include <system/exceptions.h>
#include <system/details/dispose_guard.h>
#include <system/collections/keyvalue_pair.h>

#include "Monocle/Tracked.h"
#include "Monocle/Engine.h"
#include "Monocle/Commands_.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(2951911775u, ::Monocle::Tracker, ThisTypeBaseTypesInfo);

System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>>>> Tracker::pr_TrackedEntityTypes;
System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>>>> Tracker::pr_TrackedComponentTypes;
System::SharedPtr<System::Collections::Generic::HashSet<System::TypeInfo>> Tracker::pr_StoredEntityTypes;
System::SharedPtr<System::Collections::Generic::HashSet<System::TypeInfo>> Tracker::pr_StoredComponentTypes;

System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>>>> Tracker::get_TrackedEntityTypes()
{
    return pr_TrackedEntityTypes;
}

void Tracker::set_TrackedEntityTypes(System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>>>> value)
{
    pr_TrackedEntityTypes = value;
}

System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>>>> Tracker::get_TrackedComponentTypes()
{
    return pr_TrackedComponentTypes;
}

void Tracker::set_TrackedComponentTypes(System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>>>> value)
{
    pr_TrackedComponentTypes = value;
}

System::SharedPtr<System::Collections::Generic::HashSet<System::TypeInfo>> Tracker::get_StoredEntityTypes()
{
    return pr_StoredEntityTypes;
}

void Tracker::set_StoredEntityTypes(System::SharedPtr<System::Collections::Generic::HashSet<System::TypeInfo>> value)
{
    pr_StoredEntityTypes = value;
}

System::SharedPtr<System::Collections::Generic::HashSet<System::TypeInfo>> Tracker::get_StoredComponentTypes()
{
    return pr_StoredComponentTypes;
}

void Tracker::set_StoredComponentTypes(System::SharedPtr<System::Collections::Generic::HashSet<System::TypeInfo>> value)
{
    pr_StoredComponentTypes = value;
}

System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>>>> Tracker::get_Entities()
{
    return pr_Entities;
}

void Tracker::set_Entities(System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>>>> value)
{
    pr_Entities = value;
}

System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>>>> Tracker::get_Components()
{
    return pr_Components;
}

void Tracker::set_Components(System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>>>> value)
{
    pr_Components = value;
}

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
void Tracker::Initialize()
{
    Tracker::set_TrackedEntityTypes(System::MakeObject<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>>>>());
    Tracker::set_TrackedComponentTypes(System::MakeObject<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>>>>());
    Tracker::set_StoredEntityTypes(System::MakeObject<System::Collections::Generic::HashSet<System::TypeInfo>>());
    Tracker::set_StoredComponentTypes(System::MakeObject<System::Collections::Generic::HashSet<System::TypeInfo>>());
    
    {
        for (System::TypeInfo type : System::Reflection::Assembly::GetEntryAssembly()->GetTypes())
        {
            System::ArrayPtr<System::SharedPtr<System::Object>> customAttributes = type.GetCustomAttributes(System::ObjectExt::GetType<Tracked>(), false);
            if (customAttributes->get_Length() != 0)
            {
                bool inherited = (System::AsCast<Monocle::Tracked>(customAttributes[0]))->Inherited;
                if (System::ObjectExt::GetType<Entity>().IsAssignableFrom(type))
                {
                    if (!type.get_IsAbstract())
                    {
                        if (!Tracker::get_TrackedEntityTypes()->ContainsKey(type))
                        {
                            Tracker::get_TrackedEntityTypes()->Add(type, System::MakeObject<System::Collections::Generic::List<System::TypeInfo>>());
                        }
                        Tracker::get_TrackedEntityTypes()->idx_get(type)->Add(type);
                    }
                    Tracker::get_StoredEntityTypes()->TryAdd(type);
                    if (!inherited)
                    {
                        goto IL_216;
                    }
                    {
                        System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::TypeInfo>::Enumerator>(Tracker::GetSubclasses(type)->GetEnumerator());
                        // Clearing resources under 'using' statement
                        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
                        // ------------------------------------------
                        
                        try
                        {
                            while (enumerator->MoveNext())
                            {
                                System::TypeInfo type2 = enumerator->get_Current();
                                if (!type2.get_IsAbstract())
                                {
                                    if (!Tracker::get_TrackedEntityTypes()->ContainsKey(type2))
                                    {
                                        Tracker::get_TrackedEntityTypes()->Add(type2, System::MakeObject<System::Collections::Generic::List<System::TypeInfo>>());
                                    }
                                    Tracker::get_TrackedEntityTypes()->idx_get(type2)->Add(type);
                                }
                            }
                            goto IL_216;
                        }
                        catch(...)
                        {
                            __dispose_guard_0.SetCurrentException(std::current_exception());
                        }
                    }
                }
                if (System::ObjectExt::GetType<Component>().IsAssignableFrom(type))
                {
                    if (!type.get_IsAbstract())
                    {
                        if (!Tracker::get_TrackedComponentTypes()->ContainsKey(type))
                        {
                            Tracker::get_TrackedComponentTypes()->Add(type, System::MakeObject<System::Collections::Generic::List<System::TypeInfo>>());
                        }
                        Tracker::get_TrackedComponentTypes()->idx_get(type)->Add(type);
                    }
                    Tracker::get_StoredComponentTypes()->TryAdd(type);
                    if (!inherited)
                    {
                        goto IL_216;
                    }
                    {
                        System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::TypeInfo>::Enumerator>(Tracker::GetSubclasses(type)->GetEnumerator());
                        // Clearing resources under 'using' statement
                        System::Details::DisposeGuard<1> __dispose_guard_1({ enumerator});
                        // ------------------------------------------
                        
                        try
                        {
                            while (enumerator->MoveNext())
                            {
                                System::TypeInfo type3 = enumerator->get_Current();
                                if (!type3.get_IsAbstract())
                                {
                                    if (!Tracker::get_TrackedComponentTypes()->ContainsKey(type3))
                                    {
                                        Tracker::get_TrackedComponentTypes()->Add(type3, System::MakeObject<System::Collections::Generic::List<System::TypeInfo>>());
                                    }
                                    Tracker::get_TrackedComponentTypes()->idx_get(type3)->Add(type);
                                }
                            }
                            goto IL_216;
                        }
                        catch(...)
                        {
                            __dispose_guard_1.SetCurrentException(std::current_exception());
                        }
                    }
                }
                throw System::Exception(System::String(u"Type '") + type.get_Name() + u"' cannot be Tracked because it does not derive from Entity or Component");
            }
            IL_216:
             ;
        }
        
    }
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>> Tracker::GetSubclasses(const System::TypeInfo& type)
{
    System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>> list = System::MakeObject<System::Collections::Generic::List<System::TypeInfo>>();
    
    {
        for (System::TypeInfo type2 : System::Reflection::Assembly::GetEntryAssembly()->GetTypes())
        {
            if (type != type2 && type.IsAssignableFrom(type2))
            {
                list->Add(type2);
            }
        }
        
    }
    return list;
}

Tracker::Tracker()
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_Entities(System::MakeObject<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>>>>(Tracker::get_TrackedEntityTypes()->get_Count()));
    
    {
        auto key_enumerator = (Tracker::get_StoredEntityTypes())->GetEnumerator();
        while (key_enumerator->MoveNext())
        {
            auto&& key = key_enumerator->get_Current();
            
            this->get_Entities()->Add(key, System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Entity>>>());
        }
    }
    this->set_Components(System::MakeObject<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>>>>(Tracker::get_TrackedComponentTypes()->get_Count()));
    
    {
        auto key2_enumerator = (Tracker::get_StoredComponentTypes())->GetEnumerator();
        while (key2_enumerator->MoveNext())
        {
            auto&& key2 = key2_enumerator->get_Current();
            
            this->get_Components()->Add(key2, System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Component>>>());
        }
    }
}

void Tracker::EntityAdded(System::SharedPtr<Entity> entity)
{
    System::TypeInfo type = System::ObjectExt::GetType(entity);
    System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>> list;
    if (Tracker::get_TrackedEntityTypes()->TryGetValue(type, list))
    {
        auto key_enumerator = (list)->GetEnumerator();
        while (key_enumerator->MoveNext())
        {
            auto&& key = key_enumerator->get_Current();
            
            this->get_Entities()->idx_get(key)->Add(entity);
        }
    }
}

void Tracker::EntityRemoved(System::SharedPtr<Entity> entity)
{
    System::TypeInfo type = System::ObjectExt::GetType(entity);
    System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>> list;
    if (Tracker::get_TrackedEntityTypes()->TryGetValue(type, list))
    {
        auto key_enumerator = (list)->GetEnumerator();
        while (key_enumerator->MoveNext())
        {
            auto&& key = key_enumerator->get_Current();
            
            this->get_Entities()->idx_get(key)->Remove(entity);
        }
    }
}

void Tracker::ComponentAdded(System::SharedPtr<Component> component)
{
    System::TypeInfo type = System::ObjectExt::GetType(component);
    System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>> list;
    if (Tracker::get_TrackedComponentTypes()->TryGetValue(type, list))
    {
        auto key_enumerator = (list)->GetEnumerator();
        while (key_enumerator->MoveNext())
        {
            auto&& key = key_enumerator->get_Current();
            
            this->get_Components()->idx_get(key)->Add(component);
        }
    }
}

void Tracker::ComponentRemoved(System::SharedPtr<Component> component)
{
    System::TypeInfo type = System::ObjectExt::GetType(component);
    System::SharedPtr<System::Collections::Generic::List<System::TypeInfo>> list;
    if (Tracker::get_TrackedComponentTypes()->TryGetValue(type, list))
    {
        auto key_enumerator = (list)->GetEnumerator();
        while (key_enumerator->MoveNext())
        {
            auto&& key = key_enumerator->get_Current();
            
            this->get_Components()->idx_get(key)->Remove(component);
        }
    }
}

void Tracker::LogEntities()
{
    auto keyValuePair_enumerator = (this->get_Entities())->GetEnumerator();
    while (keyValuePair_enumerator->MoveNext())
    {
        auto&& keyValuePair = keyValuePair_enumerator->get_Current();
        
        System::String obj = keyValuePair.get_Key().get_Name() + u" : " + keyValuePair.get_Value()->get_Count();
        Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(obj));
    }
}

void Tracker::LogComponents()
{
    auto keyValuePair_enumerator = (this->get_Components())->GetEnumerator();
    while (keyValuePair_enumerator->MoveNext())
    {
        auto&& keyValuePair = keyValuePair_enumerator->get_Current();
        
        System::String obj = keyValuePair.get_Key().get_Name() + u" : " + keyValuePair.get_Value()->get_Count();
        Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(obj));
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Tracker::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::Tracker::pr_Entities", this->pr_Entities);
    result.Add("Monocle::Tracker::pr_Components", this->pr_Components);
}
#endif

} // namespace Monocle
