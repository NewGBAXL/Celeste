#include "CS10_FinalRoom.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>

#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "BadelineDummy.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1756513002u, ::Celeste::CS10_FinalRoom, ThisTypeBaseTypesInfo);

CS10_FinalRoom::CS10_FinalRoom(System::SharedPtr<Player> player, bool first) : CutsceneEntity(true, false)
    , first(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::CutsceneEntity::set_Depth(-8500);
    this->player = player;
    this->first = first;
}

void CS10_FinalRoom::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS10_FinalRoom::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    if (this->first)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.player.DummyWalkToExact ((int)(this.player.X + 16f), false, 1f, false);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.5f;
        
    }
    else
    {
        this->player->DummyAutoAnimate = false;
        this->player->Sprite->Play(u"sitDown", false, false);
        this->player->Sprite->SetAnimationFrame(this->player->Sprite->get_CurrentAnimationTotalFrames() - 1);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 1.25f;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.BadelineAppears ();
    
    if (this->first)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH9_LAST_ROOM", new Func<IEnumerator>[0]);
        
    }
    else
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH9_LAST_ROOM_ALT", new Func<IEnumerator>[0]);
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.BadelineVanishes ();
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_FinalRoom::BadelineAppears()
{
    this->Level->Add(this->badeline = System::MakeObject<BadelineDummy>(this->player->Position + Microsoft::Xna::Framework::Vector2(18.f, -8.f)));
    this->Level->Displacement->AddBurst(this->badeline->get_Center(), 0.5f, 8.f, 32.f, 0.5f, nullptr, nullptr);
    Audio::Play(u"event:/char/badeline/maddy_split", this->badeline->Position);
    this->badeline->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_FinalRoom::BadelineVanishes()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->badeline->Vanish();
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    this->badeline.reset();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS10_FinalRoom::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->Level->Session->Inventory->Dashes = 1;
    this->player->StateMachine->set_State(0);
    if (!this->first && !this->WasSkipped)
    {
        Audio::Play(u"event:/char/madeline/stand", this->player->Position);
    }
    if (this->badeline != nullptr)
    {
        this->badeline->RemoveSelf();
    }
}

CS10_FinalRoom::~CS10_FinalRoom()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS10_FinalRoom::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS10_FinalRoom::player", this->player);
    result.Add("Celeste::CS10_FinalRoom::badeline", this->badeline);
}
#endif

} // namespace Celeste
