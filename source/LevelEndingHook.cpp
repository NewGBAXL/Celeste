#include "LevelEndingHook.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1627184293u, ::Celeste::LevelEndingHook, ThisTypeBaseTypesInfo);

LevelEndingHook::LevelEndingHook(System::Action<> onEnd) : Component(false, false)
{
    this->OnEnd = onEnd;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LevelEndingHook::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::LevelEndingHook::OnEnd", this->OnEnd);
}
#endif

} // namespace Celeste
