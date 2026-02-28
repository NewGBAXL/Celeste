#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200005C RID: 92
// (Invoke) Token: 0x06000339 RID: 825
using DSP_GETPARAM_INT_CALLBACK = System::MulticastDelegate<RESULT(DSP_STATE&, int32_t, int32_t&, IntPtr)>;
} // namespace FMOD


