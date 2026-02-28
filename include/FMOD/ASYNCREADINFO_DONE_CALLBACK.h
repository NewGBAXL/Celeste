#pragma once

#include <system/multicast_delegate.h>

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000020 RID: 32
// (Invoke) Token: 0x06000012 RID: 18
using ASYNCREADINFO_DONE_CALLBACK = System::MulticastDelegate<RESULT(IntPtr, RESULT)>;
} // namespace FMOD


