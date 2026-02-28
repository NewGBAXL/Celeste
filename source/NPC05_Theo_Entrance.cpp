#include "NPC05_Theo_Entrance.h"

#include <system/scope_guard.h>

#include "VertexLight.h"
#include "Session.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "GFX.h"
#include "CS05_Entrance.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(535984789u, ::Celeste::NPC05_Theo_Entrance, ThisTypeBaseTypesInfo);

NPC05_Theo_Entrance::NPC05_Theo_Entrance(Microsoft::Xna::Framework::Vector2 position) : NPC(position)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"theo"));
    this->IdleAnim = u"idle";
    this->MoveAnim = u"walk";
    this->Maxspeed = 48.f;
    Monocle::Entity::Add(this->Light = System::MakeObject<VertexLight>(-Microsoft::Xna::Framework::Vector2::get_UnitY() * 12.f, Microsoft::Xna::Framework::Color::get_White(), 1.f, 32, 64));
    Celeste::NPC::SetupTheoSpriteSounds();
}

void NPC05_Theo_Entrance::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    if (Celeste::NPC::get_Session()->GetFlag(u"entrance"))
    {
        Monocle::Entity::RemoveSelf();
        return;
    }
    scene->Add(System::MakeObject<CS05_Entrance>(System::MakeSharedPtr(this)));
}

NPC05_Theo_Entrance::~NPC05_Theo_Entrance()
{
}

} // namespace Celeste
