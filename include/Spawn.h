#pragma once

#include <system/shared_ptr.h>
#include <system/multicast_delegate.h>

#include "EntityID.h"

namespace Celeste
{
class EntityData;
class Level;
} // namespace Celeste

namespace Celeste {

// Token: 0x020001BC RID: 444
// (Invoke) Token: 0x06000F53 RID: 3923
using Spawn = System::MulticastDelegate<void(System::SharedPtr<Level>, System::SharedPtr<EntityData>, Microsoft::Xna::Framework::Vector2, EntityID)>;
} // namespace Celeste


