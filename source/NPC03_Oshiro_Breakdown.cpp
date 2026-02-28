#include "NPC03_Oshiro_Breakdown.h"

#include <system/scope_guard.h>

#include "VertexLight.h"
#include "Session.h"
#include "Player.h"
#include "OshiroSprite.h"
#include "Monocle/Tracker.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Level.h"
#include "CS03_OshiroBreakdown.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2756002920u, ::Celeste::NPC03_Oshiro_Breakdown, ThisTypeBaseTypesInfo);

NPC03_Oshiro_Breakdown::NPC03_Oshiro_Breakdown(Microsoft::Xna::Framework::Vector2 position) : NPC(position)
    , talked(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = System::MakeObject<OshiroSprite>(1));
    Monocle::Entity::Add(this->Light = System::MakeObject<VertexLight>(-Microsoft::Xna::Framework::Vector2::get_UnitY() * 16.f, Microsoft::Xna::Framework::Color::get_White(), 1.f, 32, 64));
    this->MoveAnim = u"move";
    this->IdleAnim = u"idle";
}

void NPC03_Oshiro_Breakdown::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    if (Celeste::NPC::get_Session()->GetFlag(u"oshiro_breakdown"))
    {
        Monocle::Entity::RemoveSelf();
    }
}

void NPC03_Oshiro_Breakdown::Update()
{
    Celeste::NPC::Update();
    System::SharedPtr<Player> entity = Celeste::NPC::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (!this->talked && entity != nullptr && ((entity->get_X() <= (float)(this->Level->get_Bounds().get_Left() + 370) && entity->get_OnSafeGround() && entity->get_Y() < (float)this->Level->get_Bounds().get_Center().Y) || entity->get_X() <= (float)(this->Level->get_Bounds().get_Left() + 320)))
    {
        Celeste::NPC::get_Scene()->Add(System::MakeObject<CS03_OshiroBreakdown>(entity, System::MakeSharedPtr(this)));
        this->talked = true;
    }
}

NPC03_Oshiro_Breakdown::~NPC03_Oshiro_Breakdown()
{
}

} // namespace Celeste
