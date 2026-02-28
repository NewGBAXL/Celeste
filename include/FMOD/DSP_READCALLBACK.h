#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000054 RID: 84
// (Invoke) Token: 0x06000319 RID: 793
using DSP_READCALLBACK = System::MulticastDelegate<RESULT(DSP_STATE&, IntPtr, IntPtr, uint32_t, int32_t, int32_t&)>;
} // namespace FMOD


