#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/StringWrapper.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000027 RID: 39
// (Invoke) Token: 0x0600002E RID: 46
using FILE_OPENCALLBACK = System::MulticastDelegate<RESULT(StringWrapper, uint32_t&, IntPtr&, IntPtr)>;
} // namespace FMOD


