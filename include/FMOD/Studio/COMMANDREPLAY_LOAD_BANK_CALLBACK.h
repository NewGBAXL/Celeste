#pragma once

#include <system/multicast_delegate.h>
#include <system/guid.h>
#include <system/enum_helpers.h>
#include <cstdint>

#include "FMOD/StringWrapper.h"

namespace FMOD
{
enum class RESULT;
namespace Studio
{
enum class LOAD_BANK_FLAGS : uint32_t;
} // namespace Studio
} // namespace FMOD

namespace FMOD {

namespace Studio {

// Token: 0x020000D8 RID: 216
// (Invoke) Token: 0x060003B1 RID: 945
using COMMANDREPLAY_LOAD_BANK_CALLBACK = System::MulticastDelegate<RESULT(IntPtr, System::Guid&, StringWrapper, LOAD_BANK_FLAGS, IntPtr&, IntPtr)>;
} // namespace Studio
} // namespace FMOD


