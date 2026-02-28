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

// Token: 0x0200002E RID: 46
// (Invoke) Token: 0x0600004A RID: 74
using MEMORY_REALLOC_CALLBACK = System::MulticastDelegate<IntPtr(IntPtr, uint32_t, MEMORY_TYPE, StringWrapper)>;
} // namespace FMOD


