#include "CS05_Badeline.h"

#include <system/collections/ienumerator_ng.h>

#include "PlayerSprite.h"
#include "Player.h"
#include "NPC05_Badeline.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "BadelineDummy.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2657559765u, ::Celeste::CS05_Badeline, ThisTypeBaseTypesInfo);

System::String CS05_Badeline::GetFlag(int32_t index)
{
    return System::String(u"badeline_") + index;
}

CS05_Badeline::CS05_Badeline(System::SharedPtr<Player> player, System::SharedPtr<NPC05_Badeline> npc, System::SharedPtr<BadelineDummy> badeline, int32_t index)
    : CutsceneEntity(true, false), index(0), moved(false)
{
    this->player = player;
    this->npc = npc;
    this->badeline = badeline;
    this->index = index;
}

void CS05_Badeline::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS05_Badeline::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    if (this->index == 3)
    {
        this->player->DummyAutoAnimate = false;
        this->player->Sprite->Play(u"tired", false, false);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.2f;
        
    }
    while (this->player->get_Scene() != nullptr && !this->player->OnGround(1))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Microsoft::Xna::Framework::Vector2 screenSpaceFocusPoint = (this->badeline->get_Center() + this->player->get_Center()) * 0.5f - this->Level->Camera->Position + Microsoft::Xna::Framework::Vector2(0.f, -12.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomTo (screenSpaceFocusPoint, 2f, 0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("ch5_shadow_maddy_" + this.index, new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.BadelineLeaves)
    });
    
    if (!this->moved)
    {
        this->npc->MoveToNode(this->index, true);
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS05_Badeline::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->npc->SnapToNode(this->index);
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(0);
    level->Session->SetFlag(CS05_Badeline::GetFlag(this->index), true);
}

System::SharedPtr<System::Collections::IEnumerator> CS05_Badeline::BadelineLeaves()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->moved = true;
    this->npc->MoveToNode(this->index, true);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->player->Sprite->Play(u"tiredStill", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->player->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.6f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

CS05_Badeline::~CS05_Badeline()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS05_Badeline::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS05_Badeline::player", this->player);
    result.Add("Celeste::CS05_Badeline::npc", this->npc);
    result.Add("Celeste::CS05_Badeline::badeline", this->badeline);
}
#endif

} // namespace Celeste
