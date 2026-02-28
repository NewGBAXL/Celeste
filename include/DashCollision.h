#pragma once

#include <system/shared_ptr.h>
#include <system/multicast_delegate.h>

namespace Celeste
{
enum class DashCollisionResults;
class Player;
} // namespace Celeste

namespace Celeste {

// Token: 0x0200037B RID: 891
// (Invoke) Token: 0x06001C45 RID: 7237
using DashCollision = System::MulticastDelegate<DashCollisionResults(System::SharedPtr<Player>, Microsoft::Xna::Framework::Vector2)>;
} // namespace Celeste


