#include "Monocle/Pooler.h"

#include <system/scope_guard.h>
#include <system/reflection/constructor_info.h>
#include <system/reflection/assembly.h>
#include <system/exceptions.h>
#include <system/collections/keyvalue_pair.h>
#include <system/array.h>

#include "Monocle/Pooled.h"
#include "Monocle/Engine.h"
#include "Monocle/Commands_.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(2231938658u, ::Monocle::Pooler, ThisTypeBaseTypesInfo);

System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::Queue<System::SharedPtr<Entity>>>>> Pooler::get_Pools()
{
    return pr_Pools;
}

void Pooler::set_Pools(System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::Queue<System::SharedPtr<Entity>>>>> value)
{
    pr_Pools = value;
}

Pooler::Pooler()
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_Pools(System::MakeObject<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::Queue<System::SharedPtr<Entity>>>>>());
    
    {
        for (System::TypeInfo type : System::Reflection::Assembly::GetEntryAssembly()->GetTypes())
        {
            if (type.GetCustomAttributes(System::ObjectExt::GetType<Pooled>(), false)->get_Length() != 0)
            {
                if (!System::ObjectExt::GetType<Entity>().IsAssignableFrom(type))
                {
                    throw System::Exception(System::String(u"Type '") + type.get_Name() + u"' cannot be Pooled because it doesn't derive from Entity");
                }
                if (type.GetConstructor(System::TypeInfo::EmptyTypes) == nullptr)
                {
                    throw System::Exception(System::String(u"Type '") + type.get_Name() + u"' cannot be Pooled because it doesn't have a parameterless constructor");
                }
                this->get_Pools()->Add(type, System::MakeObject<System::Collections::Generic::Queue<System::SharedPtr<Entity>>>());
            }
        }
        
    }
}

void Pooler::EntityRemoved(System::SharedPtr<Entity> entity)
{
    System::TypeInfo type = System::ObjectExt::GetType(entity);
    if (this->get_Pools()->ContainsKey(type))
    {
        this->get_Pools()->idx_get(type)->Enqueue(entity);
    }
}

void Pooler::Log()
{
    if (this->get_Pools()->get_Count() == 0)
    {
        Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(u"No Entity types are marked as Pooled!"));
    }
    
    {
        auto keyValuePair_enumerator = (this->get_Pools())->GetEnumerator();
        while (keyValuePair_enumerator->MoveNext())
        {
            auto&& keyValuePair = keyValuePair_enumerator->get_Current();
            
            System::String obj = keyValuePair.get_Key().get_Name() + u" : " + keyValuePair.get_Value()->get_Count();
            Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(obj));
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Pooler::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::Pooler::pr_Pools", this->pr_Pools);
}
#endif

} // namespace Monocle
