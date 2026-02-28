#pragma once

#include <system/multicast_delegate.h>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000052 RID: 82
// (Invoke) Token: 0x06000311 RID: 785
using DSP_RESETCALLBACK = System::MulticastDelegate<RESULT(DSP_STATE&)>;
} // namespace FMOD


