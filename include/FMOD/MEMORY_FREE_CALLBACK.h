#pragma once

#include <system/multicast_delegate.h>
#include <system/enum_helpers.h>
#include <cstdint>

#include "FMOD/StringWrapper.h"

namespace FMOD
{
enum class MEMORY_TYPE : uint32_t;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200002F RID: 47
// (Invoke) Token: 0x0600004E RID: 78
using MEMORY_FREE_CALLBACK = System::MulticastDelegate<void(IntPtr, MEMORY_TYPE, StringWrapper)>;
} // namespace FMOD


