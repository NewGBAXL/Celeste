#pragma once

#include <system/multicast_delegate.h>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class DSP_PAN_3D_ROLLOFF_TYPE;
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000073 RID: 115
// (Invoke) Token: 0x06000395 RID: 917
using DSP_PAN_GETROLLOFFGAIN_FUNC = System::MulticastDelegate<RESULT(DSP_STATE&, DSP_PAN_3D_ROLLOFF_TYPE, float, float, float, float&)>;
} // namespace FMOD


