#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000058 RID: 88
// (Invoke) Token: 0x06000329 RID: 809
using DSP_SETPARAM_INT_CALLBACK = System::MulticastDelegate<RESULT(DSP_STATE&, int32_t, int32_t)>;
} // namespace FMOD


