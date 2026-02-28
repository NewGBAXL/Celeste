#include "CameraLocker.h"

#include <system/object.h>

#include "Monocle/Scene.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(799760774u, ::Celeste::CameraLocker, ThisTypeBaseTypesInfo);

const float CameraLocker::UpwardMaxYOffset = 180.f;

CameraLocker::CameraLocker(System::SharedPtr<Level::CameraLockModes> lockMode, float maxXOffset, float maxYOffset)
    : Component(lockMode == Level::CameraLockModes->BoostSequence, false), MaxXOffset(0), MaxYOffset(0)
{
    this->LockMode = lockMode;
    this->MaxXOffset = maxXOffset;
    this->MaxYOffset = maxYOffset;
}

void CameraLocker::EntityAdded(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Component::EntityAdded(scene);
    Monocle::Component::SceneAs<System::SharedPtr<Level> >()->CameraLockMode = this->LockMode;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CameraLocker::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::CameraLocker::LockMode", this->LockMode);
}
#endif

} // namespace Celeste
