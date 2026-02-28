#include "SpawnFacingTrigger.h"

#include <system/string.h>
#include <system/scope_guard.h>

#include "Monocle/Hitbox.h"
#include "Monocle/Collider.h"
#include "Facings.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(341872780u, ::Celeste::SpawnFacingTrigger, ThisTypeBaseTypesInfo);

SpawnFacingTrigger::SpawnFacingTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset), Facing(((Celeste::Facings)0))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>((float)data->Width, (float)data->Height, 0.f, 0.f));
    this->Facing = data->Enum<Facings>(u"facing", (Facings)0);
    this->Visible = (this->Active = false);
}

SpawnFacingTrigger::~SpawnFacingTrigger()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SpawnFacingTrigger::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SpawnFacingTrigger::Facing", this->Facing);
}
#endif

} // namespace Celeste
