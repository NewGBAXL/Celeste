#include "CS00_Ending.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/default.h>
#include <system/collections/ienumerator_ng.h>

#include "SpeedrunTimerDisplay.h"
#include "Snow.h"
#include "PrologueEndingText.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MInput.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "Input.h"
#include "HiresSnow.h"
#include "FMOD/Studio/EventInstance.h"
#include "FMOD/RESULT.h"
#include "Facings.h"
#include "Dust.h"
#include "Bridge.h"
#include "BirdNPC.h"
#include "Audio.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1667847397u, ::Celeste::CS00_Ending::EndingCutsceneDelay, ThisTypeBaseTypesInfo);

CS00_Ending::EndingCutsceneDelay::EndingCutsceneDelay()
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Routine(), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS00_Ending::EndingCutsceneDelay::Routine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 3f;
    
    (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->CompleteArea(false, false, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

CS00_Ending::EndingCutsceneDelay::~EndingCutsceneDelay()
{
}


RTTI_INFO_IMPL_HASH(3758298349u, ::Celeste::CS00_Ending, ThisTypeBaseTypesInfo);

CS00_Ending::CS00_Ending(System::SharedPtr<Player> player, System::SharedPtr<BirdNPC> bird, System::SharedPtr<Bridge> bridge)
    : CutsceneEntity(false, true), keyOffed(false)
{
    this->player = player;
    this->bird = bird;
    this->bridge = bridge;
}

void CS00_Ending::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS00_Ending::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    while (Engine::TimeRate > 0.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        if (Engine::TimeRate < 0.5f && this->bridge != nullptr)
        {
            this->bridge->StopCollapseLoop();
        }
        level->StopShake();
        MInput::get_GamePads()[Input::get_Gamepad()]->StopRumble();
        Engine::TimeRate -= Engine::get_RawDeltaTime() * 2.f;
    }
    Engine::TimeRate = 0.f;
    this->player->StateMachine->set_State(11);
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.WaitFor (1f);
    
    System::SharedPtr<EventInstance> instance = Audio::Play(u"event:/game/general/bird_in", this->bird->Position);
    this->bird->Facing = Celeste::Facings::Left;
    this->bird->Sprite->Play(u"fall", false, false);
    float percent = 0.f;
    Microsoft::Xna::Framework::Vector2 from = this->bird->Position;
    Microsoft::Xna::Framework::Vector2 to = this->bird->StartPosition;
    while (percent < 1.f)
    {
        this->bird->Position = from + (to - from) * Ease::QuadOut(percent);
        Audio::Position(instance, this->bird->Position);
        if (percent > 0.5f)
        {
            this->bird->Sprite->Play(u"fly", false, false);
        }
        percent += Engine::get_RawDeltaTime() * 0.5f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->bird->Position = to;
    instance.reset();
    from = System::Default<Microsoft::Xna::Framework::Vector2>();
    to = System::Default<Microsoft::Xna::Framework::Vector2>();
    Audio::Play(u"event:/game/general/bird_land_dirt", this->bird->Position);
    Dust::Burst(this->bird->Position, -1.5707964f, 12, nullptr);
    this->bird->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.WaitFor (0.5f);
    
    this->bird->Sprite->Play(u"peck", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.WaitFor (1.1f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.bird.ShowTutorial (new BirdTutorialGui (this.bird, new Vector2 (0f, -16f), Dialog.Clean ("tutorial_dash", null), new object[] {
    	new Vector2 (1f, -1f),
    	"+",
    	BirdTutorialGui.ButtonPrompt.Dash
    }), true);
    
    for (; ; )
    {
        Microsoft::Xna::Framework::Vector2 aimVector = Input::GetAimVector(Celeste::Facings::Right);
        if (aimVector.X > 0.f && aimVector.Y < 0.f && Input::Dash->get_Pressed())
        {
            break;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->StateMachine->set_State(16);
    this->player->Dashes = 0;
    level->Session->Inventory->Dashes = 1;
    Engine::TimeRate = 1.f;
    this->keyOffed = true;
    Audio::get_CurrentMusicEventInstance()->triggerCue();
    this->bird->Add(System::MakeObject<Coroutine>(this->bird->HideTutorial(), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->bird->Add(System::MakeObject<Coroutine>(this->bird->StartleAndFlyAway(), true));
    while (!this->player->get_Dead() && !this->player->OnGround(1))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    Audio::SetMusic(u"event:/music/lvl0/title_ping", true, true);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    this->endingText = System::MakeObject<PrologueEndingText>(false);
    Celeste::CutsceneEntity::get_Scene()->Add(this->endingText);
    System::SharedPtr<Snow> bgSnow = level->Background->Get<System::SharedPtr<Snow> >();
    System::SharedPtr<Snow> fgSnow = level->Foreground->Get<System::SharedPtr<Snow> >();
    level->Add(level->HiresSnow = System::MakeObject<HiresSnow>(0.45f));
    level->HiresSnow->Alpha = 0.f;
    float ease = 0.f;
    while (ease < 1.f)
    {
        ease += Engine::get_DeltaTime() * 0.25f;
        float num = Ease::CubeInOut(ease);
        if (fgSnow != nullptr)
        {
            fgSnow->Alpha -= Engine::get_DeltaTime() * 0.5f;
        }
        if (bgSnow != nullptr)
        {
            bgSnow->Alpha -= Engine::get_DeltaTime() * 0.5f;
        }
        level->HiresSnow->Alpha = Calc::Approach(level->HiresSnow->Alpha, 1.f, Engine::get_DeltaTime() * 0.5f);
        this->endingText->Position = Microsoft::Xna::Framework::Vector2(960.f, 540.f - 1080.f * (1.f - num));
        level->Camera->Y = (float)level->get_Bounds().get_Top() - 3900.f * num;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS00_Ending::WaitFor(float time)
{
    for (float t = 0.f; t < time; t += Engine::get_RawDeltaTime())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS00_Ending::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    if (this->WasSkipped)
    {
        if (this->bird != nullptr)
        {
            this->bird->Visible = false;
        }
        if (this->player != nullptr)
        {
            this->player->Position = Microsoft::Xna::Framework::Vector2(2120.f, 40.f);
            this->player->StateMachine->set_State(11);
            this->player->DummyAutoAnimate = false;
            this->player->Sprite->Play(u"tired", false, false);
            this->player->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
        }
        if (!this->keyOffed)
        {
            Audio::get_CurrentMusicEventInstance()->triggerCue();
        }
        if (level->HiresSnow == nullptr)
        {
            level->Add(level->HiresSnow = System::MakeObject<HiresSnow>(0.45f));
        }
        level->HiresSnow->Alpha = 1.f;
        System::SharedPtr<Snow> snow = level->Background->Get<System::SharedPtr<Snow> >();
        if (snow != nullptr)
        {
            snow->Alpha = 0.f;
        }
        System::SharedPtr<Snow> snow2 = level->Foreground->Get<System::SharedPtr<Snow> >();
        if (snow2 != nullptr)
        {
            snow2->Alpha = 0.f;
        }
        if (this->endingText != nullptr)
        {
            level->Remove(this->endingText);
        }
        level->Add(this->endingText = System::MakeObject<PrologueEndingText>(true));
        this->endingText->Position = Microsoft::Xna::Framework::Vector2(960.f, 540.f);
        level->Camera->Y = (float)(level->get_Bounds().get_Top() - 3900);
    }
    Engine::TimeRate = 1.f;
    level->PauseLock = true;
    level->get_Entities()->FindFirst<System::SharedPtr<SpeedrunTimerDisplay> >()->CompleteTimer = 10.f;
    level->Add(System::MakeObject<CS00_Ending::EndingCutsceneDelay>());
}

CS00_Ending::~CS00_Ending()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS00_Ending::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS00_Ending::player", this->player);
    result.Add("Celeste::CS00_Ending::bird", this->bird);
    result.Add("Celeste::CS00_Ending::bridge", this->bridge);
    result.Add("Celeste::CS00_Ending::endingText", this->endingText);
}
#endif

} // namespace Celeste
