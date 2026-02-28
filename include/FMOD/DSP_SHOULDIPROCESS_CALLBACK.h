#pragma once

#include <system/multicast_delegate.h>
#include <system/enum_helpers.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"

namespace FMOD
{
enum class CHANNELMASK : uint32_t;
enum class RESULT;
enum class SPEAKERMODE;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000055 RID: 85
// (Invoke) Token: 0x0600031D RID: 797
using DSP_SHOULDIPROCESS_CALLBACK = System::MulticastDelegate<RESULT(DSP_STATE&, bool, uint32_t, CHANNELMASK, int32_t, SPEAKERMODE)>;
} // namespace FMOD


