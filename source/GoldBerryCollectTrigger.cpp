#include "GoldBerryCollectTrigger.h"

#include "EntityData.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(1238177467u, ::Celeste::GoldBerryCollectTrigger, ThisTypeBaseTypesInfo);

GoldBerryCollectTrigger::GoldBerryCollectTrigger(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(e, offset)
{
}

GoldBerryCollectTrigger::~GoldBerryCollectTrigger()
{
}

} // namespace Celeste
