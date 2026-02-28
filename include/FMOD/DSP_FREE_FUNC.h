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

// Token: 0x02000064 RID: 100
// (Invoke) Token: 0x06000359 RID: 857
using DSP_FREE_FUNC = System::MulticastDelegate<void(IntPtr, MEMORY_TYPE, StringWrapper)>;
} // namespace FMOD


