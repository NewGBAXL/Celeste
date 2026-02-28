#include "CS06_Reflection.h"

#include <system/collections/ienumerator_ng.h>
#include <cstdint>

#include "Player.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "Facings.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1963326859u, ::Celeste::CS06_Reflection, ThisTypeBaseTypesInfo);

const System::String CS06_Reflection::Flag = u"reflection";

CS06_Reflection::CS06_Reflection(System::SharedPtr<Player> player, float targetX) : CutsceneEntity(true, false)
    , targetX(0)
{
    this->player = player;
    this->targetX = targetX;
}

void CS06_Reflection::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Reflection::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    this->player->ForceCameraUpdate = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.targetX, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomTo (new Vector2 (200f, 90f), 2f, 1f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH6_REFLECT_AFTER", new Func<IEnumerator>[0]);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS06_Reflection::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(0);
    this->player->ForceCameraUpdate = false;
    this->player->FlipInReflection = false;
    level->Session->SetFlag(u"reflection", true);
}

CS06_Reflection::~CS06_Reflection()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS06_Reflection::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS06_Reflection::player", this->player);
}
#endif

} // namespace Celeste
