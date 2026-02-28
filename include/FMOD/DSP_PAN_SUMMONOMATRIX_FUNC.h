#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200006E RID: 110
// (Invoke) Token: 0x06000381 RID: 897
using DSP_PAN_SUMMONOMATRIX_FUNC = System::MulticastDelegate<RESULT(DSP_STATE&, int32_t, float, float, IntPtr)>;
} // namespace FMOD


