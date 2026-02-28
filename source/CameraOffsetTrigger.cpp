#include "CameraOffsetTrigger.h"

#include <system/string.h>
#include <system/scope_guard.h>

#include "Monocle/Entity.h"
#include "Level.h"
#include "EntityData.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(3164426263u, ::Celeste::CameraOffsetTrigger, ThisTypeBaseTypesInfo);

CameraOffsetTrigger::CameraOffsetTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->CameraOffset = Microsoft::Xna::Framework::Vector2(data->Float(u"cameraX", 0.f), data->Float(u"cameraY", 0.f));
    this->CameraOffset.X = this->CameraOffset.X * 48.f;
    this->CameraOffset.Y = this->CameraOffset.Y * 32.f;
}

void CameraOffsetTrigger::OnEnter(System::SharedPtr<Player> player)
{
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->CameraOffset = this->CameraOffset;
}

CameraOffsetTrigger::~CameraOffsetTrigger()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CameraOffsetTrigger::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Trigger::GetSharedMembers(result);
    
    result.Add("Celeste::CameraOffsetTrigger::CameraOffset", this->CameraOffset);
}
#endif

} // namespace Celeste
