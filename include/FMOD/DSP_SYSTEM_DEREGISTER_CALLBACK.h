#pragma once

#include <system/multicast_delegate.h>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000060 RID: 96
// (Invoke) Token: 0x06000349 RID: 841
using DSP_SYSTEM_DEREGISTER_CALLBACK = System::MulticastDelegate<RESULT(DSP_STATE&)>;
} // namespace FMOD


