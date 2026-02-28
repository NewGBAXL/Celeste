#include "TempleBigEyeballShockwave.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>

#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/StateMachine.h"
#include "Monocle/MTexture.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "DisplacementRenderHook.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4126793013u, ::Celeste::TempleBigEyeballShockwave, ThisTypeBaseTypesInfo);

TempleBigEyeballShockwave::TempleBigEyeballShockwave() : distortionAlpha(0), hasHitPlayer(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-1000000);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(48.f, 200.f, -30.f, -100.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&TempleBigEyeballShockwave::OnPlayer, this)), nullptr, nullptr));
    System::SharedPtr<MTexture> mtexture = GFX::Game->idx_get(u"util/displacementcirclehollow");
    this->distortionTexture = mtexture->GetSubtexture(0, 0, mtexture->get_Width() / 2, mtexture->get_Height(), nullptr);
    Monocle::Entity::Add(System::MakeObject<DisplacementRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(&TempleBigEyeballShockwave::RenderDisplacement, this))));
}

System::SharedPtr<TempleBigEyeballShockwave> TempleBigEyeballShockwave::Init(Microsoft::Xna::Framework::Vector2 position)
{
    this->Position = position;
    this->Collidable = true;
    this->distortionAlpha = 0.f;
    this->hasHitPlayer = false;
    return System::MakeSharedPtr(this);
}

void TempleBigEyeballShockwave::Update()
{
    Monocle::Entity::Update();
    System::setter_sub_wrap(static_cast<Entity*>(this), &Entity::get_X, &Entity::set_X, 300.f * Engine::get_DeltaTime());
    this->distortionAlpha = Calc::Approach(this->distortionAlpha, 1.f, Engine::get_DeltaTime() * 4.f);
    if (Monocle::Entity::get_X() < (float)(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->get_Bounds().get_Left() - 20))
    {
        Monocle::Entity::RemoveSelf();
    }
}

void TempleBigEyeballShockwave::RenderDisplacement()
{
    this->distortionTexture->DrawCentered(this->Position, Microsoft::Xna::Framework::Color::get_White() * 0.8f * this->distortionAlpha, Microsoft::Xna::Framework::Vector2(0.9f, 1.5f));
}

void TempleBigEyeballShockwave::OnPlayer(System::SharedPtr<Player> player)
{
    if (player->StateMachine->get_State() != 2)
    {
        player->Speed.X = -100.f;
        if (player->Speed.Y > 30.f)
        {
            player->Speed.Y = 30.f;
        }
        if (!this->hasHitPlayer)
        {
            Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
            Audio::Play(u"event:/game/05_mirror_temple/eye_pulse", player->Position);
            this->hasHitPlayer = true;
        }
    }
}

TempleBigEyeballShockwave::~TempleBigEyeballShockwave()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TempleBigEyeballShockwave::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::TempleBigEyeballShockwave::distortionTexture", this->distortionTexture);
}
#endif

} // namespace Celeste
