#pragma once

#include <system/multicast_delegate.h>
#include <system/enum_helpers.h>
#include <cstdint>

namespace FMOD
{
enum class RESULT;
enum class TIMEUNIT : uint32_t;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000026 RID: 38
// (Invoke) Token: 0x0600002A RID: 42
using SOUND_PCMSETPOSCALLBACK = System::MulticastDelegate<RESULT(IntPtr, int32_t, uint32_t, TIMEUNIT)>;
} // namespace FMOD


