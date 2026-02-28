#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000068 RID: 104
// (Invoke) Token: 0x06000369 RID: 873
using DSP_GETSPEAKERMODE_FUNC = System::MulticastDelegate<RESULT(DSP_STATE&, int32_t&, int32_t&)>;
} // namespace FMOD


