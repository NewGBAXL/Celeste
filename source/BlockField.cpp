#include "BlockField.h"

#include <system/scope_guard.h>
#include <system/object.h>

#include "Monocle/Hitbox.h"
#include "Monocle/Collider.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1011245558u, ::Celeste::BlockField, ThisTypeBaseTypesInfo);

BlockField::BlockField(Microsoft::Xna::Framework::Vector2 position, int32_t width, int32_t height) : Entity(position)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>((float)width, (float)height, 0.f, 0.f));
}

BlockField::BlockField(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : BlockField(data->Position + offset, data->Width, data->Height)
{
}

BlockField::~BlockField()
{
}

} // namespace Celeste
