#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000053 RID: 83
// (Invoke) Token: 0x06000315 RID: 789
using DSP_SETPOSITIONCALLBACK = System::MulticastDelegate<RESULT(DSP_STATE&, uint32_t)>;
} // namespace FMOD


