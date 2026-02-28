#pragma once

#include <system/multicast_delegate.h>

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200002B RID: 43
// (Invoke) Token: 0x0600003E RID: 62
using FILE_ASYNCREADCALLBACK = System::MulticastDelegate<RESULT(IntPtr, IntPtr, IntPtr)>;
} // namespace FMOD


