#include "CS04_Gondola.h"

#include <system/setters_wrap.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>
#include <functional>

#include "WindSnowFG.h"
#include "SpotlightWipe.h"
#include "SoundSource.h"
#include "Solid.h"
#include "Selfie.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "ReflectionTentacles.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "Parallax.h"
#include "NPC.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Input.h"
#include "Gondola.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "Distort.h"
#include "BreathingRumbler.h"
#include "BreathingMinigame.h"
#include "BadelineDummy.h"
#include "Backdrop.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(62197764u, ::Celeste::CS04_Gondola, ThisTypeBaseTypesInfo);

const float CS04_Gondola::gondolaMaxSpeed = 64.f;

CS04_Gondola::CS04_Gondola(System::SharedPtr<NPC> theo, System::SharedPtr<Gondola> gondola, System::SharedPtr<Player> player)
    : CutsceneEntity(false, true), LoopCloudsAt(0)
    , tentacles(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<ReflectionTentacles>>>())
    , gondolaPercent(0), AutoSnapCharacters(false), theoXOffset(0), playerXOffset(0), gondolaSpeed(0), shakeTimer(0)
    , anxiety(0), anxietyStutter(0), anxietyRumble(0), gondolaState(((Celeste::CS04_Gondola::GondolaStates)0))
{
    this->theo = theo;
    this->gondola = gondola;
    this->player = player;
}

void CS04_Gondola::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    level->RegisterAreaComplete();
    
    {
        auto backdrop_enumerator = (level->Foreground->Backdrops)->GetEnumerator();
        while (backdrop_enumerator->MoveNext())
        {
            auto&& backdrop = backdrop_enumerator->get_Current();
            
            if (System::ObjectExt::Is<WindSnowFG>(backdrop))
            {
                this->windSnowFg = (System::AsCast<Celeste::WindSnowFG>(backdrop));
            }
        }
    }
    Monocle::Entity::Add(this->moveLoopSfx = System::MakeObject<SoundSource>());
    Monocle::Entity::Add(this->haltLoopSfx = System::MakeObject<SoundSource>());
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::Cutscene()
{
    this->player->StateMachine->set_State(11);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.gondola.X + 16, false, 1f, false);
    
    while (!this->player->OnGround(1))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Audio::SetMusic(u"event:/music/lvl1/theo", true, true);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH4_GONDOLA", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.EnterTheo),
    	new Func<IEnumerator> (this.CheckOnTheo),
    	new Func<IEnumerator> (this.GetUpTheo),
    	new Func<IEnumerator> (this.LookAtLever),
    	new Func<IEnumerator> (this.PullLever),
    	new Func<IEnumerator> (this.WaitABit),
    	new Func<IEnumerator> (this.WaitForCenter),
    	new Func<IEnumerator> (this.SelfieThenStallsOut),
    	new Func<IEnumerator> (this.MovePlayerLeft),
    	new Func<IEnumerator> (this.SnapLeverOff),
    	new Func<IEnumerator> (this.DarknessAppears),
    	new Func<IEnumerator> (this.DarknessConsumes),
    	new Func<IEnumerator> (this.CantBreath),
    	new Func<IEnumerator> (this.StartBreathing),
    	new Func<IEnumerator> (this.Ascend),
    	new Func<IEnumerator> (this.WaitABit),
    	new Func<IEnumerator> (this.TheoTakesOutPhone),
    	new Func<IEnumerator> (this.FaceTheo)
    });
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.ShowPhoto ();
    
    Celeste::CutsceneEntity::EndCutscene(this->Level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS04_Gondola::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    if (this->rumbler != nullptr)
    {
        this->rumbler->RemoveSelf();
        this->rumbler.reset();
    }
    level->CompleteArea(true, false, false);
    if (!this->WasSkipped)
    {
        SpotlightWipe::Modifier = 120.f;
        SpotlightWipe::FocusPoint = Microsoft::Xna::Framework::Vector2(320.f, 180.f) / 2.f;
    }
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::EnterTheo()
{
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.PanCamera (new Vector2 ((float)this.Level.Bounds.Left, this.theo.Y - 90f), 1f, null);
    
    this->theo->Visible = true;
    float theoStartX = this->theo->get_X();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.theo.MoveTo (new Vector2 (theoStartX + 35f, this.theo.Y), false, null, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.6f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.theo.MoveTo (new Vector2 (theoStartX + 60f, this.theo.Y), false, null, false);
    
    Audio::Play(u"event:/game/04_cliffside/gondola_theo_fall", this->theo->Position);
    this->theo->Sprite->Play(u"idleEdge", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->theo->Sprite->Play(u"falling", false, false);
    System::setter_add_wrap(this->theo.GetPointer(), &NPC::get_X, &NPC::set_X, 4.f);
    this->theo->set_Depth(-10010);
    float speed = 80.f;
    while (this->theo->get_Y() < this->player->get_Y())
    {
        System::setter_add_wrap(this->theo.GetPointer(), &NPC::get_Y, &NPC::set_Y, speed * Engine::get_DeltaTime());
        speed += 120.f * Engine::get_DeltaTime();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Level->DirectionalShake(Microsoft::Xna::Framework::Vector2(0.f, 1.f), 0.3f);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    this->theo->set_Y(this->player->get_Y());
    this->theo->Sprite->Play(u"hitGround", false, false);
    this->theo->Sprite->Rate = 0.f;
    this->theo->set_Depth(1000);
    this->theo->Sprite->Scale = Microsoft::Xna::Framework::Vector2(1.3f, 0.8f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_start = this->theo->Sprite->Scale;
    Microsoft::Xna::Framework::Vector2 &start = _lch_start.GetCapture();
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, static_cast<Ease::Easer>(nullptr), 2.f, true);
    auto self = System::SharedPtr<CS04_Gondola>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_start, &start, self](System::SharedPtr<Tween> t) -> void
    {
        self->theo->Sprite->Scale.X = Microsoft::Xna::Framework::MathHelper::Lerp(start.X, 1.f, t->get_Eased());
        self->theo->Sprite->Scale.Y = Microsoft::Xna::Framework::MathHelper::Lerp(start.Y, 1.f, t->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("start", start).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    Monocle::Entity::Add(tween);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.PanCamera (new Vector2 ((float)this.Level.Bounds.Left, this.theo.Y - 120f), 1f, null);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.6f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::CheckOnTheo()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.gondola.X - 18f, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::GetUpTheo()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.4f;
    
    Audio::Play(u"event:/game/04_cliffside/gondola_theo_recover", this->theo->Position);
    this->theo->Sprite->Rate = 1.f;
    this->theo->Sprite->Play(u"recoverGround", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.6f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.theo.MoveTo (new Vector2 (this.gondola.X - 50f, this.player.Y), false, null, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::LookAtLever()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.theo.MoveTo (new Vector2 (this.gondola.X + 7f, this.theo.Y), false, null, false);
    
    this->player->Facing = Celeste::Facings::Right;
    this->theo->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS04_Gondola::_anonymous_method_0(System::SharedPtr<Monocle::Tween> t)
{
    if (Audio::CurrentMusic == u"event:/music/lvl1/theo")
    {
        Audio::SetMusicParam(u"fade", 1.f - t->get_Eased());
    }
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::PullLever()
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->player->DummyWalkToExact((int32_t)this->gondola->get_X() - 7, false, 1.f, false), true));
    this->theo->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Audio::Play(u"event:/game/04_cliffside/gondola_theo_lever_start", this->theo->Position);
    this->theo->Sprite->Play(u"pullVent", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    this->gondola->Lever->Play(u"pulled", false, false);
    this->theo->Sprite->Play(u"fallVent", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.6f;
    
    this->Level->Shake(0.3f);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Long);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.PanCamera (this.gondola.Position + new Vector2 (-160f, -120f), 1f, null);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->Level->Background->Backdrops->Add(this->loopingCloud = System::MakeObject<Parallax>(GFX::Game->idx_get(u"bgs/04/bgCloudLoop")));
    this->Level->Background->Backdrops->Add(this->bottomCloud = System::MakeObject<Parallax>(GFX::Game->idx_get(u"bgs/04/bgCloud")));
    this->loopingCloud->LoopX = (this->bottomCloud->LoopX = true);
    this->loopingCloud->LoopY = (this->bottomCloud->LoopY = false);
    this->loopingCloud->Position.Y = this->Level->Camera->Top - (float)this->loopingCloud->Texture->get_Height() - (float)this->bottomCloud->Texture->get_Height();
    this->bottomCloud->Position.Y = this->Level->Camera->Top - (float)this->bottomCloud->Texture->get_Height();
    this->LoopCloudsAt = this->bottomCloud->Position.Y;
    this->AutoSnapCharacters = true;
    this->theoXOffset = this->theo->get_X() - this->gondola->get_X();
    this->playerXOffset = this->player->get_X() - this->gondola->get_X();
    this->player->StateMachine->set_State(17);
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, static_cast<Ease::Easer>(nullptr), 16.f, true);
    tween->OnUpdate = &CS04_Gondola::_anonymous_method_0;
    Monocle::Entity::Add(tween);
    System::SharedPtr<SoundSource> soundSource = System::MakeObject<SoundSource>();
    soundSource->Position = this->gondola->LeftCliffside->Position;
    soundSource->Play(u"event:/game/04_cliffside/gondola_cliffmechanism_start", nullptr, 0.f);
    Monocle::Entity::Add(soundSource);
    this->moveLoopSfx->Play(u"event:/game/04_cliffside/gondola_movement_loop", nullptr, 0.f);
    this->Level->Shake(0.3f);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::FullSecond);
    this->gondolaSpeed = 32.f;
    this->gondola->RotationSpeed = 1.f;
    this->gondolaState = Celeste::CS04_Gondola::GondolaStates::MovingToCenter;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.MoveTheoOnGondola (12f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->theo->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::WaitABit()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::WaitForCenter()
{
    while (this->gondolaState != Celeste::CS04_Gondola::GondolaStates::InCenter)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->theo->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.MovePlayerOnGondola (-20f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::SelfieThenStallsOut()
{
    Audio::SetMusic(u"event:/music/lvl4/minigame", true, true);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Level->ZoomTo(Microsoft::Xna::Framework::Vector2(160.f, 110.f), 2.f, 0.5f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    this->theo->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->MovePlayerOnGondola(this->theoXOffset - 8.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    Audio::Play(u"event:/game/04_cliffside/gondola_theoselfie_halt", this->theo->Position);
    this->theo->Sprite->Play(u"holdOutPhone", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.5f;
    
    this->theoXOffset += 4.f;
    this->playerXOffset += 4.f;
    this->gondola->RotationSpeed = -1.f;
    this->gondolaState = Celeste::CS04_Gondola::GondolaStates::Stopped;
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Long);
    this->theo->Sprite->Play(u"takeSelfieImmediate", false, false);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->PanCamera(this->gondola->Position + Calc::SafeNormalize((this->gondola->get_Destination() - this->gondola->Position)) * 32.f + Microsoft::Xna::Framework::Vector2(-160.f, -120.f), 0.3f, Ease::CubeOut), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->Level->Flash(Microsoft::Xna::Framework::Color::get_White(), false);
    this->Level->Add(this->evil = System::MakeObject<BadelineDummy>(Microsoft::Xna::Framework::Vector2::get_Zero()));
    this->evil->Appear(this->Level, false);
    this->evil->Floatness = 0.f;
    this->evil->set_Depth(-1000000);
    this->moveLoopSfx->Stop(true);
    this->haltLoopSfx->Play(u"event:/game/04_cliffside/gondola_halted_loop", nullptr, 0.f);
    this->gondolaState = Celeste::CS04_Gondola::GondolaStates::Shaking;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.PanCamera (this.gondola.Position + new Vector2 (-160f, -120f), 1f, null);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::MovePlayerLeft()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.MovePlayerOnGondola (-20f);
    
    this->theo->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.MovePlayerOnGondola (20f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.MovePlayerOnGondola (-10f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::SnapLeverOff()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.MoveTheoOnGondola (7f, true);
    
    Audio::Play(u"event:/game/04_cliffside/gondola_theo_lever_fail", this->theo->Position);
    this->theo->Sprite->Play(u"pullVent", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->theo->Sprite->Play(u"fallVent", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->gondola->BreakLever();
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    this->Level->Shake(0.3f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::DarknessAppears()
{
    Audio::SetMusicParam(u"calm", 0.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->player->Sprite->Play(u"tired", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->evil->Vanish();
    this->evil.reset();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    this->Level->NextColorGrade(u"panicattack", 1.f);
    this->Level->Shake(0.3f);
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
    this->BurstTentacles(3, 90.f, 200.f);
    Audio::Play(u"event:/game/04_cliffside/gondola_scaryhair_01", this->gondola->Position);
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 2.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        this->Level->Background->Fade = p;
        this->anxiety = p;
        if (this->windSnowFg != nullptr)
        {
            this->windSnowFg->Alpha = 1.f - p;
        }
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::DarknessConsumes()
{
    this->Level->Shake(0.3f);
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    Audio::Play(u"event:/game/04_cliffside/gondola_scaryhair_02", this->gondola->Position);
    this->BurstTentacles(2, 60.f, 200.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.MoveTheoOnGondola (0f, true);
    
    this->theo->Sprite->Play(u"comfortStart", false, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::CantBreath()
{
    this->Level->Shake(0.3f);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    Audio::Play(u"event:/game/04_cliffside/gondola_scaryhair_03", this->gondola->Position);
    this->BurstTentacles(1, 30.f, 200.f);
    this->BurstTentacles(0, 0.f, 100.f);
    this->rumbler = System::MakeObject<BreathingRumbler>();
    Celeste::CutsceneEntity::get_Scene()->Add(this->rumbler);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::StartBreathing()
{
    System::SharedPtr<BreathingMinigame> breathing = System::MakeObject<BreathingMinigame>(true, this->rumbler);
    Celeste::CutsceneEntity::get_Scene()->Add(breathing);
    while (!breathing->Completed)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    
    {
        auto reflectionTentacles_enumerator = (this->tentacles)->GetEnumerator();
        while (reflectionTentacles_enumerator->MoveNext())
        {
            auto&& reflectionTentacles = reflectionTentacles_enumerator->get_Current();
            
            reflectionTentacles->RemoveSelf();
        }
    }
    this->anxiety = 0.f;
    this->Level->Background->Fade = 0.f;
    this->Level->SnapColorGrade(nullptr);
    this->gondola->CancelPullSides();
    this->Level->ResetZoom();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    Audio::Play(u"event:/game/04_cliffside/gondola_restart", this->gondola->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->moveLoopSfx->Play(u"event:/game/04_cliffside/gondola_movement_loop", nullptr, 0.f);
    this->haltLoopSfx->Stop(true);
    this->Level->Shake(0.3f);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Long);
    this->gondolaState = Celeste::CS04_Gondola::GondolaStates::InCenter;
    this->gondola->RotationSpeed = 0.5f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::Ascend()
{
    this->gondolaState = Celeste::CS04_Gondola::GondolaStates::MovingToEnd;
    while (this->gondolaState != Celeste::CS04_Gondola::GondolaStates::Stopped)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Level->Shake(0.3f);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Long);
    this->moveLoopSfx->Stop(true);
    Audio::Play(u"event:/game/04_cliffside/gondola_finish", this->gondola->Position);
    this->gondola->RotationSpeed = 0.5f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    while (this->gondola->Rotation > 0.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->gondola->Rotation = (this->gondola->RotationSpeed = 0.f);
    this->Level->Shake(0.3f);
    this->AutoSnapCharacters = false;
    this->player->StateMachine->set_State(11);
    this->player->Position = Calc::Floor(this->player->Position);
    while (this->player->CollideCheck<System::SharedPtr<Solid> >())
    {
        System::SharedPtr<Player> player = this->player;
        float y = player->get_Y();
        player->set_Y(y - 1.f);
    }
    this->theo->Position.Y = this->player->Position.Y;
    this->theo->Sprite->Play(u"comfortRecover", false, false);
    this->theo->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.gondola.X + 80f, false, 1f, false);
    
    this->player->DummyAutoAnimate = false;
    this->player->Sprite->Play(u"tired", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.theo.MoveTo (new Vector2 (this.gondola.X + 64f, this.theo.Y), false, null, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::TheoTakesOutPhone()
{
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->theo->Sprite->Play(u"usePhone", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::FaceTheo()
{
    this->player->DummyAutoAnimate = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::ShowPhoto()
{
    this->theo->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.theo.X + 5f, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    System::SharedPtr<Selfie> selfie = System::MakeObject<Selfie>(Monocle::Entity::SceneAs<System::SharedPtr<Celeste::Level> >());
    Celeste::CutsceneEntity::get_Scene()->Add(selfie);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return selfie.OpenRoutine ("selfieGondola");
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return selfie.WaitForInput ();
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS04_Gondola::Update()
{
    Celeste::CutsceneEntity::Update();
    if (this->anxietyRumble > 0.f)
    {
        Input::RumbleSpecific(this->anxietyRumble, 0.1f);
    }
    if (Celeste::CutsceneEntity::get_Scene()->OnInterval(0.05f))
    {
        this->anxietyStutter = Calc::NextFloat(Calc::Random, 0.1f);
    }
    Distort::set_AnxietyOrigin(Microsoft::Xna::Framework::Vector2(0.5f, 0.5f));
    Distort::set_Anxiety(this->anxiety * 0.2f + this->anxietyStutter * this->anxiety);
    if (this->moveLoopSfx != nullptr && this->gondola != nullptr)
    {
        this->moveLoopSfx->Position = this->gondola->Position;
    }
    if (this->haltLoopSfx != nullptr && this->gondola != nullptr)
    {
        this->haltLoopSfx->Position = this->gondola->Position;
    }
    if (this->gondolaState == Celeste::CS04_Gondola::GondolaStates::MovingToCenter)
    {
        this->MoveGondolaTowards(0.5f);
        if (this->gondolaPercent >= 0.5f)
        {
            this->gondolaState = Celeste::CS04_Gondola::GondolaStates::InCenter;
        }
    }
    else if (this->gondolaState == Celeste::CS04_Gondola::GondolaStates::InCenter)
    {
        Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize((this->gondola->get_Destination() - this->gondola->Position)) * this->gondolaSpeed;
        System::SharedPtr<Parallax> parallax = this->loopingCloud;
        parallax->CameraOffset.X = parallax->CameraOffset.X + vector.X * Engine::get_DeltaTime();
        System::SharedPtr<Parallax> parallax2 = this->loopingCloud;
        parallax2->CameraOffset.Y = parallax2->CameraOffset.Y + vector.Y * Engine::get_DeltaTime();
        this->windSnowFg->CameraOffset = this->loopingCloud->CameraOffset;
        this->loopingCloud->LoopY = true;
    }
    else if (this->gondolaState != Celeste::CS04_Gondola::GondolaStates::Stopped)
    {
        if (this->gondolaState == Celeste::CS04_Gondola::GondolaStates::Shaking)
        {
            this->Level->Wind->X = -400.f;
            if (this->shakeTimer <= 0.f && (this->gondola->Rotation == 0.f || this->gondola->Rotation < -0.25f))
            {
                this->shakeTimer = 1.f;
                this->gondola->RotationSpeed = 0.5f;
            }
            this->shakeTimer -= Engine::get_DeltaTime();
        }
        else if (this->gondolaState == Celeste::CS04_Gondola::GondolaStates::MovingToEnd)
        {
            this->MoveGondolaTowards(1.f);
            if (this->gondolaPercent >= 1.f)
            {
                this->gondolaState = Celeste::CS04_Gondola::GondolaStates::Stopped;
            }
        }
    }
    if (this->loopingCloud != nullptr && !this->loopingCloud->LoopY && this->Level->Camera->Bottom < this->LoopCloudsAt)
    {
        this->loopingCloud->LoopY = true;
    }
    if (this->AutoSnapCharacters)
    {
        this->theo->Position = this->gondola->GetRotatedFloorPositionAt(this->theoXOffset, 52.f);
        this->player->Position = this->gondola->GetRotatedFloorPositionAt(this->playerXOffset, 52.f);
        if (this->evil != nullptr)
        {
            this->evil->Position = this->gondola->GetRotatedFloorPositionAt(-24.f, 20.f);
        }
    }
}

void CS04_Gondola::MoveGondolaTowards(float percent)
{
    float num = (this->gondola->get_Start() - this->gondola->get_Destination()).Length();
    this->gondolaSpeed = Calc::Approach(this->gondolaSpeed, 64.f, 120.f * Engine::get_DeltaTime());
    this->gondolaPercent = Calc::Approach(this->gondolaPercent, percent, this->gondolaSpeed / num * Engine::get_DeltaTime());
    this->gondola->Position = Calc::Floor((this->gondola->get_Start() + (this->gondola->get_Destination() - this->gondola->get_Start()) * this->gondolaPercent));
    this->Level->Camera->Position = this->gondola->Position + Microsoft::Xna::Framework::Vector2(-160.f, -120.f);
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::PanCamera(Microsoft::Xna::Framework::Vector2 to, float duration, Monocle::Ease::Easer ease /* = nullptr*/)
{
    if (ease == nullptr)
    {
        ease = Ease::CubeInOut;
    }
    Microsoft::Xna::Framework::Vector2 from = this->Level->Camera->Position;
    for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime() / duration)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        this->Level->Camera->Position = from + (to - from) * ease(System::Math::Min(t, 1.f));
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::MovePlayerOnGondola(float x)
{
    this->player->Sprite->Play(u"walk", false, false);
    this->player->Facing = (Facings)System::Math::Sign(x - this->playerXOffset);
    while (this->playerXOffset != x)
    {
        this->playerXOffset = Calc::Approach(this->playerXOffset, x, 48.f * Engine::get_DeltaTime());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Gondola::MoveTheoOnGondola(float x, bool changeFacing /* = true*/)
{
    this->theo->Sprite->Play(u"walk", false, false);
    if (changeFacing)
    {
        this->theo->Sprite->Scale.X = (float)System::Math::Sign(x - this->theoXOffset);
    }
    while (this->theoXOffset != x)
    {
        this->theoXOffset = Calc::Approach(this->theoXOffset, x, 48.f * Engine::get_DeltaTime());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->theo->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS04_Gondola::BurstTentacles(int32_t layer, float dist, float from /* = 200.f*/)
{
    Microsoft::Xna::Framework::Vector2 value = this->Level->Camera->Position + Microsoft::Xna::Framework::Vector2(160.f, 90.f);
    System::SharedPtr<ReflectionTentacles> reflectionTentacles = System::MakeObject<ReflectionTentacles>();
    reflectionTentacles->Create(0.f, 0, layer, [&]{ Microsoft::Xna::Framework::Vector2 init_0[] = {value + Microsoft::Xna::Framework::Vector2(-from, 0.f), value + Microsoft::Xna::Framework::Vector2(-800.f, 0.f)}; auto list_0 = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>(); list_0->AddInitializer(2, init_0); return list_0; }());
    reflectionTentacles->SnapTentacles();
    reflectionTentacles->Nodes->idx_set(0, value + Microsoft::Xna::Framework::Vector2(-dist, 0.f));
    System::SharedPtr<ReflectionTentacles> reflectionTentacles2 = System::MakeObject<ReflectionTentacles>();
    reflectionTentacles2->Create(0.f, 0, layer, [&]{ Microsoft::Xna::Framework::Vector2 init_1[] = {value + Microsoft::Xna::Framework::Vector2(from, 0.f), value + Microsoft::Xna::Framework::Vector2(800.f, 0.f)}; auto list_1 = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>(); list_1->AddInitializer(2, init_1); return list_1; }());
    reflectionTentacles2->SnapTentacles();
    reflectionTentacles2->Nodes->idx_set(0, value + Microsoft::Xna::Framework::Vector2(dist, 0.f));
    this->tentacles->Add(reflectionTentacles);
    this->tentacles->Add(reflectionTentacles2);
    this->Level->Add(reflectionTentacles);
    this->Level->Add(reflectionTentacles2);
}

CS04_Gondola::~CS04_Gondola()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS04_Gondola::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS04_Gondola::theo", this->theo);
    result.Add("Celeste::CS04_Gondola::gondola", this->gondola);
    result.Add("Celeste::CS04_Gondola::player", this->player);
    result.Add("Celeste::CS04_Gondola::evil", this->evil);
    result.Add("Celeste::CS04_Gondola::loopingCloud", this->loopingCloud);
    result.Add("Celeste::CS04_Gondola::bottomCloud", this->bottomCloud);
    result.Add("Celeste::CS04_Gondola::windSnowFg", this->windSnowFg);
    result.Add("Celeste::CS04_Gondola::tentacles", this->tentacles);
    result.Add("Celeste::CS04_Gondola::moveLoopSfx", this->moveLoopSfx);
    result.Add("Celeste::CS04_Gondola::haltLoopSfx", this->haltLoopSfx);
    result.Add("Celeste::CS04_Gondola::rumbler", this->rumbler);
    result.Add("Celeste::CS04_Gondola::gondolaState", this->gondolaState);
}
#endif

} // namespace Celeste
