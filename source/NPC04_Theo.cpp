#include "NPC04_Theo.h"

#include <system/scope_guard.h>

#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Gondola.h"
#include "GFX.h"
#include "CS04_Gondola.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(3537835009u, ::Celeste::NPC04_Theo, ThisTypeBaseTypesInfo);

NPC04_Theo::NPC04_Theo(Microsoft::Xna::Framework::Vector2 position) : NPC(position), started(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"theo"));
    this->IdleAnim = u"idle";
    this->MoveAnim = u"walk";
    this->Visible = false;
    this->Maxspeed = 48.f;
    Celeste::NPC::SetupTheoSpriteSounds();
}

void NPC04_Theo::Update()
{
    Celeste::NPC::Update();
    if (!this->started)
    {
        System::SharedPtr<Gondola> gondola = Celeste::NPC::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<Gondola> >();
        System::SharedPtr<Player> entity = Celeste::NPC::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (gondola != nullptr && entity != nullptr && entity->get_X() > gondola->get_Left() - 16.f)
        {
            this->started = true;
            Celeste::NPC::get_Scene()->Add(System::MakeObject<CS04_Gondola>(System::MakeSharedPtr(this), gondola, entity));
        }
    }
}

NPC04_Theo::~NPC04_Theo()
{
}

} // namespace Celeste
