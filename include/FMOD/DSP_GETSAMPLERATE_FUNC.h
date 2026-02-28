#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000066 RID: 102
// (Invoke) Token: 0x06000361 RID: 865
using DSP_GETSAMPLERATE_FUNC = System::MulticastDelegate<RESULT(DSP_STATE&, int32_t&)>;
} // namespace FMOD


