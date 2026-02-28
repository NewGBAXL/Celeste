#include "NPC08_Granny.h"

#include <system/scope_guard.h>

#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Entity.h"
#include "GFX.h"
#include "EntityData.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(2250864994u, ::Celeste::NPC08_Granny, ThisTypeBaseTypesInfo);

NPC08_Granny::NPC08_Granny(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 position)
    : NPC(data->Position + position)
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
    Celeste::NPC::set_Depth(-10);
}

NPC08_Granny::~NPC08_Granny()
{
}

} // namespace Celeste
