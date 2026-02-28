#include "Union_IntBoolFloatString.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(4262882710u, ::FMOD::Studio::Union_IntBoolFloatString, ThisTypeBaseTypesInfo);

Union_IntBoolFloatString::Union_IntBoolFloatString() : intvalue(0), boolvalue(false), floatvalue(0)
    , stringvalue(IntPtrZero)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Union_IntBoolFloatString::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::Studio::Union_IntBoolFloatString::stringvalue", this->stringvalue);
}
#endif

} // namespace Studio
} // namespace FMOD
