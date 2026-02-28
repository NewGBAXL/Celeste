#pragma once

#include <system/string.h>

#include "Spawn.h"
#include "EntityID.h"

namespace Celeste
{
class EntityData;
class Level;
} // namespace Celeste
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001BD RID: 445
class SpawnManager
{
    typedef SpawnManager ThisType;
    
public:

    static System::SharedPtr<System::Collections::Generic::Dictionary<System::String, Spawn>> SpawnActions;
    
    static void Init();
    
public:
    SpawnManager() = delete;
};

} // namespace Celeste


