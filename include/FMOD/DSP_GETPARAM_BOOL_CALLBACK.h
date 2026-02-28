#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200005D RID: 93
// (Invoke) Token: 0x0600033D RID: 829
using DSP_GETPARAM_BOOL_CALLBACK = System::MulticastDelegate<RESULT(DSP_STATE&, int32_t, bool&, IntPtr)>;
} // namespace FMOD


