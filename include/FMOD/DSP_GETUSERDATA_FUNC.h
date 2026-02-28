#pragma once

#include <system/multicast_delegate.h>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200006B RID: 107
// (Invoke) Token: 0x06000375 RID: 885
using DSP_GETUSERDATA_FUNC = System::MulticastDelegate<RESULT(DSP_STATE&, IntPtr&)>;
} // namespace FMOD


