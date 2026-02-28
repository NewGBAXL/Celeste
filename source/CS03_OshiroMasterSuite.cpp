#include "CS03_OshiroMasterSuite.h"

#include <system/collections/ienumerator_ng.h>

#include "TalkComponent.h"
#include "SoundSource.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "ResortMirror.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "NPC.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "DashBlock.h"
#include "BadelineDummy.h"
#include "Audio.h"
#include "AreaMode.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(442802993u, ::Celeste::CS03_OshiroMasterSuite, ThisTypeBaseTypesInfo);

const System::String CS03_OshiroMasterSuite::Flag = u"oshiro_resort_suite";

CS03_OshiroMasterSuite::CS03_OshiroMasterSuite(System::SharedPtr<NPC> oshiro) : CutsceneEntity(true, false)
{
    this->oshiro = oshiro;
}

void CS03_OshiroMasterSuite::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    this->mirror = Celeste::CutsceneEntity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<ResortMirror> >();
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroMasterSuite::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    for (; ; )
    {
        this->player = Celeste::CutsceneEntity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (this->player != nullptr)
        {
            break;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Audio::SetMusic(nullptr, true, true);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->player->DummyWalkTo(this->oshiro->get_X() + 32.f, false, 1.f, false), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    Audio::SetMusic(u"event:/music/lvl3/oshiro_theme", true, true);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH3_OSHIRO_SUITE", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.SuiteShadowAppear),
    	new Func<IEnumerator> (this.SuiteShadowDisrupt),
    	new Func<IEnumerator> (this.SuiteShadowCeiling),
    	new Func<IEnumerator> (this.Wander),
    	new Func<IEnumerator> (this.Console),
    	new Func<IEnumerator> (this.JumpBack),
    	new Func<IEnumerator> (this.Collapse),
    	new Func<IEnumerator> (this.AwkwardPause)
    });
    
    this->evil->Add(System::MakeObject<SoundSource>(Microsoft::Xna::Framework::Vector2::get_Zero(), u"event:/game/03_resort/suite_bad_exittop"));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.evil.FloatTo (new Vector2 (this.evil.X, (float)(level.Bounds.Top - 32)), null, true, false, false);
    
    Celeste::CutsceneEntity::get_Scene()->Remove(this->evil);
    while (level->Lighting->Alpha != level->BaseLightingAlpha)
    {
        level->Lighting->Alpha = Calc::Approach(level->Lighting->Alpha, level->BaseLightingAlpha, Engine::get_DeltaTime() * 0.5f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroMasterSuite::Wander()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.oshiro.X + 48, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.oshiro.X - 32, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->oshiro->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->player->DummyAutoAnimate = false;
    this->player->Sprite->Play(u"lookUp", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->player->DummyAutoAnimate = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.oshiro.X - 24, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    System::SharedPtr<Celeste::Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Celeste::Level> >();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return level.ZoomTo (new Vector2 (190f, 110f), 2f, 0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroMasterSuite::AwkwardPause()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroMasterSuite::SuiteShadowAppear()
{
    if (this->mirror == nullptr)
    {
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
    }
    this->mirror->EvilAppear();
    this->SetMusic();
    Audio::Play(u"event:/game/03_resort/suite_bad_intro", this->mirror->Position);
    Microsoft::Xna::Framework::Vector2 from = this->Level->ZoomFocusPoint;
    Microsoft::Xna::Framework::Vector2 to(216.f, 110.f);
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 2.f)
    {
        this->Level->ZoomFocusPoint = from + (to - from) * Ease::SineInOut(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroMasterSuite::SuiteShadowDisrupt()
{
    if (this->mirror == nullptr)
    {
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
    }
    Audio::Play(u"event:/game/03_resort/suite_bad_mirrorbreak", this->mirror->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.mirror.SmashRoutine ();
    
    this->evil = System::MakeObject<BadelineDummy>(this->mirror->Position + Microsoft::Xna::Framework::Vector2(0.f, -8.f));
    Celeste::CutsceneEntity::get_Scene()->Add(this->evil);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.2f;
    
    this->oshiro->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.evil.FloatTo (this.oshiro.Position + new Vector2 (32f, -24f), null, true, false, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroMasterSuite::Collapse()
{
    this->oshiro->Sprite->Play(u"fall", false, false);
    Audio::Play(u"event:/char/oshiro/chat_collapse", this->oshiro->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroMasterSuite::Console()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.oshiro.X - 16, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroMasterSuite::JumpBack()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.oshiro.X - 24, true, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroMasterSuite::SuiteShadowCeiling()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return base.SceneAs<Level> ().ZoomBack (0.5f);
    
    this->evil->Add(System::MakeObject<SoundSource>(Microsoft::Xna::Framework::Vector2::get_Zero(), u"event:/game/03_resort/suite_bad_movestageleft"));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.evil.FloatTo (new Vector2 ((float)(this.Level.Bounds.Left + 96), this.evil.Y - 16f), new int? (1), true, false, false);
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->evil->Add(System::MakeObject<SoundSource>(Microsoft::Xna::Framework::Vector2::get_Zero(), u"event:/game/03_resort/suite_bad_ceilingbreak"));
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Long);
    this->Level->DirectionalShake(-Microsoft::Xna::Framework::Vector2::get_UnitY(), 0.3f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.evil.SmashBlock (this.evil.Position + new Vector2 (0f, -32f));
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS03_OshiroMasterSuite::SetMusic()
{
    if (static_cast<AreaMode>(this->Level->Session->Area->Mode) == Celeste::AreaMode::Normal)
    {
        this->Level->Session->Audio->Music->Event = u"event:/music/lvl2/evil_madeline";
        this->Level->Session->Audio->Apply(false);
    }
}

void CS03_OshiroMasterSuite::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    if (this->WasSkipped)
    {
        if (this->evil != nullptr)
        {
            Celeste::CutsceneEntity::get_Scene()->Remove(this->evil);
        }
        if (this->mirror != nullptr)
        {
            this->mirror->Broken();
        }
        System::SharedPtr<DashBlock> dashBlock = Celeste::CutsceneEntity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<DashBlock> >();
        if (dashBlock != nullptr)
        {
            dashBlock->RemoveAndFlagAsGone();
        }
        this->oshiro->Sprite->Play(u"idle_ground", false, false);
    }
    this->oshiro->Talker->Enabled = true;
    if (this->player != nullptr)
    {
        this->player->StateMachine->Locked = false;
        this->player->StateMachine->set_State(0);
    }
    level->Lighting->Alpha = level->BaseLightingAlpha;
    level->Session->SetFlag(u"oshiro_resort_suite", true);
    this->SetMusic();
}

CS03_OshiroMasterSuite::~CS03_OshiroMasterSuite()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS03_OshiroMasterSuite::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS03_OshiroMasterSuite::player", this->player);
    result.Add("Celeste::CS03_OshiroMasterSuite::oshiro", this->oshiro);
    result.Add("Celeste::CS03_OshiroMasterSuite::evil", this->evil);
    result.Add("Celeste::CS03_OshiroMasterSuite::mirror", this->mirror);
}
#endif

} // namespace Celeste
