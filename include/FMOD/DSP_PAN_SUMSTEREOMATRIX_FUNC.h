#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200006F RID: 111
// (Invoke) Token: 0x06000385 RID: 901
using DSP_PAN_SUMSTEREOMATRIX_FUNC = System::MulticastDelegate<RESULT(DSP_STATE&, int32_t, float, float, float, int32_t, IntPtr)>;
} // namespace FMOD


