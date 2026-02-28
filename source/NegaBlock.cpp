#include "NegaBlock.h"

#include "Monocle/Entity.h"
#include "Monocle/Draw.h"
#include "Monocle/Collider.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3310424307u, ::Celeste::NegaBlock, ThisTypeBaseTypesInfo);

NegaBlock::NegaBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height)
    : Solid(position, width, height, false)
{
}

NegaBlock::NegaBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : NegaBlock(data->Position + offset, (float)data->Width, (float)data->Height)
{
}

void NegaBlock::Render()
{
    Monocle::Entity::Render();
    Draw::Rect(Celeste::Solid::get_Collider(), Microsoft::Xna::Framework::Color::get_Red());
}

NegaBlock::~NegaBlock()
{
}

} // namespace Celeste
