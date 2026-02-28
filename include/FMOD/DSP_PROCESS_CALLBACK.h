#pragma once

#include <system/multicast_delegate.h>
#include <cstdint>

#include "FMOD/DSP_STATE.h"
#include "FMOD/DSP_BUFFER_ARRAY.h"

namespace FMOD
{
enum class DSP_PROCESS_OPERATION;
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000056 RID: 86
// (Invoke) Token: 0x06000321 RID: 801
using DSP_PROCESS_CALLBACK = System::MulticastDelegate<RESULT(DSP_STATE&, uint32_t, DSP_BUFFER_ARRAY&, DSP_BUFFER_ARRAY&, bool, DSP_PROCESS_OPERATION)>;
} // namespace FMOD


