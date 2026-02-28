#include "FMOD/PLUGINLIST.h"

#include "FMOD/PLUGINTYPE.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(2182633709u, ::FMOD::PLUGINLIST, ThisTypeBaseTypesInfo);

PLUGINLIST::PLUGINLIST() : type(((FMOD::PLUGINTYPE)0)), description(IntPtrZero)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PLUGINLIST::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::PLUGINLIST::type", this->type);
    result.Add("FMOD::PLUGINLIST::description", this->description);
}
#endif

} // namespace FMOD
