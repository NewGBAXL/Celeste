#include "NPC06_Theo_Ending.h"

#include <system/scope_guard.h>

#include "VertexLight.h"
#include "Solid.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "GFX.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(631727111u, ::Celeste::NPC06_Theo_Ending, ThisTypeBaseTypesInfo);

NPC06_Theo_Ending::NPC06_Theo_Ending(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : NPC(data->Position + offset), speedY(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"theo"));
    this->IdleAnim = u"idle";
    this->MoveAnim = u"run";
    this->Maxspeed = 72.f;
    this->MoveY = false;
    this->Visible = false;
    Monocle::Entity::Add(this->Light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Vector2(0.f, -8.f), Microsoft::Xna::Framework::Color::get_White(), 1.f, 16, 32));
    Celeste::NPC::SetupTheoSpriteSounds();
}

void NPC06_Theo_Ending::Update()
{
    Celeste::NPC::Update();
    if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2(0.f, 1.f)))
    {
        this->speedY += 400.f * Engine::get_DeltaTime();
        this->Position.Y = this->Position.Y + this->speedY * Engine::get_DeltaTime();
        return;
    }
    this->speedY = 0.f;
}

NPC06_Theo_Ending::~NPC06_Theo_Ending()
{
}

} // namespace Celeste
