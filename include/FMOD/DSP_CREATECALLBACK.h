#pragma once

#include <system/multicast_delegate.h>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000050 RID: 80
// (Invoke) Token: 0x06000309 RID: 777
using DSP_CREATECALLBACK = System::MulticastDelegate<RESULT(DSP_STATE&)>;
} // namespace FMOD


