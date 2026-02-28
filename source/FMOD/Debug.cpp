#include "FMOD/Debug.h"

#include "FMOD/RESULT.h"
#include "FMOD/DEBUG_FLAGS.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(4244516087u, ::FMOD::Debug, ThisTypeBaseTypesInfo);

RESULT Debug::Initialize(DEBUG_FLAGS flags, DEBUG_MODE mode /* = FMOD::DEBUG_MODE::TTY*/, DEBUG_CALLBACK callback /* = nullptr*/, System::String filename /* = nullptr*/)
{
    return Debug::FMOD_Debug_Initialize(flags, mode, callback, filename);
}

RESULT Debug::FMOD_Debug_Initialize(DEBUG_FLAGS flags, DEBUG_MODE mode, DEBUG_CALLBACK callback, System::String filename)
{
}

} // namespace FMOD
