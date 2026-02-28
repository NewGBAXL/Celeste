#pragma once

#include <system/multicast_delegate.h>
#include <system/enum_helpers.h>
#include <cstdint>

namespace FMOD
{
enum class RESULT;
namespace Studio
{
enum class EVENT_CALLBACK_TYPE : uint32_t;
} // namespace Studio
} // namespace FMOD

namespace FMOD {

namespace Studio {

// Token: 0x020000D6 RID: 214
// (Invoke) Token: 0x060003A9 RID: 937
using EVENT_CALLBACK = System::MulticastDelegate<RESULT(EVENT_CALLBACK_TYPE, IntPtr, IntPtr)>;
} // namespace Studio
} // namespace FMOD


