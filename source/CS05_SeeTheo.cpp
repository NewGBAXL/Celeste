#include "CS05_SeeTheo.h"

#include <system/math.h>
#include <system/collections/ienumerator_ng.h>

#include "TheoCrystal.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "Facings.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3017825904u, ::Celeste::CS05_SeeTheo, ThisTypeBaseTypesInfo);

const float CS05_SeeTheo::NewDarknessAlpha = 0.3f;
const System::String CS05_SeeTheo::Flag = u"seeTheoInCrystal";

CS05_SeeTheo::CS05_SeeTheo(System::SharedPtr<Player> player, int32_t index) : CutsceneEntity(true, false), index(0)
{
    this->player = player;
    this->index = index;
}

void CS05_SeeTheo::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS05_SeeTheo::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    while (this->player->get_Scene() == nullptr || !this->player->OnGround(1))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->theo = Celeste::CutsceneEntity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<TheoCrystal> >();
    if (this->theo != nullptr && System::Math::Sign(this->player->get_X() - this->theo->get_X()) != 0)
    {
        this->player->Facing = (Facings)System::Math::Sign(this->theo->get_X() - this->player->get_X());
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    if (this->index == 0)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("ch5_see_theo", new Func<IEnumerator>[] {
        	new Func<IEnumerator> (this.ZoomIn),
        	new Func<IEnumerator> (this.MadelineTurnsAround),
        	new Func<IEnumerator> (this.WaitABit),
        	new Func<IEnumerator> (this.MadelineTurnsBackAndBrighten)
        });
        
    }
    else if (this->index == 1)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("ch5_see_theo_b", new Func<IEnumerator>[0]);
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS05_SeeTheo::ZoomIn()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomTo (Vector2.Lerp (this.player.Position, this.theo.Position, 0.5f) - this.Level.Camera.Position + new Vector2 (0f, -20f), 2f, 0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS05_SeeTheo::MadelineTurnsAround()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS05_SeeTheo::WaitABit()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS05_SeeTheo::MadelineTurnsBackAndBrighten()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    System::SharedPtr<Coroutine> coroutine = System::MakeObject<Coroutine>(this->Brighten(), true);
    Monocle::Entity::Add(coroutine);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    while (coroutine->Active)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS05_SeeTheo::Brighten()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    this->Level->Session->DarkRoomAlpha = 0.3f;
    float darkness = this->Level->Session->DarkRoomAlpha;
    while (this->Level->Lighting->Alpha != darkness)
    {
        this->Level->Lighting->Alpha = Calc::Approach(this->Level->Lighting->Alpha, darkness, Engine::get_DeltaTime() * 0.5f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS05_SeeTheo::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(0);
    this->player->ForceCameraUpdate = false;
    this->player->DummyAutoAnimate = true;
    level->Session->DarkRoomAlpha = 0.3f;
    level->Lighting->Alpha = level->Session->DarkRoomAlpha;
    level->Session->SetFlag(u"seeTheoInCrystal", true);
}

CS05_SeeTheo::~CS05_SeeTheo()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS05_SeeTheo::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS05_SeeTheo::player", this->player);
    result.Add("Celeste::CS05_SeeTheo::theo", this->theo);
}
#endif

} // namespace Celeste
