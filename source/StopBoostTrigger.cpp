#include "StopBoostTrigger.h"

#include "Player.h"
#include "Monocle/StateMachine.h"
#include "EntityData.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(996685504u, ::Celeste::StopBoostTrigger, ThisTypeBaseTypesInfo);

StopBoostTrigger::StopBoostTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset)
{
}

void StopBoostTrigger::OnEnter(System::SharedPtr<Player> player)
{
    Celeste::Trigger::OnEnter(player);
    if (player->StateMachine->get_State() == 10)
    {
        player->StopSummitLaunch();
    }
}

StopBoostTrigger::~StopBoostTrigger()
{
}

} // namespace Celeste
