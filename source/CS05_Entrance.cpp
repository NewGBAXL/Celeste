#include "CS05_Entrance.h"

#include <system/collections/ienumerator_ng.h>
#include <cstdint>

#include "SpotlightWipe.h"
#include "Player.h"
#include "NPC.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "Facings.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1076990007u, ::Celeste::CS05_Entrance, ThisTypeBaseTypesInfo);

const System::String CS05_Entrance::Flag = u"entrance";

CS05_Entrance::CS05_Entrance(System::SharedPtr<NPC> theo) : CutsceneEntity(true, false)
{
    this->theo = theo;
}

void CS05_Entrance::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS05_Entrance::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player = level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    this->player->set_X(this->theo->get_X() - 32.f);
    this->playerMoveTo = Microsoft::Xna::Framework::Vector2(this->theo->get_X() - 32.f, this->player->get_Y());
    this->player->Facing = Celeste::Facings::Left;
    SpotlightWipe::FocusPoint = this->theo->get_TopCenter() - Microsoft::Xna::Framework::Vector2::get_UnitX() * 16.f - level->Camera->Position;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.theo.MoveTo (new Vector2 (this.theo.X + 48f, this.theo.Y), false, null, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("ch5_entrance", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.MaddyTurnsRight),
    	new Func<IEnumerator> (this.TheoTurns),
    	new Func<IEnumerator> (this.TheoLeaves)
    });
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS05_Entrance::MaddyTurnsRight()
{
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS05_Entrance::TheoTurns()
{
    System::SharedPtr<Sprite> sprite = this->theo->Sprite;
    sprite->Scale.X = sprite->Scale.X * -1.f;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS05_Entrance::TheoLeaves()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.theo.MoveTo (new Vector2 ((float)(this.Level.Bounds.Right + 32), this.theo.Y), false, null, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS05_Entrance::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    if (this->player != nullptr)
    {
        this->player->StateMachine->Locked = false;
        this->player->StateMachine->set_State(0);
        this->player->ForceCameraUpdate = false;
        this->player->Position = this->playerMoveTo;
        this->player->Facing = Celeste::Facings::Right;
    }
    Celeste::CutsceneEntity::get_Scene()->Remove(this->theo);
    level->Session->SetFlag(u"entrance", true);
}

CS05_Entrance::~CS05_Entrance()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS05_Entrance::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS05_Entrance::theo", this->theo);
    result.Add("Celeste::CS05_Entrance::player", this->player);
    result.Add("Celeste::CS05_Entrance::playerMoveTo", this->playerMoveTo);
}
#endif

} // namespace Celeste
