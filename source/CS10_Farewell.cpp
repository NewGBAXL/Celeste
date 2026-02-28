#include "CS10_Farewell.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "ScreenWipe.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "NPC.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "Input.h"
#include "GrannyLaughSfx.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "FMOD/RESULT.h"
#include "FadeWipe.h"
#include "Facings.h"
#include "DisperseImage.h"
#include "Audio.h"
#include "Achievements.h"
#include "Achievement.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1322449219u, ::Celeste::CS10_Farewell, ThisTypeBaseTypesInfo);

CS10_Farewell::CS10_Farewell(System::SharedPtr<Player> player) : CutsceneEntity(false, false), fade(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->player = player;
    Celeste::CutsceneEntity::set_Depth(-1000000);
}

void CS10_Farewell::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    System::SharedPtr<Celeste::Level> level = System::AsCast<Celeste::Level>(scene);
    level->TimerStopped = true;
    level->TimerHidden = true;
    level->SaveQuitDisabled = true;
    level->SnapColorGrade(u"none");
    this->snapshot = Audio::CreateSnapshot(u"snapshot:/game_10_granny_clouds_dialogue", true);
}

void CS10_Farewell::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

void CS10_Farewell::_anonymous_method_0(System::SharedPtr<CS10_Farewell> self, System::String anim)
{
    int32_t currentAnimationFrame = this->granny->Sprite->get_CurrentAnimationFrame();
    if (anim == u"walk" && currentAnimationFrame == 2)
    {
        float volume = Calc::ClampedMap((this->player->Position - this->granny->Position).Length(), 64.f, 128.f, 1.f, 0.f);
        Audio::Play(u"event:/new_content/char/granny/cane_tap_ending", this->granny->Position)->setVolume(volume);
    }
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Farewell::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->Dashes = 1;
    this->player->StateMachine->set_State(11);
    this->player->Sprite->Play(u"idle", false, false);
    this->player->Visible = false;
    Audio::SetMusic(u"event:/new_content/music/lvl10/granny_farewell", true, true);
    System::SharedPtr<FadeWipe> fadeWipe = System::MakeObject<FadeWipe>(this->Level, true, static_cast<System::Action<>>(nullptr));
    fadeWipe->Duration = 2.f;
    ScreenWipe::WipeColor = Microsoft::Xna::Framework::Color::get_White();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return fadeWipe.Duration;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.5f;
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Level->ZoomTo(Microsoft::Xna::Framework::Vector2(160.f, 125.f), 2.f, 5.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Audio::Play(u"event:/new_content/char/madeline/screenentry_gran");
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    Microsoft::Xna::Framework::Vector2 position = this->player->Position;
    this->player->Position = Microsoft::Xna::Framework::Vector2(this->player->get_X(), (float)(level->get_Bounds().get_Bottom() + 8));
    this->player->Speed.Y = -160.f;
    this->player->Visible = true;
    this->player->DummyGravity = false;
    this->player->MuffleLanding = true;
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
    while (!this->player->OnGround(1) || this->player->Speed.Y < 0.f)
    {
        float y = this->player->Speed.Y;
        System::SharedPtr<Player> player = this->player;
        player->Speed.Y = player->Speed.Y + Engine::get_DeltaTime() * 900.f * 0.2f;
        if (y < 0.f && this->player->Speed.Y >= 0.f)
        {
            this->player->Speed.Y = 0.f;
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.2f;
            
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Short);
    Audio::Play(u"event:/new_content/char/madeline/screenentry_gran_landing", this->player->Position);
    this->granny = System::MakeObject<NPC>(this->player->Position + Microsoft::Xna::Framework::Vector2(164.f, 0.f));
    this->granny->IdleAnim = u"idle";
    this->granny->MoveAnim = u"walk";
    this->granny->Maxspeed = 15.f;
    this->granny->Add(this->granny->Sprite = GFX::SpriteBank->Create(u"granny"));
    System::SharedPtr<GrannyLaughSfx> grannyLaughSfx = System::MakeObject<GrannyLaughSfx>(this->granny->Sprite);
    grannyLaughSfx->FirstPlay = false;
    this->granny->Add(grannyLaughSfx);
    this->granny->Sprite->OnFrameChange = std::bind(&CS10_Farewell::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Celeste::CutsceneEntity::get_Scene()->Add(this->granny);
    this->grannyWalk = System::MakeObject<Coroutine>(this->granny->MoveTo(this->player->Position + Microsoft::Xna::Framework::Vector2(32.f, 0.f), false, nullptr, false), true);
    Monocle::Entity::Add(this->grannyWalk);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.6f;
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.player.X + 4, false, 0.4f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH9_FAREWELL", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.Laugh),
    	new Func<IEnumerator> (this.StopLaughing),
    	new Func<IEnumerator> (this.StepForward),
    	new Func<IEnumerator> (this.GrannyDisappear),
    	new Func<IEnumerator> (this.FadeToWhite),
    	new Func<IEnumerator> (this.WaitForGranny)
    });
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    while (this->fade < 1.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Farewell::WaitForGranny()
{
    while (this->grannyWalk != nullptr && !this->grannyWalk->get_Finished())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Farewell::Laugh()
{
    this->granny->Sprite->Play(u"laugh", false, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Farewell::StopLaughing()
{
    this->granny->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Farewell::StepForward()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.player.X + 8, false, 0.4f, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Farewell::GrannyDisappear()
{
    Audio::SetMusicParam(u"end", 1.f);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->player->DummyWalkToExact((int32_t)this->player->get_X() + 8, false, 0.4f, false), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->dissipate = Audio::Play(u"event:/new_content/char/granny/dissipate", this->granny->Position);
    System::SharedPtr<MTexture> frame = this->granny->Sprite->GetFrame(this->granny->Sprite->get_CurrentAnimationID(), this->granny->Sprite->get_CurrentAnimationFrame());
    this->Level->Add(System::MakeObject<DisperseImage>(this->granny->Position, Microsoft::Xna::Framework::Vector2(1.f, -0.1f), this->granny->Sprite->Origin, this->granny->Sprite->Scale, frame));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    this->granny->Visible = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 3.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Farewell::FadeToWhite()
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->DoFadeToWhite(), true));
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Farewell::DoFadeToWhite()
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Level->ZoomBack(8.f), true));
    while (this->fade < 1.f)
    {
        this->fade = Calc::Approach(this->fade, 1.f, Engine::get_DeltaTime() / 8.f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS10_Farewell::_anonymous_method_1(System::SharedPtr<CS10_Farewell> self)
{
    Achievements::Register(Celeste::Achievement::FAREWELL);
    this->Level->TeleportTo(this->player, u"end-cinematic", Celeste::Player::IntroTypes::Transition, nullptr);
}

void CS10_Farewell::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->Dispose();
    if (this->WasSkipped)
    {
        Audio::Stop(this->dissipate, true);
    }
    this->Level->OnEndOfFrame.connect(std::bind(&CS10_Farewell::_anonymous_method_1, this, System::MakeSharedPtr(this)));
}

void CS10_Farewell::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::SceneEnd(scene);
    this->Dispose();
}

void CS10_Farewell::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Removed(scene);
    this->Dispose();
}

void CS10_Farewell::Dispose()
{
    Audio::ReleaseSnapshot(this->snapshot);
    this->snapshot.reset();
}

void CS10_Farewell::Render()
{
    if (this->fade > 0.f)
    {
        Draw::Rect(this->Level->Camera->X - 1.f, this->Level->Camera->Y - 1.f, 322.f, 182.f, Microsoft::Xna::Framework::Color::get_White() * this->fade);
    }
}

CS10_Farewell::~CS10_Farewell()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS10_Farewell::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS10_Farewell::player", this->player);
    result.Add("Celeste::CS10_Farewell::granny", this->granny);
    result.Add("Celeste::CS10_Farewell::grannyWalk", this->grannyWalk);
    result.Add("Celeste::CS10_Farewell::snapshot", this->snapshot);
    result.Add("Celeste::CS10_Farewell::dissipate", this->dissipate);
}
#endif

} // namespace Celeste
