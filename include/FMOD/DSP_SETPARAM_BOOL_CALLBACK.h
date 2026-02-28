#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000059 RID: 89
// (Invoke) Token: 0x0600032D RID: 813
using DSP_SETPARAM_BOOL_CALLBACK = System::MulticastDelegate<RESULT(DSP_STATE&, int32_t, bool)>;
} // namespace FMOD


