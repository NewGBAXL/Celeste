#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200005E RID: 94
// (Invoke) Token: 0x06000341 RID: 833
using DSP_GETPARAM_DATA_CALLBACK = System::MulticastDelegate<RESULT(DSP_STATE&, int32_t, IntPtr&, uint32_t&, IntPtr)>;
} // namespace FMOD


