#include "Killbox.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <system/action.h>

#include "SaveData.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Collider.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Assists.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1582734148u, ::Celeste::Killbox, ThisTypeBaseTypesInfo);

Killbox::Killbox(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>((float)data->Width, 32.f, 0.f, 0.f));
    this->Collidable = false;
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Killbox::OnPlayer, this)), nullptr, nullptr));
}

void Killbox::OnPlayer(System::SharedPtr<Player> player)
{
    if (SaveData::Instance->Assists.Invincible)
    {
        player->Play(u"event:/game/general/assist_screenbottom", nullptr, 0.f);
        player->Bounce(Monocle::Entity::get_Top());
        return;
    }
    player->Die(Microsoft::Xna::Framework::Vector2::get_Zero(), false, true);
}

void Killbox::Update()
{
    if (!this->Collidable)
    {
        System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr && entity->get_Bottom() < Monocle::Entity::get_Top() - 32.f)
        {
            this->Collidable = true;
        }
    }
    else
    {
        System::SharedPtr<Player> entity2 = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity2 != nullptr && entity2->get_Top() > Monocle::Entity::get_Bottom() + 32.f)
        {
            this->Collidable = false;
        }
    }
    Monocle::Entity::Update();
}

Killbox::~Killbox()
{
}

} // namespace Celeste
