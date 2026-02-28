#include "Monocle/Cache.h"

#include <system/collections/keyvalue_pair.h>
#include <system/collections/ienumerator.h>

namespace Monocle {

System::SharedPtr<System::Collections::Generic::Dictionary<System::TypeInfo, System::SharedPtr<System::Collections::Generic::Stack<System::SharedPtr<Entity>>>>> Cache::cache;

void Cache::ClearAll()
{
    if (Cache::cache != nullptr)
    {
        auto keyValuePair_enumerator = (Cache::cache)->GetEnumerator();
        while (keyValuePair_enumerator->MoveNext())
        {
            auto&& keyValuePair = keyValuePair_enumerator->get_Current();
            
            keyValuePair.get_Value()->Clear();
        }
    }
}

} // namespace Monocle
