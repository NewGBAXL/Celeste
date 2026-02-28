#pragma once

#include <system/multicast_delegate.h>

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000028 RID: 40
// (Invoke) Token: 0x06000032 RID: 50
using FILE_CLOSECALLBACK = System::MulticastDelegate<RESULT(IntPtr, IntPtr)>;
} // namespace FMOD


