#include "CS06_BossMid.h"

#include <system/collections/ienumerator_ng.h>
#include <cstdint>

#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "FinalBoss.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2010442203u, ::Celeste::CS06_BossMid, ThisTypeBaseTypesInfo);

const System::String CS06_BossMid::Flag = u"boss_mid";

CS06_BossMid::CS06_BossMid() : CutsceneEntity(true, false)
{
}

void CS06_BossMid::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS06_BossMid::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    while (this->player == nullptr)
    {
        this->player = Celeste::CutsceneEntity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    while (!this->player->OnGround(1))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.player.X + 20, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return level.ZoomTo (new Vector2 (80f, 110f), 2f, 0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("ch6_boss_middle", new Func<IEnumerator>[0]);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return level.ZoomBack (0.4f);
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS06_BossMid::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    if (this->WasSkipped && this->player != nullptr)
    {
        while (!this->player->OnGround(1) && this->player->get_Y() < (float)level->get_Bounds().get_Bottom())
        {
            System::SharedPtr<Player> player = this->player;
            float y = player->get_Y();
            player->set_Y(y + 1.f);
        }
    }
    if (this->player != nullptr)
    {
        this->player->StateMachine->Locked = false;
        this->player->StateMachine->set_State(0);
    }
    System::SharedPtr<FinalBoss> finalBoss = level->get_Entities()->FindFirst<System::SharedPtr<FinalBoss> >();
    if (finalBoss != nullptr)
    {
        finalBoss->OnPlayer(nullptr);
    }
    level->Session->SetFlag(u"boss_mid", true);
}

CS06_BossMid::~CS06_BossMid()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS06_BossMid::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS06_BossMid::player", this->player);
}
#endif

} // namespace Celeste
