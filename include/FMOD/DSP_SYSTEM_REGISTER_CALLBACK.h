#pragma once

#include <system/multicast_delegate.h>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200005F RID: 95
// (Invoke) Token: 0x06000345 RID: 837
using DSP_SYSTEM_REGISTER_CALLBACK = System::MulticastDelegate<RESULT(DSP_STATE&)>;
} // namespace FMOD


