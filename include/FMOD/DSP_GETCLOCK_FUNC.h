#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000069 RID: 105
// (Invoke) Token: 0x0600036D RID: 877
using DSP_GETCLOCK_FUNC = System::MulticastDelegate<RESULT(DSP_STATE&, uint64_t&, uint32_t&, uint32_t&)>;
} // namespace FMOD


