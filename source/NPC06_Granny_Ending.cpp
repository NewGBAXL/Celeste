#include "NPC06_Granny_Ending.h"

#include <system/scope_guard.h>

#include "VertexLight.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "GFX.h"
#include "EntityData.h"
#include "CS06_Ending.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(2652013922u, ::Celeste::NPC06_Granny_Ending, ThisTypeBaseTypesInfo);

NPC06_Granny_Ending::NPC06_Granny_Ending(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 position)
    : NPC(data->Position + position), talked(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"granny"));
    this->Sprite->Scale.X = -1.f;
    this->Sprite->Play(u"idle", false, false);
    this->IdleAnim = u"idle";
    this->MoveAnim = u"walk";
    this->Maxspeed = 30.f;
    this->Visible = false;
    Monocle::Entity::Add(this->Light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Vector2(0.f, -8.f), Microsoft::Xna::Framework::Color::get_White(), 1.f, 16, 32));
    Celeste::NPC::SetupGrannySpriteSounds();
}

void NPC06_Granny_Ending::Update()
{
    Celeste::NPC::Update();
    if (!this->talked)
    {
        System::SharedPtr<Player> entity = Celeste::NPC::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr && entity->OnGround(1))
        {
            this->talked = true;
            Celeste::NPC::get_Scene()->Add(System::MakeObject<CS06_Ending>(entity, System::MakeSharedPtr(this)));
        }
    }
}

NPC06_Granny_Ending::~NPC06_Granny_Ending()
{
}

} // namespace Celeste
