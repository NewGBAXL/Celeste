#include "CS02_BadelineIntro.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/math.h>
#include <system/collections/ienumerator_ng.h>

#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerSprite.h"
#include "PlayerHair.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SineWave.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "Distort.h"
#include "BadelineOldsite.h"
#include "Audio.h"
#include "AreaMode.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1451338804u, ::Celeste::CS02_BadelineIntro, ThisTypeBaseTypesInfo);

const System::String CS02_BadelineIntro::Flag = u"evil_maddy_intro";

CS02_BadelineIntro::CS02_BadelineIntro(System::SharedPtr<BadelineOldsite> badeline) : CutsceneEntity(true, false)
    , anxietyFade(0), anxietyFadeTarget(0), anxietyJitter(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->badeline = badeline;
    this->badelineEndPosition = badeline->Position + Microsoft::Xna::Framework::Vector2(8.f, -24.f);
    Monocle::Entity::Add(this->anxietySine = System::MakeObject<SineWave>(0.3f, 0.f));
    Distort::set_AnxietyOrigin(Microsoft::Xna::Framework::Vector2(0.5f, 0.75f));
}

void CS02_BadelineIntro::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

void CS02_BadelineIntro::Update()
{
    Celeste::CutsceneEntity::Update();
    this->anxietyFade = Calc::Approach(this->anxietyFade, this->anxietyFadeTarget, 2.5f * Engine::get_DeltaTime());
    if (Celeste::CutsceneEntity::get_Scene()->OnInterval(0.1f))
    {
        this->anxietyJitter = Calc::Range(Calc::Random, -0.1f, 0.1f);
    }
    Distort::set_Anxiety(this->anxietyFade * System::Math::Max(0.f, 0.f + this->anxietyJitter + this->anxietySine->get_Value() * 0.3f));
}

System::SharedPtr<System::Collections::IEnumerator> CS02_BadelineIntro::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->anxietyFadeTarget = 1.f;
    for (; ; )
    {
        this->player = level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (this->player != nullptr)
        {
            break;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    while (!this->player->OnGround(1))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    if (static_cast<AreaMode>(level->Session->Area->Mode) == Celeste::AreaMode::Normal)
    {
        Audio::SetMusic(u"event:/music/lvl2/evil_madeline", true, true);
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH2_BADELINE_INTRO", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.TurnAround),
    	new Func<IEnumerator> (this.RevealBadeline),
    	new Func<IEnumerator> (this.StartLaughing),
    	new Func<IEnumerator> (this.StopLaughing)
    });
    
    this->anxietyFadeTarget = 0.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS02_BadelineIntro::TurnAround()
{
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(CutsceneEntity::CameraTo(Microsoft::Xna::Framework::Vector2((float)this->Level->get_Bounds().X, this->Level->Camera->Y), 0.5f, static_cast<Ease::Easer>(nullptr), 0.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomTo (new Vector2 (84f, 135f), 2f, 0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS02_BadelineIntro::RevealBadeline()
{
    Audio::Play(u"event:/game/02_old_site/sequence_badeline_intro", this->badeline->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->Level->Displacement->AddBurst(this->badeline->Position + Microsoft::Xna::Framework::Vector2(0.f, -4.f), 0.8f, 8.f, 48.f, 0.5f, nullptr, nullptr);
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->badeline->Hovering = true;
    this->badeline->Hair->Visible = true;
    this->badeline->Sprite->Play(u"fallSlow", false, false);
    Microsoft::Xna::Framework::Vector2 from = this->badeline->Position;
    Microsoft::Xna::Framework::Vector2 to = this->badelineEndPosition;
    for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime())
    {
        this->badeline->Position = from + (to - from) * Ease::CubeInOut(t);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->Facing = (Facings)System::Math::Sign(this->badeline->get_X() - this->player->get_X());
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS02_BadelineIntro::StartLaughing()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->badeline->Sprite->Play(u"laugh", true, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS02_BadelineIntro::StopLaughing()
{
    this->badeline->Sprite->Play(u"fallSlow", true, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS02_BadelineIntro::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    Audio::SetMusic(nullptr, true, true);
    Distort::set_Anxiety(0.f);
    if (this->player != nullptr)
    {
        this->player->StateMachine->Locked = false;
        this->player->Facing = Celeste::Facings::Left;
        this->player->StateMachine->set_State(0);
        this->player->JustRespawned = true;
    }
    this->badeline->Position = this->badelineEndPosition;
    this->badeline->Visible = true;
    this->badeline->Hair->Visible = true;
    this->badeline->Sprite->Play(u"fallSlow", false, false);
    this->badeline->Hovering = false;
    this->badeline->Add(System::MakeObject<Coroutine>(this->badeline->StartChasingRoutine(level), true));
    level->Session->SetFlag(u"evil_maddy_intro", true);
}

CS02_BadelineIntro::~CS02_BadelineIntro()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS02_BadelineIntro::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS02_BadelineIntro::player", this->player);
    result.Add("Celeste::CS02_BadelineIntro::badeline", this->badeline);
    result.Add("Celeste::CS02_BadelineIntro::badelineEndPosition", this->badelineEndPosition);
    result.Add("Celeste::CS02_BadelineIntro::anxietySine", this->anxietySine);
}
#endif

} // namespace Celeste
