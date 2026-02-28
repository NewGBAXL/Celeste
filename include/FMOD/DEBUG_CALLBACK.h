#pragma once

#include <system/string.h>
#include <system/multicast_delegate.h>
#include <system/enum_helpers.h>
#include <cstdint>

namespace FMOD
{
enum class DEBUG_FLAGS : uint32_t;
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000021 RID: 33
// (Invoke) Token: 0x06000016 RID: 22
using DEBUG_CALLBACK = System::MulticastDelegate<RESULT(DEBUG_FLAGS, System::String, int32_t, System::String, System::String)>;
} // namespace FMOD


