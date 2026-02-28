#pragma once

#include <system/multicast_delegate.h>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000061 RID: 97
// (Invoke) Token: 0x0600034D RID: 845
using DSP_SYSTEM_MIX_CALLBACK = System::MulticastDelegate<RESULT(DSP_STATE&, int32_t)>;
} // namespace FMOD


