#include "FMOD/Studio/PLUGIN_INSTANCE_PROPERTIES.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(159726787u, ::FMOD::Studio::PLUGIN_INSTANCE_PROPERTIES, ThisTypeBaseTypesInfo);

PLUGIN_INSTANCE_PROPERTIES::PLUGIN_INSTANCE_PROPERTIES() : name(IntPtrZero), dsp(IntPtrZero)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PLUGIN_INSTANCE_PROPERTIES::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::Studio::PLUGIN_INSTANCE_PROPERTIES::name", this->name);
    result.Add("FMOD::Studio::PLUGIN_INSTANCE_PROPERTIES::dsp", this->dsp);
}
#endif

} // namespace Studio
} // namespace FMOD
