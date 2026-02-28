#pragma once

#include <system/multicast_delegate.h>

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

namespace Studio {

// Token: 0x020000D9 RID: 217
// (Invoke) Token: 0x060003B5 RID: 949
using COMMANDREPLAY_CREATE_INSTANCE_CALLBACK = System::MulticastDelegate<RESULT(IntPtr, IntPtr, IntPtr, IntPtr&, IntPtr)>;
} // namespace Studio
} // namespace FMOD


