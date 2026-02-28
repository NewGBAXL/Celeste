#include "NPC03_Oshiro_Hallway2.h"

#include <system/scope_guard.h>

#include "VertexLight.h"
#include "Session.h"
#include "Player.h"
#include "OshiroSprite.h"
#include "Monocle/Tracker.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "CS03_OshiroHallway2.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2551761877u, ::Celeste::NPC03_Oshiro_Hallway2, ThisTypeBaseTypesInfo);

NPC03_Oshiro_Hallway2::NPC03_Oshiro_Hallway2(Microsoft::Xna::Framework::Vector2 position) : NPC(position)
    , talked(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = System::MakeObject<OshiroSprite>(-1));
    Monocle::Entity::Add(this->Light = System::MakeObject<VertexLight>(-Microsoft::Xna::Framework::Vector2::get_UnitY() * 16.f, Microsoft::Xna::Framework::Color::get_White(), 1.f, 32, 64));
    this->MoveAnim = u"move";
    this->IdleAnim = u"idle";
}

void NPC03_Oshiro_Hallway2::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    if (Celeste::NPC::get_Session()->GetFlag(u"oshiro_resort_talked_3"))
    {
        Monocle::Entity::RemoveSelf();
        return;
    }
    Celeste::NPC::get_Session()->LightingAlphaAdd = 0.15f;
}

void NPC03_Oshiro_Hallway2::Update()
{
    Celeste::NPC::Update();
    System::SharedPtr<Player> entity = Celeste::NPC::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (!this->talked && entity != nullptr && entity->get_X() > Celeste::NPC::get_X() - 60.f)
    {
        Celeste::NPC::get_Scene()->Add(System::MakeObject<CS03_OshiroHallway2>(entity, System::MakeSharedPtr(this)));
        this->talked = true;
    }
}

NPC03_Oshiro_Hallway2::~NPC03_Oshiro_Hallway2()
{
}

} // namespace Celeste
