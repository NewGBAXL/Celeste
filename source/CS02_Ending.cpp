#include "CS02_Ending.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>
#include <cstdint>

#include "VertexLight.h"
#include "SoundSource.h"
#include "Player.h"
#include "Payphone.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(640055403u, ::Celeste::CS02_Ending, ThisTypeBaseTypesInfo);

CS02_Ending::CS02_Ending(System::SharedPtr<Player> player) : CutsceneEntity(false, true)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->player = player;
    Monocle::Entity::Add(this->phoneSfx = System::MakeObject<SoundSource>());
}

void CS02_Ending::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    level->RegisterAreaComplete();
    this->payphone = Celeste::CutsceneEntity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Payphone> >();
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS02_Ending::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    this->player->Dashes = 1;
    while (this->player->Light->Alpha > 0.f)
    {
        this->player->Light->Alpha -= Engine::get_DeltaTime() * 1.25f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.payphone.X - 4f, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->player->Visible = false;
    Audio::Play(u"event:/game/02_old_site/sequence_phone_pickup", this->player->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.payphone.Sprite.PlayRoutine ("pickUp", false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->phoneSfx->Position = this->player->Position;
    this->phoneSfx->Play(u"event:/game/02_old_site/sequence_phone_ringtone_loop", nullptr, 0.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 6f;
    
    this->phoneSfx->Stop(true);
    this->payphone->Sprite->Play(u"talkPhone", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH2_END_PHONECALL", new Func<IEnumerator>[0]);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS02_Ending::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    level->CompleteArea(true, false, false);
}

CS02_Ending::~CS02_Ending()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS02_Ending::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS02_Ending::player", this->player);
    result.Add("Celeste::CS02_Ending::payphone", this->payphone);
    result.Add("Celeste::CS02_Ending::phoneSfx", this->phoneSfx);
}
#endif

} // namespace Celeste
