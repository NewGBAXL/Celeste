#include "CoreModeToggle.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <cstdint>

#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "CoreModeListener.h"
#include "Celeste.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1912797023u, ::Celeste::CoreModeToggle, ThisTypeBaseTypesInfo);

const float CoreModeToggle::Cooldown = 1.f;

bool CoreModeToggle::get_Usable()
{
    return (!this->onlyFire || this->iceMode) && (!this->onlyIce || !this->iceMode);
}

CoreModeToggle::CoreModeToggle(Microsoft::Xna::Framework::Vector2 position, bool onlyFire, bool onlyIce, bool persistent)
    : Entity(position), iceMode(false), cooldownTimer(0), onlyFire(false), onlyIce(false), persistent(false)
    , playSounds(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->onlyFire = onlyFire;
    this->onlyIce = onlyIce;
    this->persistent = persistent;
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(16.f, 24.f, -8.f, -12.f));
    Monocle::Entity::Add(System::MakeObject<CoreModeListener>(static_cast<System::Action<Session::CoreModes>>(System::Delegate<void(Session::CoreModes)>(&CoreModeToggle::OnChangeMode, this))));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&CoreModeToggle::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"coreFlipSwitch"));
    Monocle::Entity::set_Depth(2000);
}

CoreModeToggle::CoreModeToggle(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : CoreModeToggle(data->Position + offset, data->Bool(u"onlyFire", false), data->Bool(u"onlyIce", false), data->Bool(u"persistent", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void CoreModeToggle::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->iceMode = (static_cast<Session::CoreModes>(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->CoreMode) == Celeste::Session::CoreModes::Cold);
    this->SetSprite(false);
}

void CoreModeToggle::OnChangeMode(Session::CoreModes mode)
{
    this->iceMode = (mode == Celeste::Session::CoreModes::Cold);
    this->SetSprite(true);
}

void CoreModeToggle::SetSprite(bool animate)
{
    if (animate)
    {
        if (this->playSounds)
        {
            Audio::Play(this->iceMode ? System::String(u"event:/game/09_core/switch_to_cold") : System::String(u"event:/game/09_core/switch_to_hot"), this->Position);
        }
        if (this->get_Usable())
        {
            this->sprite->Play(this->iceMode ? System::String(u"ice") : System::String(u"hot"), false, false);
        }
        else
        {
            if (this->playSounds)
            {
                Audio::Play(u"event:/game/09_core/switch_dies", this->Position);
            }
            this->sprite->Play(this->iceMode ? System::String(u"iceOff") : System::String(u"hotOff"), false, false);
        }
    }
    else if (this->get_Usable())
    {
        this->sprite->Play(this->iceMode ? System::String(u"iceLoop") : System::String(u"hotLoop"), false, false);
    }
    else
    {
        this->sprite->Play(this->iceMode ? System::String(u"iceOffLoop") : System::String(u"hotOffLoop"), false, false);
    }
    this->playSounds = false;
}

void CoreModeToggle::OnPlayer(System::SharedPtr<Player> player)
{
    if (this->get_Usable() && this->cooldownTimer <= 0.f)
    {
        this->playSounds = true;
        System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
        if (static_cast<Session::CoreModes>(level->CoreMode) == Celeste::Session::CoreModes::Cold)
        {
            level->CoreMode = Celeste::Session::CoreModes::Hot;
        }
        else
        {
            level->CoreMode = Celeste::Session::CoreModes::Cold;
        }
        if (this->persistent)
        {
            level->Session->CoreMode = level->CoreMode;
        }
        Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
        level->Flash(Microsoft::Xna::Framework::Color::get_White() * 0.15f, true);
        Celeste::Celeste::Freeze(0.05f);
        this->cooldownTimer = 1.f;
    }
}

void CoreModeToggle::Update()
{
    Monocle::Entity::Update();
    if (this->cooldownTimer > 0.f)
    {
        this->cooldownTimer -= Engine::get_DeltaTime();
    }
}

CoreModeToggle::~CoreModeToggle()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CoreModeToggle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::CoreModeToggle::sprite", this->sprite);
}
#endif

} // namespace Celeste
