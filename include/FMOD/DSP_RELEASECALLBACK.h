#pragma once

#include <system/multicast_delegate.h>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000051 RID: 81
// (Invoke) Token: 0x0600030D RID: 781
using DSP_RELEASECALLBACK = System::MulticastDelegate<RESULT(DSP_STATE&)>;
} // namespace FMOD


