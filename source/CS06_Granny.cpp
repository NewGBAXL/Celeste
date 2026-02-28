#include "CS06_Granny.h"

#include <system/collections/ienumerator_ng.h>

#include "Player.h"
#include "NPC06_Granny.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "Facings.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1700354371u, ::Celeste::CS06_Granny, ThisTypeBaseTypesInfo);

const System::String CS06_Granny::FlagPrefix = u"granny_";

CS06_Granny::CS06_Granny(System::SharedPtr<NPC06_Granny> granny, System::SharedPtr<Player> player, int32_t index)
    : CutsceneEntity(true, false), startX(0), index(0), firstLaugh(false)
{
    this->granny = granny;
    this->player = player;
    this->index = index;
}

void CS06_Granny::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Granny::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    this->player->ForceCameraUpdate = true;
    if (this->index == 0)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.player.DummyWalkTo (this.granny.X - 40f, false, 1f, false);
        
        this->startX = this->player->get_X();
        this->player->Facing = Celeste::Facings::Right;
        this->firstLaugh = true;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("ch6_oldlady", new Func<IEnumerator>[] {
        	new Func<IEnumerator> (this.ZoomIn),
        	new Func<IEnumerator> (this.Laughs),
        	new Func<IEnumerator> (this.StopLaughing),
        	new Func<IEnumerator> (this.MaddyWalksRight),
        	new Func<IEnumerator> (this.MaddyWalksLeft),
        	new Func<IEnumerator> (this.WaitABit),
        	new Func<IEnumerator> (this.MaddyTurnsRight)
        });
        
    }
    else if (this->index == 1)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.ZoomIn ();
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.player.DummyWalkTo (this.granny.X - 20f, false, 1f, false);
        
        this->player->Facing = Celeste::Facings::Right;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("ch6_oldlady_b", new Func<IEnumerator>[0]);
        
    }
    else if (this->index == 2)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.ZoomIn ();
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.player.DummyWalkTo (this.granny.X - 20f, false, 1f, false);
        
        this->player->Facing = Celeste::Facings::Right;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("ch6_oldlady_c", new Func<IEnumerator>[0]);
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Granny::ZoomIn()
{
    Microsoft::Xna::Framework::Vector2 screenSpaceFocusPoint = Microsoft::Xna::Framework::Vector2::Lerp(this->granny->Position, this->player->Position, 0.5f) - this->Level->Camera->Position + Microsoft::Xna::Framework::Vector2(0.f, -20.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomTo (screenSpaceFocusPoint, 2f, 0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Granny::Laughs()
{
    if (this->firstLaugh)
    {
        this->firstLaugh = false;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.5f;
        
    }
    this->granny->Sprite->Play(u"laugh", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Granny::StopLaughing()
{
    this->granny->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Granny::MaddyWalksLeft()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.player.X - 8, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Granny::MaddyWalksRight()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.player.X + 8, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Granny::WaitABit()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Granny::MaddyTurnsRight()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS06_Granny::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(0);
    this->player->ForceCameraUpdate = false;
    this->granny->Sprite->Play(u"idle", false, false);
    level->Session->SetFlag(System::String(u"granny_") + this->index, true);
}

CS06_Granny::~CS06_Granny()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS06_Granny::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS06_Granny::granny", this->granny);
    result.Add("Celeste::CS06_Granny::player", this->player);
}
#endif

} // namespace Celeste
