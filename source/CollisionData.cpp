#include "CollisionData.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(1742170483u, ::Celeste::CollisionData, ThisTypeBaseTypesInfo);

CollisionData CollisionData::Empty;

CollisionData::CollisionData()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CollisionData::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::CollisionData::Direction", this->Direction);
    result.Add("Celeste::CollisionData::Moved", this->Moved);
    result.Add("Celeste::CollisionData::TargetPosition", this->TargetPosition);
    result.Add("Celeste::CollisionData::Hit", this->Hit);
    result.Add("Celeste::CollisionData::Pusher", this->Pusher);
}
#endif

} // namespace Celeste
