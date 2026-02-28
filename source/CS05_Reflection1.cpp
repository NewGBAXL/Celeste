#include "CS05_Reflection1.h"

#include <system/collections/ienumerator_ng.h>
#include <cstdint>

#include "TempleMirror.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "Facings.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4252780645u, ::Celeste::CS05_Reflection1, ThisTypeBaseTypesInfo);

const System::String CS05_Reflection1::Flag = u"reflection";

CS05_Reflection1::CS05_Reflection1(System::SharedPtr<Player> player) : CutsceneEntity(true, false)
{
    this->player = player;
}

void CS05_Reflection1::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS05_Reflection1::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    this->player->ForceCameraUpdate = true;
    System::SharedPtr<TempleMirror> templeMirror = Celeste::CutsceneEntity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<TempleMirror> >();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (templeMirror.Center.X + 8f, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    if (!this->player->get_Dead())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("ch5_reflection", new Func<IEnumerator>[] {
        	new Func<IEnumerator> (this.MadelineFallsToKnees),
        	new Func<IEnumerator> (this.MadelineStopsPanicking),
        	new Func<IEnumerator> (this.MadelineGetsUp)
        });
        
    }
    else
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 100f;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS05_Reflection1::MadelineFallsToKnees()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->player->DummyAutoAnimate = false;
    this->player->Sprite->Play(u"tired", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomTo (new Vector2 (90f, 116f), 2f, 0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS05_Reflection1::MadelineStopsPanicking()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    this->player->Sprite->Play(u"tiredStill", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS05_Reflection1::MadelineGetsUp()
{
    this->player->DummyAutoAnimate = true;
    this->player->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS05_Reflection1::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(0);
    this->player->ForceCameraUpdate = false;
    this->player->FlipInReflection = false;
    level->Session->SetFlag(u"reflection", true);
}

CS05_Reflection1::~CS05_Reflection1()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS05_Reflection1::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS05_Reflection1::player", this->player);
}
#endif

} // namespace Celeste
