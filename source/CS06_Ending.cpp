#include "CS06_Ending.h"

#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>

#include "SpotlightWipe.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "NPC06_Theo_Ending.h"
#include "NPC.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Alarm.h"
#include "Level.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "BadelineDummy.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2993504103u, ::Celeste::CS06_Ending, ThisTypeBaseTypesInfo);

CS06_Ending::CS06_Ending(System::SharedPtr<Player> player, System::SharedPtr<NPC> granny)
    : CutsceneEntity(false, true)
{
    this->player = player;
    this->granny = granny;
}

void CS06_Ending::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    level->RegisterAreaComplete();
    this->theo = Celeste::CutsceneEntity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<NPC06_Theo_Ending> >();
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Ending::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->player->Dashes = 1;
    level->Session->Inventory->Dashes = 1;
    level->Add(this->badeline = System::MakeObject<BadelineDummy>(this->player->get_Center()));
    this->badeline->Appear(level, true);
    this->badeline->FloatSpeed = 80.f;
    this->badeline->Sprite->Scale.X = -1.f;
    Audio::Play(u"event:/char/badeline/maddy_split", this->player->get_Center());
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.badeline.FloatTo (this.player.Position + new Vector2 (24f, -20f), new int? (-1), false, false, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return level.ZoomTo (new Vector2 (160f, 120f), 2f, 1f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("ch6_ending", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.GrannyEnter),
    	new Func<IEnumerator> (this.TheoEnter),
    	new Func<IEnumerator> (this.MaddyTurnsRight),
    	new Func<IEnumerator> (this.BadelineTurnsRight),
    	new Func<IEnumerator> (this.BadelineTurnsLeft),
    	new Func<IEnumerator> (this.WaitAbit),
    	new Func<IEnumerator> (this.TurnToLeft),
    	new Func<IEnumerator> (this.TheoRaiseFist),
    	new Func<IEnumerator> (this.TheoStopTired)
    });
    
    Audio::Play(u"event:/char/madeline/backpack_drop", this->player->Position);
    this->player->DummyAutoAnimate = false;
    this->player->Sprite->Play(u"bagdown", false, false);
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Ending::GrannyEnter()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->badeline->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->granny->Visible = true;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->badeline->FloatTo(Microsoft::Xna::Framework::Vector2(this->badeline->get_X() - 10.f, this->badeline->get_Y()), System::Nullable<int32_t>(1), false, false, false), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.granny.MoveTo (this.player.Position + new Vector2 (40f, 0f), false, null, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Ending::TheoEnter()
{
    this->player->Facing = Celeste::Facings::Left;
    this->badeline->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return CutsceneEntity.CameraTo (new Vector2 (this.Level.Camera.X - 40f, this.Level.Camera.Y), 1f, null, 0f);
    
    this->theo->Visible = true;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(CutsceneEntity::CameraTo(Microsoft::Xna::Framework::Vector2(this->Level->Camera->X + 40.f, this->Level->Camera->Y), 2.f, static_cast<Ease::Easer>(nullptr), 1.f), true));
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->badeline->FloatTo(Microsoft::Xna::Framework::Vector2(this->badeline->get_X() + 6.f, this->badeline->get_Y() + 4.f), System::Nullable<int32_t>(-1), false, false, false), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.theo.MoveTo (this.player.Position + new Vector2 (-32f, 0f), false, null, false);
    
    this->theo->Sprite->Play(u"tired", false, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Ending::MaddyTurnsRight()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.badeline.FloatTo (this.badeline.Position + new Vector2 (-2f, 10f), new int? (-1), false, false, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Ending::BadelineTurnsRight()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->badeline->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Ending::BadelineTurnsLeft()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->badeline->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Ending::WaitAbit()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Ending::TurnToLeft()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.05f;
    
    this->badeline->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS06_Ending::_anonymous_method_0(System::SharedPtr<CS06_Ending> self)
{
    this->theo->Sprite->Play(u"yoloEnd", false, false);
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Ending::TheoRaiseFist()
{
    this->theo->Sprite->Play(u"yolo", false, false);
    Monocle::Entity::Add(Alarm::Create(Monocle::Alarm::AlarmMode::Oneshot, static_cast<System::Action<>>(std::bind(&CS06_Ending::_anonymous_method_0, this, System::MakeSharedPtr(this))), 0.8f, true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Ending::TheoStopTired()
{
    this->theo->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS06_Ending::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    level->CompleteArea(true, false, false);
    SpotlightWipe::FocusPoint += Microsoft::Xna::Framework::Vector2(0.f, -20.f);
}

CS06_Ending::~CS06_Ending()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS06_Ending::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS06_Ending::player", this->player);
    result.Add("Celeste::CS06_Ending::badeline", this->badeline);
    result.Add("Celeste::CS06_Ending::granny", this->granny);
    result.Add("Celeste::CS06_Ending::theo", this->theo);
}
#endif

} // namespace Celeste
