#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000057 RID: 87
// (Invoke) Token: 0x06000325 RID: 805
using DSP_SETPARAM_FLOAT_CALLBACK = System::MulticastDelegate<RESULT(DSP_STATE&, int32_t, float)>;
} // namespace FMOD


