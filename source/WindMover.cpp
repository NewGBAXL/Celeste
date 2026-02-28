#include "WindMover.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1432494992u, ::Celeste::WindMover, ThisTypeBaseTypesInfo);

WindMover::WindMover(System::Action<Microsoft::Xna::Framework::Vector2> move) : Component(false, false)
{
    this->Move = move;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WindMover::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::WindMover::Move", this->Move);
}
#endif

} // namespace Celeste
