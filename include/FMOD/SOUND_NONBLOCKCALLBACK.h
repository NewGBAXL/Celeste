#pragma once

#include <system/multicast_delegate.h>

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000024 RID: 36
// (Invoke) Token: 0x06000022 RID: 34
using SOUND_NONBLOCKCALLBACK = System::MulticastDelegate<RESULT(IntPtr, RESULT)>;
} // namespace FMOD


