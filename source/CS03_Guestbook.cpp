#include "CS03_Guestbook.h"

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

RTTI_INFO_IMPL_HASH(381395838u, ::Celeste::CS03_Guestbook, ThisTypeBaseTypesInfo);

CS03_Guestbook::CS03_Guestbook(System::SharedPtr<Player> player) : CutsceneEntity(true, false)
{
    this->player = player;
}

void CS03_Guestbook::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Routine(), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS03_Guestbook::Routine()
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("ch3_guestbook", new Func<IEnumerator>[0]);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    Celeste::CutsceneEntity::EndCutscene(this->Level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS03_Guestbook::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(0);
}

CS03_Guestbook::~CS03_Guestbook()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS03_Guestbook::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS03_Guestbook::player", this->player);
}
#endif

} // namespace Celeste
