#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000072 RID: 114
// (Invoke) Token: 0x06000391 RID: 913
using DSP_PAN_SUMSTEREOTOSURROUNDMATRIX_FUNC = System::MulticastDelegate<RESULT(DSP_STATE&, int32_t, float, float, float, float, float, int32_t, IntPtr)>;
} // namespace FMOD


