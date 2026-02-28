#include "CS03_Diary.h"

#include <system/object.h>
#include <system/collections/ienumerator_ng.h>
#include <cstdint>

#include "Player.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1926403712u, ::Celeste::CS03_Diary, ThisTypeBaseTypesInfo);

CS03_Diary::CS03_Diary(System::SharedPtr<Player> player) : CutsceneEntity(true, false)
{
    this->player = player;
}

void CS03_Diary::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Routine(), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS03_Diary::Routine()
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH3_DIARY", new Func<IEnumerator>[0]);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    Celeste::CutsceneEntity::EndCutscene(this->Level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS03_Diary::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(0);
}

CS03_Diary::~CS03_Diary()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS03_Diary::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS03_Diary::player", this->player);
}
#endif

} // namespace Celeste
