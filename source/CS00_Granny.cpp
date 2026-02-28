#include "CS00_Granny.h"

#include <system/math.h>
#include <system/collections/ienumerator_ng.h>
#include <cstdint>

#include "Player.h"
#include "NPC00_Granny.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "Hahaha.h"
#include "GrannyLaughSfx.h"
#include "Facings.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2465148617u, ::Celeste::CS00_Granny, ThisTypeBaseTypesInfo);

const System::String CS00_Granny::Flag = u"granny";

CS00_Granny::CS00_Granny(System::SharedPtr<NPC00_Granny> granny, System::SharedPtr<Player> player)
    : CutsceneEntity(true, false)
{
    this->granny = granny;
    this->player = player;
    this->endPlayerPosition = granny->Position + Microsoft::Xna::Framework::Vector2(48.f, 0.f);
}

void CS00_Granny::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS00_Granny::Cutscene()
{
    this->player->StateMachine->set_State(11);
    if (System::Math::Abs(this->player->get_X() - this->granny->get_X()) < 20.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.player.DummyWalkTo (this.granny.X - 48f, false, 1f, false);
        
    }
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH0_GRANNY", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.Meet),
    	new Func<IEnumerator> (this.RunAlong),
    	new Func<IEnumerator> (this.LaughAndAirQuotes),
    	new Func<IEnumerator> (this.Laugh),
    	new Func<IEnumerator> (this.StopLaughing),
    	new Func<IEnumerator> (this.OminousZoom),
    	new Func<IEnumerator> (this.PanToMaddy)
    });
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    Celeste::CutsceneEntity::EndCutscene(this->Level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS00_Granny::Meet()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->granny->Sprite->Scale.X = (float)System::Math::Sign(this->player->get_X() - this->granny->get_X());
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.granny.X - 20f, false, 1f, false);
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS00_Granny::RunAlong()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.endPlayerPosition.X, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    this->granny->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomTo (new Vector2 (210f, 90f), 2f, 0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS00_Granny::LaughAndAirQuotes()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.6f;
    
    this->granny->LaughSfx->FirstPlay = true;
    this->granny->Sprite->Play(u"laugh", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    this->granny->Sprite->Play(u"airQuotes", false, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS00_Granny::Laugh()
{
    this->granny->LaughSfx->FirstPlay = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    this->granny->Sprite->Play(u"laugh", false, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS00_Granny::StopLaughing()
{
    this->granny->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS00_Granny::OminousZoom()
{
    Microsoft::Xna::Framework::Vector2 screenSpaceFocusPoint(210.f, 100.f);
    this->zoomCoroutine = System::MakeObject<Coroutine>(this->Level->ZoomAcross(screenSpaceFocusPoint, 4.f, 3.f), true);
    Monocle::Entity::Add(this->zoomCoroutine);
    this->granny->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS00_Granny::PanToMaddy()
{
    while (this->zoomCoroutine != nullptr && this->zoomCoroutine->Active)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomAcross (new Vector2 (210f, 90f), 2f, 0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS00_Granny::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->granny->Hahaha->set_Enabled(true);
    this->granny->Sprite->Play(u"laugh", false, false);
    this->granny->Sprite->Scale.X = 1.f;
    this->player->Position.X = this->endPlayerPosition.X;
    this->player->Facing = Celeste::Facings::Left;
    this->player->StateMachine->set_State(0);
    level->Session->SetFlag(u"granny", true);
    level->ResetZoom();
}

CS00_Granny::~CS00_Granny()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS00_Granny::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS00_Granny::granny", this->granny);
    result.Add("Celeste::CS00_Granny::player", this->player);
    result.Add("Celeste::CS00_Granny::endPlayerPosition", this->endPlayerPosition);
    result.Add("Celeste::CS00_Granny::zoomCoroutine", this->zoomCoroutine);
}
#endif

} // namespace Celeste
