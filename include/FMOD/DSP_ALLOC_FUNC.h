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

// Token: 0x02000062 RID: 98
// (Invoke) Token: 0x06000351 RID: 849
using DSP_ALLOC_FUNC = System::MulticastDelegate<IntPtr(uint32_t, MEMORY_TYPE, StringWrapper)>;
} // namespace FMOD


