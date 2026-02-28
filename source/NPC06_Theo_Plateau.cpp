#include "NPC06_Theo_Plateau.h"

#include <system/scope_guard.h>

#include "VertexLight.h"
#include "Solid.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "GFX.h"
#include "EntityData.h"
#include "CS06_Campfire.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3746130282u, ::Celeste::NPC06_Theo_Plateau, ThisTypeBaseTypesInfo);

NPC06_Theo_Plateau::NPC06_Theo_Plateau(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : NPC(data->Position + offset), speedY(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"theo"));
    this->IdleAnim = u"idle";
    this->MoveAnim = u"walk";
    this->Maxspeed = 48.f;
    this->MoveY = false;
}

void NPC06_Theo_Plateau::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    System::SharedPtr<Player> entity = Celeste::NPC::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    Celeste::NPC::get_Scene()->Add(System::MakeObject<CS06_Campfire>(System::MakeSharedPtr(this), entity));
    Monocle::Entity::Add(this->Light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Vector2(0.f, -6.f), Microsoft::Xna::Framework::Color::get_White(), 1.f, 16, 48));
}

void NPC06_Theo_Plateau::Update()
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

NPC06_Theo_Plateau::~NPC06_Theo_Plateau()
{
}

} // namespace Celeste
