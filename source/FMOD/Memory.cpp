#include "FMOD/Memory.h"

#include "FMOD/StringWrapper.h"
#include "FMOD/RESULT.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(871701085u, ::FMOD::Memory, ThisTypeBaseTypesInfo);

RESULT Memory::Initialize(IntPtr poolmem, int32_t poollen, MEMORY_ALLOC_CALLBACK useralloc, MEMORY_REALLOC_CALLBACK userrealloc, MEMORY_FREE_CALLBACK userfree, MEMORY_TYPE memtypeflags /* = FMOD::MEMORY_TYPE::ALL*/)
{
    return Memory::FMOD_Memory_Initialize(poolmem, poollen, useralloc, userrealloc, userfree, memtypeflags);
}

RESULT Memory::GetStats(int32_t& currentalloced, int32_t& maxalloced)
{
    return Memory::GetStats(currentalloced, maxalloced, false);
}

RESULT Memory::GetStats(int32_t& currentalloced, int32_t& maxalloced, bool blocking)
{
    return Memory::FMOD_Memory_GetStats(currentalloced, maxalloced, blocking);
}

RESULT Memory::FMOD_Memory_Initialize(IntPtr poolmem, int32_t poollen, MEMORY_ALLOC_CALLBACK useralloc, MEMORY_REALLOC_CALLBACK userrealloc, MEMORY_FREE_CALLBACK userfree, MEMORY_TYPE memtypeflags)
{
}

RESULT Memory::FMOD_Memory_GetStats(int32_t& currentalloced, int32_t& maxalloced, bool blocking)
{
}

} // namespace FMOD
