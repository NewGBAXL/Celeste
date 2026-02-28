#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200006A RID: 106
// (Invoke) Token: 0x06000371 RID: 881
using DSP_GETLISTENERATTRIBUTES_FUNC = System::MulticastDelegate<RESULT(DSP_STATE&, int32_t&, IntPtr)>;
} // namespace FMOD


