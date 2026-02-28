#include "CS04_Granny.h"

#include <system/collections/ienumerator_ng.h>
#include <cstdint>

#include "Player.h"
#include "NPC04_Granny.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "Facings.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(523630021u, ::Celeste::CS04_Granny, ThisTypeBaseTypesInfo);

const System::String CS04_Granny::Flag = u"granny_1";

CS04_Granny::CS04_Granny(System::SharedPtr<NPC04_Granny> granny, System::SharedPtr<Player> player)
    : CutsceneEntity(true, false)
{
    this->granny = granny;
    this->player = player;
}

void CS04_Granny::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Granny::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    this->player->ForceCameraUpdate = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.granny.X - 30f, false, 1f, false);
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH4_GRANNY_1", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.Laughs),
    	new Func<IEnumerator> (this.StopLaughing),
    	new Func<IEnumerator> (this.WaitABeat),
    	new Func<IEnumerator> (this.ZoomIn),
    	new Func<IEnumerator> (this.MaddyTurnsAround),
    	new Func<IEnumerator> (this.MaddyApproaches),
    	new Func<IEnumerator> (this.MaddyWalksPastGranny)
    });
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Granny::Laughs()
{
    this->granny->Sprite->Play(u"laugh", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Granny::StopLaughing()
{
    this->granny->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Granny::WaitABeat()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Granny::ZoomIn()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomTo (new Vector2 (123f, 116f), 2f, 0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Granny::MaddyTurnsAround()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Granny::MaddyApproaches()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.granny.X - 20f, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_Granny::MaddyWalksPastGranny()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.granny.X + 30, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS04_Granny::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->player->set_X(this->granny->get_X() + 30.f);
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(0);
    this->player->ForceCameraUpdate = false;
    if (this->WasSkipped)
    {
        level->Camera->Position = this->player->get_CameraTarget();
    }
    this->granny->Sprite->Play(u"laugh", false, false);
    level->Session->SetFlag(u"granny_1", true);
}

CS04_Granny::~CS04_Granny()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS04_Granny::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS04_Granny::granny", this->granny);
    result.Add("Celeste::CS04_Granny::player", this->player);
}
#endif

} // namespace Celeste
