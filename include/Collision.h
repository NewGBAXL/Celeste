#pragma once

#include <system/multicast_delegate.h>

#include "CollisionData.h"

namespace Celeste {

// Token: 0x02000375 RID: 885
// (Invoke) Token: 0x06001C0D RID: 7181
using Collision = System::MulticastDelegate<void(CollisionData)>;
} // namespace Celeste


