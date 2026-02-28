#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000029 RID: 41
// (Invoke) Token: 0x06000036 RID: 54
using FILE_READCALLBACK = System::MulticastDelegate<RESULT(IntPtr, IntPtr, uint32_t, uint32_t&, IntPtr)>;
} // namespace FMOD


