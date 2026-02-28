#include "CS10_MissTheBird.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>

#include "SoundEmitter.h"
#include "Solid.h"
#include "RumbleTrigger.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "MoonGlitchBackgroundTrigger.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/Alarm.h"
#include "LightningStrike.h"
#include "LevelEndingHook.h"
#include "Level.h"
#include "FMOD/Studio/EventInstance.h"
#include "FlingBirdIntro.h"
#include "Facings.h"
#include "Dust.h"
#include "CutsceneNode.h"
#include "CollisionData.h"
#include "BirdNPC.h"
#include "Audio.h"

namespace Celeste
{
using Collision = System::MulticastDelegate<void(Celeste::CollisionData)>;
} // namespace Celeste


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2234365959u, ::Celeste::CS10_MissTheBird, ThisTypeBaseTypesInfo);

const System::String CS10_MissTheBird::Flag = u"MissTheBird";

void CS10_MissTheBird::_anonymous_method_0(System::SharedPtr<CS10_MissTheBird> self)
{
    Audio::Stop(this->crashMusicSfx, true);
}

CS10_MissTheBird::CS10_MissTheBird(System::SharedPtr<Player> player, System::SharedPtr<FlingBirdIntro> flingBird)
    : CutsceneEntity(true, false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->player = player;
    this->flingBird = flingBird;
    Monocle::Entity::Add(System::MakeObject<LevelEndingHook>(static_cast<System::Action<>>(std::bind(&CS10_MissTheBird::_anonymous_method_0, this, System::MakeSharedPtr(this)))));
}

void CS10_MissTheBird::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

void CS10_MissTheBird::_anonymous_method_2(System::SharedPtr<CS10_MissTheBird> self)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->bird->FlyAway(0.2f), true));
    this->bird->Position += Microsoft::Xna::Framework::Vector2(0.f, -4.f);
}

void CS10_MissTheBird::_anonymous_method_1(System::SharedPtr<CS10_MissTheBird> self)
{
    this->bird->Sprite->Play(u"hoverStressed", false, false);
    Monocle::Entity::Add(Alarm::Create(Monocle::Alarm::AlarmMode::Oneshot, static_cast<System::Action<>>(std::bind(&CS10_MissTheBird::_anonymous_method_2, this, System::MakeSharedPtr(this))), 0.8f, true));
}

System::SharedPtr<System::Collections::IEnumerator> CS10_MissTheBird::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    Audio::SetMusicParam(u"bird_grab", 1.f);
    this->crashMusicSfx = Audio::Play(u"event:/new_content/music/lvl10/cinematic/bird_crash_first");
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.flingBird.DoGrabbingRoutine (this.player);
    
    this->bird = System::MakeObject<BirdNPC>(this->flingBird->Position, Celeste::BirdNPC::Modes::None);
    level->Add(this->bird);
    this->flingBird->RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    level->ResetZoom();
    level->Shake(0.5f);
    this->player->Position = Calc::Floor(this->player->Position);
    this->player->DummyGravity = true;
    this->player->DummyAutoAnimate = false;
    this->player->DummyFriction = false;
    this->player->ForceCameraUpdate = true;
    this->player->Speed = Microsoft::Xna::Framework::Vector2(200.f, 200.f);
    this->bird->Position += Microsoft::Xna::Framework::Vector2::get_UnitX() * 16.f;
    this->bird->Add(System::MakeObject<Coroutine>(this->bird->Startle(nullptr, 0.5f, System::Nullable<Microsoft::Xna::Framework::Vector2>(Microsoft::Xna::Framework::Vector2(3.f, 0.25f))), true));
    Monocle::Entity::Add(Alarm::Create(Monocle::Alarm::AlarmMode::Oneshot, static_cast<System::Action<>>(std::bind(&CS10_MissTheBird::_anonymous_method_1, this, System::MakeSharedPtr(this))), 0.1f, true));
    while (!this->player->OnGround(1))
    {
        this->player->MoveVExact(1, static_cast<Collision>(nullptr), nullptr);
    }
    Engine::TimeRate = 0.5f;
    this->player->Sprite->Play(u"roll", false, false);
    while (this->player->Speed.X != 0.f)
    {
        this->player->Speed.X = Calc::Approach(this->player->Speed.X, 0.f, 120.f * Engine::get_DeltaTime());
        if (Celeste::CutsceneEntity::get_Scene()->OnInterval(0.1f))
        {
            Dust::BurstFG(this->player->Position, -1.5707964f, 2, 4.f, nullptr);
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    while (Engine::TimeRate < 1.f)
    {
        Engine::TimeRate = Calc::Approach(Engine::TimeRate, 1.f, 4.f * Engine::get_DeltaTime());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->Speed.X = 0.f;
    this->player->DummyFriction = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    Monocle::Entity::Add(this->zoomRoutine = System::MakeObject<Coroutine>(level->ZoomTo(Microsoft::Xna::Framework::Vector2(160.f, 110.f), 1.5f, 6.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.5f;
    
    this->player->Sprite->Play(u"rollGetUp", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->player->ForceCameraUpdate = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH9_MISS_THE_BIRD", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.StandUpFaceLeft),
    	new Func<IEnumerator> (this.TakeStepLeft),
    	new Func<IEnumerator> (this.TakeStepRight),
    	new Func<IEnumerator> (this.FlickerBlackhole),
    	new Func<IEnumerator> (this.OpenBlackhole)
    });
    
    this->StartMusic();
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_MissTheBird::StandUpFaceLeft()
{
    while (!this->zoomRoutine->get_Finished())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Audio::Play(u"event:/char/madeline/stand", this->player->Position);
    this->player->DummyAutoAnimate = true;
    this->player->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_MissTheBird::TakeStepLeft()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.player.X - 16f, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_MissTheBird::TakeStepRight()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.player.X + 32f, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_MissTheBird::FlickerBlackhole()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    Audio::Play(u"event:/new_content/game/10_farewell/glitch_medium");
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return MoonGlitchBackgroundTrigger.GlitchRoutine (0.5f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.player.X - 8f, true, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_MissTheBird::OpenBlackhole()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->Level->ResetZoom();
    this->Level->Flash(Microsoft::Xna::Framework::Color::get_White(), false);
    this->Level->Shake(0.4f);
    this->Level->Add(System::MakeObject<LightningStrike>(Microsoft::Xna::Framework::Vector2(this->player->get_X(), (float)this->Level->get_Bounds().get_Top()), 80, 240.f, 0.f));
    this->Level->Add(System::MakeObject<LightningStrike>(Microsoft::Xna::Framework::Vector2(this->player->get_X() - 100.f, (float)this->Level->get_Bounds().get_Top()), 90, 240.f, 0.5f));
    Audio::Play(u"event:/new_content/game/10_farewell/lightning_strike");
    this->TriggerEnvironmentalEvents();
    this->StartMusic();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS10_MissTheBird::StartMusic()
{
    this->Level->Session->Audio->Music->Event = u"event:/new_content/music/lvl10/part03";
    this->Level->Session->Audio->Ambience->Event = u"event:/new_content/env/10_voidspiral";
    this->Level->Session->Audio->Apply(false);
}

void CS10_MissTheBird::TriggerEnvironmentalEvents()
{
    System::SharedPtr<CutsceneNode> cutsceneNode = CutsceneNode::Find(u"player_skip");
    if (cutsceneNode != nullptr)
    {
        RumbleTrigger::ManuallyTrigger(cutsceneNode->get_X(), 0.f);
    }
    System::SharedPtr<MoonGlitchBackgroundTrigger> moonGlitchBackgroundTrigger = Celeste::CutsceneEntity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<MoonGlitchBackgroundTrigger> >();
    if (moonGlitchBackgroundTrigger != nullptr)
    {
        moonGlitchBackgroundTrigger->Invoke();
    }
}

void CS10_MissTheBird::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    Audio::Stop(this->crashMusicSfx, true);
    Engine::TimeRate = 1.f;
    level->Session->SetFlag(u"MissTheBird", true);
    if (this->WasSkipped)
    {
        this->player->Sprite->Play(u"idle", false, false);
        System::SharedPtr<CutsceneNode> cutsceneNode = CutsceneNode::Find(u"player_skip");
        if (cutsceneNode != nullptr)
        {
            this->player->Position = Calc::Floor(cutsceneNode->Position);
            level->Camera->Position = this->player->get_CameraTarget();
        }
        if (this->flingBird != nullptr)
        {
            if (this->flingBird->CrashSfxEmitter != nullptr)
            {
                this->flingBird->CrashSfxEmitter->RemoveSelf();
            }
            this->flingBird->RemoveSelf();
        }
        if (this->bird != nullptr)
        {
            this->bird->RemoveSelf();
        }
        this->TriggerEnvironmentalEvents();
        this->StartMusic();
    }
    this->player->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->player->DummyAutoAnimate = true;
    this->player->DummyFriction = true;
    this->player->DummyGravity = true;
    this->player->ForceCameraUpdate = false;
    this->player->StateMachine->set_State(0);
}

CS10_MissTheBird::~CS10_MissTheBird()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS10_MissTheBird::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS10_MissTheBird::player", this->player);
    result.Add("Celeste::CS10_MissTheBird::flingBird", this->flingBird);
    result.Add("Celeste::CS10_MissTheBird::bird", this->bird);
    result.Add("Celeste::CS10_MissTheBird::zoomRoutine", this->zoomRoutine);
    result.Add("Celeste::CS10_MissTheBird::crashMusicSfx", this->crashMusicSfx);
}
#endif

} // namespace Celeste
