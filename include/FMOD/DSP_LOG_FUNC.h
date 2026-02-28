#pragma once

#include <system/multicast_delegate.h>
#include <system/enum_helpers.h>
#include <cstdint>

#include "FMOD/StringWrapper.h"

namespace FMOD
{
enum class DEBUG_FLAGS : uint32_t;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000065 RID: 101
// (Invoke) Token: 0x0600035D RID: 861
using DSP_LOG_FUNC = System::MulticastDelegate<void(DEBUG_FLAGS, StringWrapper, int32_t, StringWrapper, StringWrapper)>;
} // namespace FMOD


