#include "SpawnManager.h"

#include <system/type_info.h>
#include <system/string_comparer.h>
#include <system/reflection/method_info.h>
#include <system/reflection/assembly.h>
#include <system/object_ext.h>
#include <system/multicast_delegate.h>
#include <system/delegate.h>
#include <system/collections/dictionary.h>
#include <system/attribute.h>
#include <system/array.h>

#include "SpawnerAttribute.h"
#include "SpawnableAttribute.h"
#include "Level.h"
#include "EntityData.h"

namespace Celeste {

System::SharedPtr<System::Collections::Generic::Dictionary<System::String, Spawn>> SpawnManager::SpawnActions = System::MakeObject<System::Collections::Generic::Dictionary<System::String, Spawn>>(System::StringComparer::get_InvariantCultureIgnoreCase());

void SpawnManager::Init()
{
    for (System::TypeInfo type : System::Reflection::Assembly::GetCallingAssembly()->GetTypes())
    {
        if (System::Reflection::CustomAttributeExtensions::GetCustomAttribute(type, System::ObjectExt::GetType<SpawnableAttribute>()) != nullptr)
        {
            for (System::SharedPtr<System::Reflection::MethodInfo> methodInfo : type.GetMethods())
            {
                System::SharedPtr<SpawnerAttribute> spawnerAttribute = System::AsCast<Celeste::SpawnerAttribute>(System::Reflection::CustomAttributeExtensions::GetCustomAttribute(methodInfo, System::ObjectExt::GetType<SpawnerAttribute>()));
                if (methodInfo->get_IsStatic() && spawnerAttribute != nullptr)
                {
                    System::String name = spawnerAttribute->Name;
                    if (name == nullptr)
                    {
                        name = type.get_Name();
                    }
                    SpawnManager::SpawnActions->Add(name, System::ExplicitCast<Celeste::Spawn>(methodInfo->CreateDelegate(System::ObjectExt::GetType<Spawn>())));
                }
            }
            
        }
    }
    
}

} // namespace Celeste
