#pragma once

#include <system/multicast_delegate.h>

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200002C RID: 44
// (Invoke) Token: 0x06000042 RID: 66
using FILE_ASYNCCANCELCALLBACK = System::MulticastDelegate<RESULT(IntPtr, IntPtr)>;
} // namespace FMOD


