#include "NoRefillTrigger.h"

#include <system/string.h>
#include <system/scope_guard.h>

#include "Player.h"
#include "Monocle/Entity.h"
#include "Level.h"
#include "EntityData.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(2696908504u, ::Celeste::NoRefillTrigger, ThisTypeBaseTypesInfo);

NoRefillTrigger::NoRefillTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset), State(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->State = data->Bool(u"state", false);
}

void NoRefillTrigger::OnEnter(System::SharedPtr<Player> player)
{
    Celeste::Trigger::OnEnter(player);
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->Inventory->NoRefills = this->State;
}

NoRefillTrigger::~NoRefillTrigger()
{
}

} // namespace Celeste
