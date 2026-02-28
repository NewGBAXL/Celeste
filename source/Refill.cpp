#include "Refill.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "VertexLight.h"
#include "SlashFx.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Sprite.h"
#include "Monocle/SineWave.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/GraphicsComponent.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "MirrorReflection.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Celeste.h"
#include "BloomPoint.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2638614111u, ::Celeste::Refill, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> Refill::P_Shatter;
System::SharedPtr<Monocle::ParticleType> Refill::P_Regen;
System::SharedPtr<Monocle::ParticleType> Refill::P_Glow;
System::SharedPtr<Monocle::ParticleType> Refill::P_ShatterTwo;
System::SharedPtr<Monocle::ParticleType> Refill::P_RegenTwo;
System::SharedPtr<Monocle::ParticleType> Refill::P_GlowTwo;

void Refill::_anonymous_method_0(System::SharedPtr<Refill> self, System::String anim)
{
    this->flash->Visible = false;
}

void Refill::_anonymous_method_1(System::SharedPtr<Refill> self, float v)
{
    this->sprite->Scale = (this->flash->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + v * 0.2f));
}

Refill::Refill(Microsoft::Xna::Framework::Vector2 position, bool twoDashes, bool oneUse) : Entity(position)
    , twoDashes(false), oneUse(false), respawnTimer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(16.f, 16.f, -8.f, -8.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Refill::OnPlayer, this)), nullptr, nullptr));
    this->twoDashes = twoDashes;
    this->oneUse = oneUse;
    System::String str;
    if (twoDashes)
    {
        str = u"objects/refillTwo/";
        this->p_shatter = Refill::P_ShatterTwo;
        this->p_regen = Refill::P_RegenTwo;
        this->p_glow = Refill::P_GlowTwo;
    }
    else
    {
        str = u"objects/refill/";
        this->p_shatter = Refill::P_Shatter;
        this->p_regen = Refill::P_Regen;
        this->p_glow = Refill::P_Glow;
    }
    Monocle::Entity::Add(this->outline = System::MakeObject<Image>(GFX::Game->idx_get(str + u"outline")));
    this->outline->CenterOrigin();
    this->outline->Visible = false;
    Monocle::Entity::Add(this->sprite = System::MakeObject<Sprite>(GFX::Game, str + u"idle"));
    this->sprite->AddLoop(u"idle", u"", 0.1f);
    this->sprite->Play(u"idle", false, false);
    this->sprite->CenterOrigin();
    Monocle::Entity::Add(this->flash = System::MakeObject<Sprite>(GFX::Game, str + u"flash"));
    this->flash->Add(u"flash", u"", 0.05f);
    this->flash->OnFinish = std::bind(&Refill::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    this->flash->CenterOrigin();
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(1.f, 4.f, static_cast<System::Action<float>>(std::bind(&Refill::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    Monocle::Entity::Add(System::MakeObject<MirrorReflection>());
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(0.8f, 16.f));
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_White(), 1.f, 16, 48));
    Monocle::Entity::Add(this->sine = System::MakeObject<SineWave>(0.6f, 0.f));
    this->sine->Randomize();
    this->UpdateY();
    Monocle::Entity::set_Depth(-100);
}

Refill::Refill(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Refill(data->Position + offset, data->Bool(u"twoDash", false), data->Bool(u"oneUse", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void Refill::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
}

void Refill::Update()
{
    Monocle::Entity::Update();
    if (this->respawnTimer > 0.f)
    {
        this->respawnTimer -= Engine::get_DeltaTime();
        if (this->respawnTimer <= 0.f)
        {
            this->Respawn();
        }
    }
    else if (Monocle::Entity::get_Scene()->OnInterval(0.1f))
    {
        this->level->ParticlesFG->Emit(this->p_glow, 1, this->Position, Microsoft::Xna::Framework::Vector2::get_One() * 5.f);
    }
    this->UpdateY();
    this->light->Alpha = Calc::Approach(this->light->Alpha, this->sprite->Visible ? 1.f : 0.f, 4.f * Engine::get_DeltaTime());
    this->bloom->Alpha = this->light->Alpha * 0.8f;
    if (Monocle::Entity::get_Scene()->OnInterval(2.f) && this->sprite->Visible)
    {
        this->flash->Play(u"flash", true, false);
        this->flash->Visible = true;
    }
}

void Refill::Respawn()
{
    if (!this->Collidable)
    {
        this->Collidable = true;
        this->sprite->Visible = true;
        this->outline->Visible = false;
        Monocle::Entity::set_Depth(-100);
        this->wiggler->Start();
        Audio::Play(this->twoDashes ? System::String(u"event:/new_content/game/10_farewell/pinkdiamond_return") : System::String(u"event:/game/general/diamond_return"), this->Position);
        this->level->ParticlesFG->Emit(this->p_regen, 16, this->Position, Microsoft::Xna::Framework::Vector2::get_One() * 2.f);
    }
}

void Refill::UpdateY()
{
    this->flash->set_Y((System::setter_wrap(this->sprite.GetPointer(), &GraphicsComponent::set_Y, (System::setter_wrap(static_cast<BloomPoint*>(this->bloom.GetPointer()), &BloomPoint::set_Y, this->sine->get_Value() * 2.f)))));
}

void Refill::Render()
{
    if (this->sprite->Visible)
    {
        this->sprite->DrawOutline(1);
    }
    Monocle::Entity::Render();
}

void Refill::OnPlayer(System::SharedPtr<Player> player)
{
    if (player->UseRefill(this->twoDashes))
    {
        Audio::Play(this->twoDashes ? System::String(u"event:/new_content/game/10_farewell/pinkdiamond_touch") : System::String(u"event:/game/general/diamond_touch"), this->Position);
        Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
        this->Collidable = false;
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->RefillRoutine(player), true));
        this->respawnTimer = 2.5f;
    }
}

System::SharedPtr<System::Collections::IEnumerator> Refill::RefillRoutine(System::SharedPtr<Player> player)
{
    Celeste::Celeste::Freeze(0.05f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    this->level->Shake(0.3f);
    this->sprite->Visible = (this->flash->Visible = false);
    if (!this->oneUse)
    {
        this->outline->Visible = true;
    }
    Monocle::Entity::set_Depth(8999);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.05f;
    
    float num = Calc::Angle(player->Speed);
    this->level->ParticlesFG->Emit(this->p_shatter, 5, this->Position, Microsoft::Xna::Framework::Vector2::get_One() * 4.f, num - 1.5707964f);
    this->level->ParticlesFG->Emit(this->p_shatter, 5, this->Position, Microsoft::Xna::Framework::Vector2::get_One() * 4.f, num + 1.5707964f);
    SlashFx::Burst(this->Position, num);
    if (this->oneUse)
    {
        Monocle::Entity::RemoveSelf();
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

Refill::~Refill()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Refill::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Refill::sprite", this->sprite);
    result.Add("Celeste::Refill::flash", this->flash);
    result.Add("Celeste::Refill::outline", this->outline);
    result.Add("Celeste::Refill::wiggler", this->wiggler);
    result.Add("Celeste::Refill::bloom", this->bloom);
    result.Add("Celeste::Refill::light", this->light);
    result.Add("Celeste::Refill::level", this->level);
    result.Add("Celeste::Refill::sine", this->sine);
    result.Add("Celeste::Refill::p_shatter", this->p_shatter);
    result.Add("Celeste::Refill::p_regen", this->p_regen);
    result.Add("Celeste::Refill::p_glow", this->p_glow);
}
#endif

} // namespace Celeste
