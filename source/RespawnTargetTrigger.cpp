#include "RespawnTargetTrigger.h"

#include <system/scope_guard.h>

#include "Monocle/Hitbox.h"
#include "Monocle/Collider.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3772245960u, ::Celeste::RespawnTargetTrigger, ThisTypeBaseTypesInfo);

RespawnTargetTrigger::RespawnTargetTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>((float)data->Width, (float)data->Height, 0.f, 0.f));
    this->Target = data->Nodes[0] + offset;
    this->Visible = (this->Active = false);
}

RespawnTargetTrigger::~RespawnTargetTrigger()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void RespawnTargetTrigger::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::RespawnTargetTrigger::Target", this->Target);
}
#endif

} // namespace Celeste
