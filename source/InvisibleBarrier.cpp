#include "InvisibleBarrier.h"

#include <system/scope_guard.h>
#include <system/object.h>
#include <cstdint>

#include "Tags.h"
#include "Player.h"
#include "Monocle/Entity.h"
#include "Monocle/BitTag.h"
#include "EntityData.h"
#include "ClimbBlocker.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4190229011u, ::Celeste::InvisibleBarrier, ThisTypeBaseTypesInfo);

InvisibleBarrier::InvisibleBarrier(Microsoft::Xna::Framework::Vector2 position, float width, float height)
    : Solid(position, width, height, true)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::Solid::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    this->Collidable = false;
    this->Visible = false;
    Monocle::Entity::Add(System::MakeObject<ClimbBlocker>(true));
    this->SurfaceSoundIndex = 33;
}

InvisibleBarrier::InvisibleBarrier(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : InvisibleBarrier(data->Position + offset, (float)data->Width, (float)data->Height)
{
}

void InvisibleBarrier::Update()
{
    this->Collidable = true;
    if (Monocle::Entity::CollideCheck<System::SharedPtr<Player> >())
    {
        this->Collidable = false;
    }
    if (!this->Collidable)
    {
        this->Active = false;
    }
}

InvisibleBarrier::~InvisibleBarrier()
{
}

} // namespace Celeste
