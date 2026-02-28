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

// Token: 0x02000063 RID: 99
// (Invoke) Token: 0x06000355 RID: 853
using DSP_REALLOC_FUNC = System::MulticastDelegate<IntPtr(IntPtr, uint32_t, MEMORY_TYPE, StringWrapper)>;
} // namespace FMOD


