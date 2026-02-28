#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200006D RID: 109
// (Invoke) Token: 0x0600037D RID: 893
using DSP_DFT_IFFTREAL_FUNC = System::MulticastDelegate<RESULT(DSP_STATE&, int32_t, IntPtr, IntPtr, IntPtr, int32_t)>;
} // namespace FMOD


