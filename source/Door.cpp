#include "Door.h"

#include <system/scope_guard.h>
#include <system/math.h>
#include <system/action.h>

#include "Solid.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Entity.h"
#include "Monocle/Collider.h"
#include "LightOcclude.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "CollisionData.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(658089399u, ::Celeste::Door, ThisTypeBaseTypesInfo);

Door::Door(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Actor(data->Position + offset), disabled(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::Actor::set_Depth(8998);
    System::String text = data->Attr(u"type", u"wood");
    if (text == u"wood")
    {
        Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"door"));
        this->openSfx = u"event:/game/03_resort/door_wood_open";
        this->closeSfx = u"event:/game/03_resort/door_wood_close";
    }
    else
    {
        Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(text + u"door"));
        this->openSfx = u"event:/game/03_resort/door_metal_open";
        this->closeSfx = u"event:/game/03_resort/door_metal_close";
    }
    this->sprite->Play(u"idle", false, false);
    Celeste::Actor::set_Collider(System::MakeObject<Hitbox>(12.f, 22.f, -6.f, -23.f));
    Monocle::Entity::Add(this->occlude = System::MakeObject<LightOcclude>(Microsoft::Xna::Framework::Rectangle(-1, -24, 2, 24), 1.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Door::HitPlayer, this)), nullptr, nullptr));
}

bool Door::IsRiding(System::SharedPtr<Solid> solid)
{
    return Celeste::Actor::get_Scene()->CollideCheck(Microsoft::Xna::Framework::Rectangle((int32_t)Celeste::Actor::get_X() - 2, (int32_t)Celeste::Actor::get_Y() - 2, 4, 4), solid);
}

void Door::OnSquish(CollisionData data)
{
}

void Door::HitPlayer(System::SharedPtr<Player> player)
{
    if (!this->disabled)
    {
        this->Open(player->get_X());
    }
}

void Door::Open(float x)
{
    if (this->sprite->get_CurrentAnimationID() == u"idle")
    {
        Audio::Play(this->openSfx, this->Position);
        this->sprite->Play(u"open", false, false);
        if (Celeste::Actor::get_X() != x)
        {
            this->sprite->Scale.X = (float)System::Math::Sign(x - Celeste::Actor::get_X());
            return;
        }
    }
    else if (this->sprite->get_CurrentAnimationID() == u"close")
    {
        this->sprite->Play(u"close", true, false);
    }
}

void Door::Update()
{
    System::String currentAnimationID = this->sprite->get_CurrentAnimationID();
    Celeste::Actor::Update();
    this->occlude->Visible = (this->sprite->get_CurrentAnimationID() == u"idle");
    if (!this->disabled && Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >())
    {
        this->disabled = true;
    }
    if (currentAnimationID == u"close" && this->sprite->get_CurrentAnimationID() == u"idle")
    {
        Audio::Play(this->closeSfx, this->Position);
    }
}

Door::~Door()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Door::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Actor::GetSharedMembers(result);
    
    result.Add("Celeste::Door::sprite", this->sprite);
    result.Add("Celeste::Door::occlude", this->occlude);
}
#endif

} // namespace Celeste
