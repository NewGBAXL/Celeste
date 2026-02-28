#pragma once

#include <system/string.h>
#include <system/multicast_delegate.h>
#include <system/enum_helpers.h>
#include <cstdint>

#include "FMOD/DEBUG_MODE.h"

namespace FMOD
{
enum class DEBUG_FLAGS : uint32_t;
enum class RESULT;
using DEBUG_CALLBACK = System::MulticastDelegate<FMOD::RESULT(FMOD::DEBUG_FLAGS, System::String, int32_t, System::String, System::String)>;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200003F RID: 63
class Debug : public System::Object
{
    typedef Debug ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static RESULT Initialize(DEBUG_FLAGS flags, DEBUG_MODE mode = FMOD::DEBUG_MODE::TTY, DEBUG_CALLBACK callback = nullptr, System::String filename = nullptr);
    
private:

    static RESULT FMOD_Debug_Initialize(DEBUG_FLAGS flags, DEBUG_MODE mode, DEBUG_CALLBACK callback, System::String filename);
    
};

} // namespace FMOD


