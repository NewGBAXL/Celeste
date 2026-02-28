#pragma once

#include <system/multicast_delegate.h>
#include <system/enum_helpers.h>
#include <cstdint>

namespace FMOD
{
enum class RESULT;
enum class SYSTEM_CALLBACK_TYPE : uint32_t;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000022 RID: 34
// (Invoke) Token: 0x0600001A RID: 26
using SYSTEM_CALLBACK = System::MulticastDelegate<RESULT(IntPtr, SYSTEM_CALLBACK_TYPE, IntPtr, IntPtr, IntPtr)>;
} // namespace FMOD


