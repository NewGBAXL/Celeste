#include "FMOD/Studio/TIMELINE_MARKER_PROPERTIES.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(3291005004u, ::FMOD::Studio::TIMELINE_MARKER_PROPERTIES, ThisTypeBaseTypesInfo);

TIMELINE_MARKER_PROPERTIES::TIMELINE_MARKER_PROPERTIES() : name(IntPtrZero), position(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TIMELINE_MARKER_PROPERTIES::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::Studio::TIMELINE_MARKER_PROPERTIES::name", this->name);
}
#endif

} // namespace Studio
} // namespace FMOD
