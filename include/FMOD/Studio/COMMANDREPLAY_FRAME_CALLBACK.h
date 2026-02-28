#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

namespace Studio {

// Token: 0x020000D7 RID: 215
// (Invoke) Token: 0x060003AD RID: 941
using COMMANDREPLAY_FRAME_CALLBACK = System::MulticastDelegate<RESULT(IntPtr, int32_t, float, IntPtr)>;
} // namespace Studio
} // namespace FMOD


