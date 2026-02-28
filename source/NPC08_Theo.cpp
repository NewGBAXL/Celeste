#include "NPC08_Theo.h"

#include <system/scope_guard.h>

#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Entity.h"
#include "GFX.h"
#include "EntityData.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(730896637u, ::Celeste::NPC08_Theo, ThisTypeBaseTypesInfo);

NPC08_Theo::NPC08_Theo(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 position)
    : NPC(data->Position + position)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"theo"));
    this->Sprite->Scale.X = -1.f;
    this->Sprite->Play(u"idle", false, false);
    this->IdleAnim = u"idle";
    this->MoveAnim = u"walk";
    this->Maxspeed = 30.f;
}

NPC08_Theo::~NPC08_Theo()
{
}

} // namespace Celeste
