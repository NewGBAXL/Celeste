#include "Cloud.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "SoundSource.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/Wiggler.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "LightOcclude.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Audio.h"
#include "AreaMode.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2104031212u, ::Celeste::Cloud, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> Cloud::P_Cloud;
System::SharedPtr<Monocle::ParticleType> Cloud::P_FragileCloud;

Cloud::Cloud(Microsoft::Xna::Framework::Vector2 position, bool fragile) : JumpThru(position, 32, false), waiting(true)
    , speed(0), startY(0), respawnTimer(0), returning(false), fragile(false), timer(0), canRumble(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->fragile = fragile;
    this->startY = Celeste::JumpThru::get_Y();
    Celeste::JumpThru::get_Collider()->Position.X = -16.f;
    this->timer = Calc::NextFloat(Calc::Random) * 4.f;
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.3f, 4.f, static_cast<System::Action<float>>(nullptr), false, false));
    this->particleType = (fragile ? Cloud::P_FragileCloud : Cloud::P_Cloud);
    this->SurfaceSoundIndex = 4;
    Monocle::Entity::Add(System::MakeObject<LightOcclude>(0.2f));
    this->scale = Microsoft::Xna::Framework::Vector2::get_One();
    Monocle::Entity::Add(this->sfx = System::MakeObject<SoundSource>());
}

Cloud::Cloud(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Cloud(data->Position + offset, data->Bool(u"fragile", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void Cloud::_anonymous_method_0(System::SharedPtr<Cloud> self, System::String s)
{
    if (s == u"spawn" && this->sprite->get_CurrentAnimationFrame() == 6)
    {
        this->wiggler->Start();
    }
}

void Cloud::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    System::String text = this->fragile ? System::String(u"cloudFragile") : System::String(u"cloud");
    if (static_cast<AreaMode>(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->Area->Mode) != Celeste::AreaMode::Normal)
    {
        System::SharedPtr<Monocle::Collider> collider = Celeste::JumpThru::get_Collider();
        collider->Position.X = collider->Position.X + 2.f;
        System::setter_sub_wrap(static_cast<Monocle::Collider*>(Celeste::JumpThru::get_Collider().GetPointer()), &Monocle::Collider::get_Width, &Monocle::Collider::set_Width, 6.f);
        text += u"Remix";
    }
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(text));
    this->sprite->Origin = Microsoft::Xna::Framework::Vector2(this->sprite->get_Width() / 2.f, 8.f);
    this->sprite->OnFrameChange = std::bind(&Cloud::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
}

void Cloud::Update()
{
    Celeste::Platform::Update();
    this->scale.X = Calc::Approach(this->scale.X, 1.f, 1.f * Engine::get_DeltaTime());
    this->scale.Y = Calc::Approach(this->scale.Y, 1.f, 1.f * Engine::get_DeltaTime());
    this->timer += Engine::get_DeltaTime();
    if (Celeste::JumpThru::GetPlayerRider() != nullptr)
    {
        this->sprite->Position = Microsoft::Xna::Framework::Vector2::get_Zero();
    }
    else
    {
        this->sprite->Position = Calc::Approach(this->sprite->Position, Microsoft::Xna::Framework::Vector2(0.f, (float)System::Math::Sin((double)(this->timer * 2.f))), Engine::get_DeltaTime() * 4.f);
    }
    if (this->respawnTimer > 0.f)
    {
        this->respawnTimer -= Engine::get_DeltaTime();
        if (this->respawnTimer <= 0.f)
        {
            this->waiting = true;
            Celeste::JumpThru::set_Y(this->startY);
            this->speed = 0.f;
            this->scale = Microsoft::Xna::Framework::Vector2::get_One();
            this->Collidable = true;
            this->sprite->Play(u"spawn", false, false);
            this->sfx->Play(u"event:/game/04_cliffside/cloud_pink_reappear", nullptr, 0.f);
            return;
        }
    }
    else if (this->waiting)
    {
        System::SharedPtr<Player> playerRider = Celeste::JumpThru::GetPlayerRider();
        if (playerRider != nullptr && playerRider->Speed.Y >= 0.f)
        {
            this->canRumble = true;
            this->speed = 180.f;
            this->scale = Microsoft::Xna::Framework::Vector2(1.3f, 0.7f);
            this->waiting = false;
            if (this->fragile)
            {
                Audio::Play(u"event:/game/04_cliffside/cloud_pink_boost", this->Position);
                return;
            }
            Audio::Play(u"event:/game/04_cliffside/cloud_blue_boost", this->Position);
            return;
        }
    }
    else if (this->returning)
    {
        this->speed = Calc::Approach(this->speed, 180.f, 600.f * Engine::get_DeltaTime());
        Celeste::Platform::MoveTowardsY(this->startY, this->speed * Engine::get_DeltaTime());
        if (Celeste::JumpThru::get_ExactPosition().Y == this->startY)
        {
            this->returning = false;
            this->waiting = true;
            this->speed = 0.f;
            return;
        }
    }
    else
    {
        if (this->fragile && this->Collidable && !Celeste::JumpThru::HasPlayerRider())
        {
            this->Collidable = false;
            this->sprite->Play(u"fade", false, false);
        }
        if (this->speed < 0.f && this->canRumble)
        {
            this->canRumble = false;
            if (Celeste::JumpThru::HasPlayerRider())
            {
                Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
            }
        }
        if (this->speed < 0.f && Celeste::JumpThru::get_Scene()->OnInterval(0.02f))
        {
            (System::AsCast<Celeste::Level>(Celeste::JumpThru::get_Scene()))->ParticlesBG->Emit(this->particleType, 1, this->Position + Microsoft::Xna::Framework::Vector2(0.f, 2.f), Microsoft::Xna::Framework::Vector2(Celeste::JumpThru::get_Collider()->get_Width() / 2.f, 1.f), 1.5707964f);
        }
        if (this->fragile && this->speed < 0.f)
        {
            this->sprite->Scale.Y = Calc::Approach(this->sprite->Scale.Y, 0.f, Engine::get_DeltaTime() * 4.f);
        }
        if (Celeste::JumpThru::get_Y() >= this->startY)
        {
            this->speed -= 1200.f * Engine::get_DeltaTime();
        }
        else
        {
            this->speed += 1200.f * Engine::get_DeltaTime();
            if (this->speed >= -100.f)
            {
                System::SharedPtr<Player> playerRider2 = Celeste::JumpThru::GetPlayerRider();
                if (playerRider2 != nullptr && playerRider2->Speed.Y >= 0.f)
                {
                    playerRider2->Speed.Y = -200.f;
                }
                if (this->fragile)
                {
                    this->Collidable = false;
                    this->sprite->Play(u"fade", false, false);
                    this->respawnTimer = 2.5f;
                }
                else
                {
                    this->scale = Microsoft::Xna::Framework::Vector2(0.7f, 1.3f);
                    this->returning = true;
                }
            }
        }
        float num = this->speed;
        if (num < 0.f)
        {
            num = -220.f;
        }
        Celeste::Platform::MoveV(this->speed * Engine::get_DeltaTime(), num);
    }
}

void Cloud::Render()
{
    Microsoft::Xna::Framework::Vector2 value = this->scale;
    value *= 1.f + 0.1f * this->wiggler->get_Value();
    this->sprite->Scale = value;
    Monocle::Entity::Render();
}

Cloud::~Cloud()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Cloud::GetSharedMembers(System::Object::shared_members_type& result) const
{
    JumpThru::GetSharedMembers(result);
    
    result.Add("Celeste::Cloud::sprite", this->sprite);
    result.Add("Celeste::Cloud::wiggler", this->wiggler);
    result.Add("Celeste::Cloud::particleType", this->particleType);
    result.Add("Celeste::Cloud::sfx", this->sfx);
    result.Add("Celeste::Cloud::scale", this->scale);
}
#endif

} // namespace Celeste
