#include "Snowball.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>

#include "SoundSource.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SineWave.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Celeste.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1085589867u, ::Celeste::Snowball, ThisTypeBaseTypesInfo);

const float Snowball::ResetTime = 0.8f;

Snowball::Snowball() : resetTimer(0), atY(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-12500);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(12.f, 9.f, -5.f, -2.f));
    this->bounceCollider = System::MakeObject<Hitbox>(16.f, 6.f, -6.f, -8.f);
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Snowball::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Snowball::OnPlayerBounce, this)), this->bounceCollider, nullptr));
    Monocle::Entity::Add(this->sine = System::MakeObject<SineWave>(0.5f, 0.f));
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"snowball"));
    this->sprite->Play(u"spin", false, false);
    Monocle::Entity::Add(this->spawnSfx = System::MakeObject<SoundSource>());
}

void Snowball::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    this->ResetPosition();
}

void Snowball::ResetPosition()
{
    System::SharedPtr<Player> entity = this->level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr && entity->get_Right() < (float)(this->level->get_Bounds().get_Right() - 64))
    {
        this->spawnSfx->Play(u"event:/game/04_cliffside/snowball_spawn", nullptr, 0.f);
        this->Collidable = (this->Visible = true);
        this->resetTimer = 0.f;
        Monocle::Entity::set_X(this->level->Camera->Right + 10.f);
        this->atY = (System::setter_wrap(static_cast<Entity*>(this), &Entity::set_Y, entity->get_CenterY()));
        this->sine->Reset();
        this->sprite->Play(u"spin", false, false);
        return;
    }
    this->resetTimer = 0.05f;
}

void Snowball::Destroy()
{
    this->Collidable = false;
    this->sprite->Play(u"break", false, false);
}

void Snowball::OnPlayer(System::SharedPtr<Player> player)
{
    player->Die(Microsoft::Xna::Framework::Vector2(-1.f, 0.f), false, true);
    this->Destroy();
    Audio::Play(u"event:/game/04_cliffside/snowball_impact", this->Position);
}

void Snowball::OnPlayerBounce(System::SharedPtr<Player> player)
{
    if (!Monocle::Entity::CollideCheck(player))
    {
        Celeste::Celeste::Freeze(0.1f);
        player->Bounce(Monocle::Entity::get_Top() - 2.f);
        this->Destroy();
        Audio::Play(u"event:/game/general/thing_booped", this->Position);
    }
}

void Snowball::Update()
{
    Monocle::Entity::Update();
    System::setter_sub_wrap(static_cast<Entity*>(this), &Entity::get_X, &Entity::set_X, 200.f * Engine::get_DeltaTime());
    Monocle::Entity::set_Y(this->atY + 4.f * this->sine->get_Value());
    if (Monocle::Entity::get_X() < this->level->Camera->Left - 60.f)
    {
        this->resetTimer += Engine::get_DeltaTime();
        if (this->resetTimer >= 0.8f)
        {
            this->ResetPosition();
        }
    }
}

void Snowball::Render()
{
    this->sprite->DrawOutline(1);
    Monocle::Entity::Render();
}

Snowball::~Snowball()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Snowball::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Snowball::sprite", this->sprite);
    result.Add("Celeste::Snowball::level", this->level);
    result.Add("Celeste::Snowball::sine", this->sine);
    result.Add("Celeste::Snowball::spawnSfx", this->spawnSfx);
    result.Add("Celeste::Snowball::bounceCollider", this->bounceCollider);
}
#endif

} // namespace Celeste
