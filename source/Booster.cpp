#include "Booster.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "VertexLight.h"
#include "Tags.h"
#include "SoundSource.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/ParticleSystem.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Circle.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Monocle/Alarm.h"
#include "MirrorReflection.h"
#include "LockBlock.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "EntityData.h"
#include "DashListener.h"
#include "BloomPoint.h"
#include "Backdrop.h"
#include "Audio.h"
#include "AreaData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1982228231u, ::Celeste::Booster, ThisTypeBaseTypesInfo);

const float Booster::RespawnTime = 1.f;
System::SharedPtr<Monocle::ParticleType> Booster::P_Burst;
System::SharedPtr<Monocle::ParticleType> Booster::P_BurstRed;
System::SharedPtr<Monocle::ParticleType> Booster::P_Appear;
System::SharedPtr<Monocle::ParticleType> Booster::P_RedAppear;
Microsoft::Xna::Framework::Vector2 Booster::playerOffset = Microsoft::Xna::Framework::Vector2(0.f, -2.f);

bool Booster::get_BoostingPlayer()
{
    return pr_BoostingPlayer;
}

void Booster::set_BoostingPlayer(bool value)
{
    pr_BoostingPlayer = value;
}

void Booster::_anonymous_method_0(System::SharedPtr<Booster> self, float f)
{
    this->sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + f * 0.25f);
}

Booster::Booster(Microsoft::Xna::Framework::Vector2 position, bool red) : Entity(position), pr_BoostingPlayer(false)
    , Ch9HubBooster(false), Ch9HubTransition(false), respawnTimer(0), cannotUseTimer(0), red(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-8500);
    Monocle::Entity::set_Collider(System::MakeObject<Circle>(10.f, 0.f, 2.f));
    this->red = red;
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(red ? System::String(u"boosterRed") : System::String(u"booster")));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Booster::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_White(), 1.f, 16, 32));
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(0.1f, 16.f));
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.5f, 4.f, static_cast<System::Action<float>>(std::bind(&Booster::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    Monocle::Entity::Add(this->dashRoutine = System::MakeObject<Coroutine>(false));
    Monocle::Entity::Add(this->dashListener = System::MakeObject<DashListener>());
    Monocle::Entity::Add(System::MakeObject<MirrorReflection>());
    Monocle::Entity::Add(this->loopingSfx = System::MakeObject<SoundSource>());
    this->dashListener->OnDash = System::Delegate<void(Microsoft::Xna::Framework::Vector2)>(&Booster::OnPlayerDashed, this);
    this->particleType = (red ? Booster::P_BurstRed : Booster::P_Burst);
}

Booster::Booster(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Booster(data->Position + offset, data->Bool(u"red", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Ch9HubBooster = data->Bool(u"ch9_hub_booster", false);
}

void Booster::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    System::SharedPtr<Image> image = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/booster/outline"));
    image->CenterOrigin();
    image->Color = Microsoft::Xna::Framework::Color::get_White() * 0.75f;
    this->outline = System::MakeObject<Entity>(this->Position);
    this->outline->set_Depth(8999);
    this->outline->Visible = false;
    this->outline->Add(image);
    this->outline->Add(System::MakeObject<MirrorReflection>());
    scene->Add(this->outline);
}

void Booster::Appear()
{
    Audio::Play(this->red ? System::String(u"event:/game/05_mirror_temple/redbooster_reappear") : System::String(u"event:/game/04_cliffside/greenbooster_reappear"), this->Position);
    this->sprite->Play(u"appear", false, false);
    this->wiggler->Start();
    this->Visible = true;
    this->AppearParticles();
}

void Booster::AppearParticles()
{
    System::SharedPtr<ParticleSystem> particlesBG = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG;
    for (int32_t i = 0; i < 360; i += 30)
    {
        particlesBG->Emit(this->red ? Booster::P_RedAppear : Booster::P_Appear, 1, Monocle::Entity::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 2.f, (float)i * 0.017453292f);
    }
}

void Booster::OnPlayer(System::SharedPtr<Player> player)
{
    if (this->respawnTimer <= 0.f && this->cannotUseTimer <= 0.f && !this->get_BoostingPlayer())
    {
        this->cannotUseTimer = 0.45f;
        if (this->red)
        {
            player->RedBoost(System::MakeSharedPtr(this));
        }
        else
        {
            player->Boost(System::MakeSharedPtr(this));
        }
        Audio::Play(this->red ? System::String(u"event:/game/05_mirror_temple/redbooster_enter") : System::String(u"event:/game/04_cliffside/greenbooster_enter"), this->Position);
        this->wiggler->Start();
        this->sprite->Play(u"inside", false, false);
        this->sprite->set_FlipX((player->Facing == Celeste::Facings::Left));
    }
}

void Booster::_anonymous_method_1(System::SharedPtr<Booster> self)
{
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<SoundSource>(u"event:/new_content/timeline_bubble_to_remembered"); tmp_0->DisposeOnTransition = false; return tmp_0; }());
}

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
void Booster::PlayerBoosted(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 direction)
{
    Audio::Play(this->red ? System::String(u"event:/game/05_mirror_temple/redbooster_dash") : System::String(u"event:/game/04_cliffside/greenbooster_dash"), this->Position);
    if (this->red)
    {
        this->loopingSfx->Play(u"event:/game/05_mirror_temple/redbooster_move", nullptr, 0.f);
        this->loopingSfx->DisposeOnTransition = false;
    }
    if (this->Ch9HubBooster && direction.Y < 0.f)
    {
        bool flag = true;
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<LockBlock>>> list = Monocle::Entity::get_Scene()->get_Entities()->FindAll<System::SharedPtr<LockBlock> >();
        if (list->get_Count() > 0)
        {
            {
                System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<LockBlock>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<LockBlock>>::Enumerator>(list->GetEnumerator());
                // Clearing resources under 'using' statement
                System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
                // ------------------------------------------
                
                try
                {
                    while (enumerator->MoveNext())
                    {
                        if (!enumerator->get_Current()->UnlockingRegistered)
                        {
                            flag = false;
                            break;
                        }
                    }
                }
                catch(...)
                {
                    __dispose_guard_0.SetCurrentException(std::current_exception());
                }
            }
        }
        if (flag)
        {
            this->Ch9HubTransition = true;
            Monocle::Entity::Add(Alarm::Create(Monocle::Alarm::AlarmMode::Oneshot, static_cast<System::Action<>>(std::bind(&Booster::_anonymous_method_1, this, System::MakeSharedPtr(this))), 2.f, true));
        }
    }
    this->set_BoostingPlayer(true);
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::Persistent) | BitTag::to_Int32(Tags::TransitionUpdate)));
    this->sprite->Play(u"spin", false, false);
    this->sprite->set_FlipX((player->Facing == Celeste::Facings::Left));
    this->outline->Visible = true;
    this->wiggler->Start();
    this->dashRoutine->Replace(this->BoostRoutine(player, direction));
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

System::SharedPtr<System::Collections::IEnumerator> Booster::BoostRoutine(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 dir)
{
    float angle = Calc::Angle((-dir));
    while ((player->StateMachine->get_State() == 2 || player->StateMachine->get_State() == 5) && this->get_BoostingPlayer())
    {
        this->sprite->set_RenderPosition(player->get_Center() + Booster::playerOffset);
        this->loopingSfx->Position = this->sprite->Position;
        if (Monocle::Entity::get_Scene()->OnInterval(0.02f))
        {
            (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->ParticlesBG->Emit(this->particleType, 2, player->get_Center() - dir * 3.f + Microsoft::Xna::Framework::Vector2(0.f, -2.f), Microsoft::Xna::Framework::Vector2(3.f, 3.f), angle);
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->PlayerReleased();
    if (player->StateMachine->get_State() == 4)
    {
        this->sprite->Visible = false;
    }
    while (Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->get_Transitioning())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Monocle::Entity::set_Tag(0);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Booster::OnPlayerDashed(Microsoft::Xna::Framework::Vector2 direction)
{
    if (this->get_BoostingPlayer())
    {
        this->set_BoostingPlayer(false);
    }
}

void Booster::PlayerReleased()
{
    Audio::Play(this->red ? System::String(u"event:/game/05_mirror_temple/redbooster_end") : System::String(u"event:/game/04_cliffside/greenbooster_end"), this->sprite->get_RenderPosition());
    this->sprite->Play(u"pop", false, false);
    this->cannotUseTimer = 0.f;
    this->respawnTimer = 1.f;
    this->set_BoostingPlayer(false);
    this->wiggler->Stop();
    this->loopingSfx->Stop(true);
}

void Booster::PlayerDied()
{
    if (this->get_BoostingPlayer())
    {
        this->PlayerReleased();
        this->dashRoutine->Active = false;
        Monocle::Entity::set_Tag(0);
    }
}

void Booster::Respawn()
{
    Audio::Play(this->red ? System::String(u"event:/game/05_mirror_temple/redbooster_reappear") : System::String(u"event:/game/04_cliffside/greenbooster_reappear"), this->Position);
    this->sprite->Position = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->sprite->Play(u"loop", true, false);
    this->wiggler->Start();
    this->sprite->Visible = true;
    this->outline->Visible = false;
    this->AppearParticles();
}

void Booster::Update()
{
    Monocle::Entity::Update();
    if (this->cannotUseTimer > 0.f)
    {
        this->cannotUseTimer -= Engine::get_DeltaTime();
    }
    if (this->respawnTimer > 0.f)
    {
        this->respawnTimer -= Engine::get_DeltaTime();
        if (this->respawnTimer <= 0.f)
        {
            this->Respawn();
        }
    }
    if (!this->dashRoutine->Active && this->respawnTimer <= 0.f)
    {
        Microsoft::Xna::Framework::Vector2 target = Microsoft::Xna::Framework::Vector2::get_Zero();
        System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr && Monocle::Entity::CollideCheck(entity))
        {
            target = entity->get_Center() + Booster::playerOffset - this->Position;
        }
        this->sprite->Position = Calc::Approach(this->sprite->Position, target, 80.f * Engine::get_DeltaTime());
    }
    if (this->sprite->get_CurrentAnimationID() == u"inside" && !this->get_BoostingPlayer() && !Monocle::Entity::CollideCheck<System::SharedPtr<Player> >())
    {
        this->sprite->Play(u"loop", false, false);
    }
}

void Booster::Render()
{
    Microsoft::Xna::Framework::Vector2 position = this->sprite->Position;
    this->sprite->Position = Calc::Floor(position);
    if (this->sprite->get_CurrentAnimationID() != u"pop" && this->sprite->Visible)
    {
        this->sprite->DrawOutline(1);
    }
    Monocle::Entity::Render();
    this->sprite->Position = position;
}

void Booster::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->Ch9HubTransition)
    {
        System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(scene);
        
        {
            auto backdrop_enumerator = (level->Background->GetEach<System::SharedPtr<Backdrop> >(u"bright"))->GetEnumerator();
            while (backdrop_enumerator->MoveNext())
            {
                auto&& backdrop = backdrop_enumerator->get_Current();
                
                backdrop->ForceVisible = false;
                backdrop->FadeAlphaMultiplier = 1.f;
            }
        }
        level->Bloom->Base = AreaData::Get(level)->BloomBase + 0.25f;
        level->Session->BloomBaseAdd = 0.25f;
    }
    Monocle::Entity::Removed(scene);
}

Booster::~Booster()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Booster::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Booster::sprite", this->sprite);
    result.Add("Celeste::Booster::outline", this->outline);
    result.Add("Celeste::Booster::wiggler", this->wiggler);
    result.Add("Celeste::Booster::bloom", this->bloom);
    result.Add("Celeste::Booster::light", this->light);
    result.Add("Celeste::Booster::dashRoutine", this->dashRoutine);
    result.Add("Celeste::Booster::dashListener", this->dashListener);
    result.Add("Celeste::Booster::particleType", this->particleType);
    result.Add("Celeste::Booster::loopingSfx", this->loopingSfx);
}
#endif

} // namespace Celeste
