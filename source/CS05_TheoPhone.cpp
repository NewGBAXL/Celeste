#include "CS05_TheoPhone.h"

#include <system/string.h>
#include <system/math.h>
#include <system/collections/ienumerator_ng.h>
#include <cstdint>

#include "TheoPhone.h"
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

RTTI_INFO_IMPL_HASH(2240733423u, ::Celeste::CS05_TheoPhone, ThisTypeBaseTypesInfo);

CS05_TheoPhone::CS05_TheoPhone(System::SharedPtr<Player> player, float targetX) : CutsceneEntity(true, false)
    , targetX(0)
{
    this->player = player;
    this->targetX = targetX;
}

void CS05_TheoPhone::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Routine(), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS05_TheoPhone::Routine()
{
    this->player->StateMachine->set_State(11);
    if (this->player->get_X() != this->targetX)
    {
        this->player->Facing = (Facings)System::Math::Sign(this->targetX - this->player->get_X());
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomTo (new Vector2 (80f, 60f), 2f, 0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH5_PHONE", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.WalkToPhone),
    	new Func<IEnumerator> (this.StandBackUp)
    });
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    Celeste::CutsceneEntity::EndCutscene(this->Level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS05_TheoPhone::WalkToPhone()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.targetX, false, 1f, false);
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->player->DummyAutoAnimate = false;
    this->player->Sprite->Play(u"duck", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS05_TheoPhone::StandBackUp()
{
    this->RemovePhone();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.6f;
    
    this->player->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS05_TheoPhone::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->RemovePhone();
    this->player->StateMachine->set_State(0);
}

void CS05_TheoPhone::RemovePhone()
{
    System::SharedPtr<TheoPhone> theoPhone = Celeste::CutsceneEntity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<TheoPhone> >();
    if (theoPhone != nullptr)
    {
        theoPhone->RemoveSelf();
    }
}

CS05_TheoPhone::~CS05_TheoPhone()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS05_TheoPhone::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS05_TheoPhone::player", this->player);
}
#endif

} // namespace Celeste
