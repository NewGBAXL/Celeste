#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000071 RID: 113
// (Invoke) Token: 0x0600038D RID: 909
using DSP_PAN_SUMMONOTOSURROUNDMATRIX_FUNC = System::MulticastDelegate<RESULT(DSP_STATE&, int32_t, float, float, float, float, int32_t, IntPtr)>;
} // namespace FMOD


