#include "WindAttackTrigger.h"

#include "Snowball.h"
#include "Player.h"
#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "EntityData.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(612230367u, ::Celeste::WindAttackTrigger, ThisTypeBaseTypesInfo);

WindAttackTrigger::WindAttackTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset)
{
}

void WindAttackTrigger::OnEnter(System::SharedPtr<Player> player)
{
    Celeste::Trigger::OnEnter(player);
    if (Celeste::Trigger::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<Snowball> >() == nullptr)
    {
        Celeste::Trigger::get_Scene()->Add(System::MakeObject<Snowball>());
    }
    Monocle::Entity::RemoveSelf();
}

WindAttackTrigger::~WindAttackTrigger()
{
}

} // namespace Celeste
