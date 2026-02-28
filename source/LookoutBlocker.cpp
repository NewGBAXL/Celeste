#include "LookoutBlocker.h"

#include <system/scope_guard.h>
#include <system/object.h>

#include "Monocle/Hitbox.h"
#include "Monocle/Collider.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2116166996u, ::Celeste::LookoutBlocker, ThisTypeBaseTypesInfo);

LookoutBlocker::LookoutBlocker(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>((float)data->Width, (float)data->Height, 0.f, 0.f));
}

LookoutBlocker::~LookoutBlocker()
{
}

} // namespace Celeste
