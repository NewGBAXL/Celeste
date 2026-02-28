#include "FMOD/Studio/USER_PROPERTY.h"

#include "FMOD/Studio/USER_PROPERTY_TYPE.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(4215451671u, ::FMOD::Studio::USER_PROPERTY, ThisTypeBaseTypesInfo);

USER_PROPERTY::USER_PROPERTY() : type(((FMOD::Studio::USER_PROPERTY_TYPE)0)), intvalue(0), boolvalue(false)
    , floatvalue(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void USER_PROPERTY::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::Studio::USER_PROPERTY::type", this->type);
}
#endif

} // namespace Studio
} // namespace FMOD
