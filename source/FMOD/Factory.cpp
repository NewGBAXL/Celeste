#include "FMOD/Factory.h"

#include "FMOD/System_.h"
#include "FMOD/RESULT.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(4021657678u, ::FMOD::Factory, ThisTypeBaseTypesInfo);

RESULT Factory::System_Create(System::SharedPtr<System>& system)
{
    system.reset();
    IntPtr raw = 0;
    RESULT result = Factory::FMOD_System_Create(raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    system = System::MakeObject<System>(raw);
    return result;
}

RESULT Factory::FMOD_System_Create(IntPtr& system)
{
}

} // namespace FMOD
