#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000025 RID: 37
// (Invoke) Token: 0x06000026 RID: 38
using SOUND_PCMREADCALLBACK = System::MulticastDelegate<RESULT(IntPtr, IntPtr, uint32_t)>;
} // namespace FMOD


