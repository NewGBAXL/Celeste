#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200005A RID: 90
// (Invoke) Token: 0x06000331 RID: 817
using DSP_SETPARAM_DATA_CALLBACK = System::MulticastDelegate<RESULT(DSP_STATE&, int32_t, IntPtr, uint32_t)>;
} // namespace FMOD


