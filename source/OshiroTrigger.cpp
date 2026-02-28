#include "OshiroTrigger.h"

#include <system/string.h>
#include <system/scope_guard.h>

#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Level.h"
#include "EntityData.h"
#include "AngryOshiro.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(546707053u, ::Celeste::OshiroTrigger, ThisTypeBaseTypesInfo);

OshiroTrigger::OshiroTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset), State(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->State = data->Bool(u"state", true);
}

void OshiroTrigger::OnEnter(System::SharedPtr<Player> player)
{
    Celeste::Trigger::OnEnter(player);
    if (this->State)
    {
        System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
        Microsoft::Xna::Framework::Vector2 position((float)(level->get_Bounds().get_Left() - 32), (float)(level->get_Bounds().get_Top() + level->get_Bounds().Height / 2));
        Celeste::Trigger::get_Scene()->Add(System::MakeObject<AngryOshiro>(position, false));
        Monocle::Entity::RemoveSelf();
        return;
    }
    System::SharedPtr<AngryOshiro> entity = Celeste::Trigger::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<AngryOshiro> >();
    if (entity != nullptr)
    {
        entity->Leave();
    }
    Monocle::Entity::RemoveSelf();
}

OshiroTrigger::~OshiroTrigger()
{
}

} // namespace Celeste
