#include "DecalData.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(109514318u, ::Celeste::DecalData, ThisTypeBaseTypesInfo);

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DecalData::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::DecalData::Position", this->Position);
    result.Add("Celeste::DecalData::Scale", this->Scale);
}
#endif

} // namespace Celeste
