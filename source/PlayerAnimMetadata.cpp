#include "PlayerAnimMetadata.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(3280646762u, ::Celeste::PlayerAnimMetadata, ThisTypeBaseTypesInfo);

PlayerAnimMetadata::PlayerAnimMetadata() : Frame(0), CarryYOffset(0), HasHair(false)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PlayerAnimMetadata::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::PlayerAnimMetadata::HairOffset", this->HairOffset);
}
#endif

} // namespace Celeste
