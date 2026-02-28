#pragma once

#include <system/object.h>
#include <system/multicast_delegate.h>
#include <system/enum_helpers.h>
#include <cstdint>

#include "FMOD/MEMORY_TYPE.h"

namespace FMOD
{
enum class RESULT;
class StringWrapper;
using MEMORY_ALLOC_CALLBACK = System::MulticastDelegate<IntPtr(uint32_t, FMOD::MEMORY_TYPE, FMOD::StringWrapper)>;
using MEMORY_FREE_CALLBACK = System::MulticastDelegate<void(IntPtr, FMOD::MEMORY_TYPE, FMOD::StringWrapper)>;
using MEMORY_REALLOC_CALLBACK = System::MulticastDelegate<IntPtr(IntPtr, uint32_t, FMOD::MEMORY_TYPE, FMOD::StringWrapper)>;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200003E RID: 62
class Memory : public System::Object
{
    typedef Memory ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static RESULT Initialize(IntPtr poolmem, int32_t poollen, MEMORY_ALLOC_CALLBACK useralloc, MEMORY_REALLOC_CALLBACK userrealloc, MEMORY_FREE_CALLBACK userfree, MEMORY_TYPE memtypeflags = FMOD::MEMORY_TYPE::ALL);
    static RESULT GetStats(int32_t& currentalloced, int32_t& maxalloced);
    static RESULT GetStats(int32_t& currentalloced, int32_t& maxalloced, bool blocking);
    
private:

    static RESULT FMOD_Memory_Initialize(IntPtr poolmem, int32_t poollen, MEMORY_ALLOC_CALLBACK useralloc, MEMORY_REALLOC_CALLBACK userrealloc, MEMORY_FREE_CALLBACK userfree, MEMORY_TYPE memtypeflags);
    static RESULT FMOD_Memory_GetStats(int32_t& currentalloced, int32_t& maxalloced, bool blocking);
    
};

} // namespace FMOD


