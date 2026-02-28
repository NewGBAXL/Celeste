#include "NPC03_Oshiro_Rooftop.h"

#include <system/scope_guard.h>

#include "VertexLight.h"
#include "Session.h"
#include "OshiroSprite.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "CS03_OshiroRooftop.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1570098056u, ::Celeste::NPC03_Oshiro_Rooftop, ThisTypeBaseTypesInfo);

NPC03_Oshiro_Rooftop::NPC03_Oshiro_Rooftop(Microsoft::Xna::Framework::Vector2 position) : NPC(position)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = System::MakeObject<OshiroSprite>(1));
    (System::AsCast<Celeste::OshiroSprite>(this->Sprite))->AllowTurnInvisible = false;
    this->MoveAnim = u"move";
    this->IdleAnim = u"idle";
    Monocle::Entity::Add(this->Light = System::MakeObject<VertexLight>(-Microsoft::Xna::Framework::Vector2::get_UnitY() * 16.f, Microsoft::Xna::Framework::Color::get_White(), 1.f, 32, 64));
}

void NPC03_Oshiro_Rooftop::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    if (Celeste::NPC::get_Session()->GetFlag(u"oshiro_resort_roof"))
    {
        Monocle::Entity::RemoveSelf();
        return;
    }
    this->Visible = false;
    Celeste::NPC::get_Scene()->Add(System::MakeObject<CS03_OshiroRooftop>(System::MakeSharedPtr(this)));
}

NPC03_Oshiro_Rooftop::~NPC03_Oshiro_Rooftop()
{
}

} // namespace Celeste
