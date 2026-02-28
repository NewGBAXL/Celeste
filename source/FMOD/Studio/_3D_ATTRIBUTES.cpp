#include "FMOD/Studio/_3D_ATTRIBUTES.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(126484056u, ::FMOD::Studio::_3D_ATTRIBUTES, ThisTypeBaseTypesInfo);

_3D_ATTRIBUTES::_3D_ATTRIBUTES()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void _3D_ATTRIBUTES::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::Studio::_3D_ATTRIBUTES::position", this->position);
    result.Add("FMOD::Studio::_3D_ATTRIBUTES::velocity", this->velocity);
    result.Add("FMOD::Studio::_3D_ATTRIBUTES::forward", this->forward);
    result.Add("FMOD::Studio::_3D_ATTRIBUTES::up", this->up);
}
#endif

} // namespace Studio
} // namespace FMOD
