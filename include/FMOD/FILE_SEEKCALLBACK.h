#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200002A RID: 42
// (Invoke) Token: 0x0600003A RID: 58
using FILE_SEEKCALLBACK = System::MulticastDelegate<RESULT(IntPtr, uint32_t, IntPtr)>;
} // namespace FMOD


