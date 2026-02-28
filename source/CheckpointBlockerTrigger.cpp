#include "CheckpointBlockerTrigger.h"

#include "EntityData.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(4271664495u, ::Celeste::CheckpointBlockerTrigger, ThisTypeBaseTypesInfo);

CheckpointBlockerTrigger::CheckpointBlockerTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset)
{
}

CheckpointBlockerTrigger::~CheckpointBlockerTrigger()
{
}

} // namespace Celeste
