#include "CS03_OshiroHallway1.h"

#include <system/collections/ienumerator_ng.h>
#include <cstdint>

#include "SoundSource.h"
#include "Player.h"
#include "NPC.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(360057312u, ::Celeste::CS03_OshiroHallway1, ThisTypeBaseTypesInfo);

const System::String CS03_OshiroHallway1::Flag = u"oshiro_resort_talked_2";

CS03_OshiroHallway1::CS03_OshiroHallway1(System::SharedPtr<Player> player, System::SharedPtr<NPC> oshiro)
    : CutsceneEntity(true, false)
{
    this->player = player;
    this->oshiro = oshiro;
}

void CS03_OshiroHallway1::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroHallway1::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    level->Session->Audio->Music->Layer(1, false);
    level->Session->Audio->Music->Layer(2, true);
    level->Session->Audio->Apply(false);
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH3_OSHIRO_HALLWAY_A", new Func<IEnumerator>[0]);
    
    this->oshiro->MoveToAndRemove(Microsoft::Xna::Framework::Vector2((float)(Monocle::Entity::SceneAs<System::SharedPtr<Celeste::Level> >()->get_Bounds().get_Right() + 64), this->oshiro->get_Y()));
    this->oshiro->Add(System::MakeObject<SoundSource>(u"event:/char/oshiro/move_02_03a_exit"));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS03_OshiroHallway1::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    level->Session->Audio->Music->Layer(1, true);
    level->Session->Audio->Music->Layer(2, false);
    level->Session->Audio->Apply(false);
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(0);
    level->Session->SetFlag(u"oshiro_resort_talked_2", true);
    if (this->WasSkipped)
    {
        level->Remove(this->oshiro);
    }
}

CS03_OshiroHallway1::~CS03_OshiroHallway1()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS03_OshiroHallway1::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS03_OshiroHallway1::player", this->player);
    result.Add("Celeste::CS03_OshiroHallway1::oshiro", this->oshiro);
}
#endif

} // namespace Celeste
