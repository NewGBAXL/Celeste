#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class DSP_PAN_SURROUND_FLAGS;
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000070 RID: 112
// (Invoke) Token: 0x06000389 RID: 905
using DSP_PAN_SUMSURROUNDMATRIX_FUNC = System::MulticastDelegate<RESULT(DSP_STATE&, int32_t, int32_t, float, float, float, float, float, int32_t, IntPtr, DSP_PAN_SURROUND_FLAGS)>;
} // namespace FMOD


