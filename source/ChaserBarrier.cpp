#include "ChaserBarrier.h"

#include <system/scope_guard.h>
#include <system/object.h>

#include "Monocle/Hitbox.h"
#include "Monocle/Draw.h"
#include "Monocle/Collider.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(641795914u, ::Celeste::ChaserBarrier, ThisTypeBaseTypesInfo);

ChaserBarrier::ChaserBarrier(Microsoft::Xna::Framework::Vector2 position, int32_t width, int32_t height)
    : Entity(position)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>((float)width, (float)height, 0.f, 0.f));
}

ChaserBarrier::ChaserBarrier(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : ChaserBarrier(data->Position + offset, data->Width, data->Height)
{
}

void ChaserBarrier::Render()
{
    Monocle::Entity::Render();
    Draw::Rect(Monocle::Entity::get_Collider(), Microsoft::Xna::Framework::Color::get_Red() * 0.3f);
}

ChaserBarrier::~ChaserBarrier()
{
}

} // namespace Celeste
