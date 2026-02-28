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

// Token: 0x0200002D RID: 45
// (Invoke) Token: 0x06000046 RID: 70
using MEMORY_ALLOC_CALLBACK = System::MulticastDelegate<IntPtr(uint32_t, MEMORY_TYPE, StringWrapper)>;
} // namespace FMOD


