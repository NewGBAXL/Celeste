#pragma once

#include <system/multicast_delegate.h>

namespace FMOD
{
enum class CHANNELCONTROL_CALLBACK_TYPE;
enum class CHANNELCONTROL_TYPE;
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000023 RID: 35
// (Invoke) Token: 0x0600001E RID: 30
using CHANNEL_CALLBACK = System::MulticastDelegate<RESULT(IntPtr, CHANNELCONTROL_TYPE, CHANNELCONTROL_CALLBACK_TYPE, IntPtr, IntPtr)>;
} // namespace FMOD


