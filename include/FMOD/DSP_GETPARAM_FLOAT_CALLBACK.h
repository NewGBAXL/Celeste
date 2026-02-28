#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200005B RID: 91
// (Invoke) Token: 0x06000335 RID: 821
using DSP_GETPARAM_FLOAT_CALLBACK = System::MulticastDelegate<RESULT(DSP_STATE&, int32_t, float&, IntPtr)>;
} // namespace FMOD


