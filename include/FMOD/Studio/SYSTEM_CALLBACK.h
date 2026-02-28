#pragma once

#include <system/multicast_delegate.h>
#include <system/enum_helpers.h>
#include <cstdint>

namespace FMOD
{
enum class RESULT;
namespace Studio
{
enum class SYSTEM_CALLBACK_TYPE : uint32_t;
} // namespace Studio
} // namespace FMOD

namespace FMOD {

namespace Studio {

// Token: 0x020000C1 RID: 193
// (Invoke) Token: 0x0600039E RID: 926
using SYSTEM_CALLBACK = System::MulticastDelegate<RESULT(IntPtr, SYSTEM_CALLBACK_TYPE, IntPtr, IntPtr)>;
} // namespace Studio
} // namespace FMOD


