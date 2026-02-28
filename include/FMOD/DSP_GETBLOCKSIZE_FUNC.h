#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000067 RID: 103
// (Invoke) Token: 0x06000365 RID: 869
using DSP_GETBLOCKSIZE_FUNC = System::MulticastDelegate<RESULT(DSP_STATE&, uint32_t&)>;
} // namespace FMOD


