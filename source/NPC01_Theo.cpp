#include "NPC01_Theo.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>

#include "TalkComponent.h"
#include "Session.h"
#include "SaveData.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2421813316u, ::Celeste::NPC01_Theo, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> NPC01_Theo::P_YOLO;
const System::String NPC01_Theo::DoneTalking = u"theoDoneTalking";

NPC01_Theo::NPC01_Theo(Microsoft::Xna::Framework::Vector2 position) : NPC(position), currentConversation(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"theo"));
    this->Sprite->Play(u"idle", false, false);
}

void NPC01_Theo::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    this->currentConversation = Celeste::NPC::get_Session()->GetCounter(u"theo");
    if (!Celeste::NPC::get_Session()->GetFlag(u"theoDoneTalking"))
    {
        Monocle::Entity::Add(this->Talker = System::MakeObject<TalkComponent>(Microsoft::Xna::Framework::Rectangle(-8, -8, 88, 8), Microsoft::Xna::Framework::Vector2(0.f, -24.f), static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&NPC01_Theo::OnTalk, this)), nullptr));
    }
}

void NPC01_Theo::OnTalk(System::SharedPtr<Player> player)
{
    this->Level->StartCutscene(System::Action<System::SharedPtr<Celeste::Level>>(std::bind(&Celeste::NPC01_Theo::OnTalkEnd, System::WeakPtr<NPC01_Theo>(this), std::placeholders::_1)), true, false, true);
    Monocle::Entity::Add(this->talkRoutine = System::MakeObject<Coroutine>(this->Talk(player), true));
}

System::SharedPtr<System::Collections::IEnumerator> NPC01_Theo::Talk(System::SharedPtr<Player> player)
{
    if (this->currentConversation == 0)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return base.PlayerApproachRightSide (player, true, null);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH1_THEO_A", new Func<IEnumerator>[] {
        	new Func<IEnumerator> (base.PlayerApproach48px)
        });
        
    }
    else if (this->currentConversation == 1)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return base.PlayerApproachRightSide (player, true, null);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.2f;
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return base.PlayerApproach (player, true, new float? ((float)48), null);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH1_THEO_B", new Func<IEnumerator>[0]);
        
    }
    else if (this->currentConversation == 2)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return base.PlayerApproachRightSide (player, true, new float? ((float)48));
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH1_THEO_C", new Func<IEnumerator>[0]);
        
    }
    else if (this->currentConversation == 3)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return base.PlayerApproachRightSide (player, true, new float? ((float)48));
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH1_THEO_D", new Func<IEnumerator>[0]);
        
    }
    else if (this->currentConversation == 4)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return base.PlayerApproachRightSide (player, true, new float? ((float)48));
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH1_THEO_E", new Func<IEnumerator>[0]);
        
    }
    else if (this->currentConversation == 5)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return base.PlayerApproachRightSide (player, true, new float? ((float)48));
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH1_THEO_F", new Func<IEnumerator>[] {
        	new Func<IEnumerator> (this.Yolo)
        });
        
        this->Sprite->Play(u"yoloEnd", false, false);
        Monocle::Entity::Remove(this->Talker);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.Level.ZoomBack (0.5f);
        
    }
    this->Level->EndCutscene();
    this->OnTalkEnd(this->Level);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void NPC01_Theo::OnTalkEnd(System::SharedPtr<Celeste::Level> level)
{
    if (this->currentConversation == 0)
    {
        SaveData::Instance->SetFlag(u"MetTheo");
    }
    else if (this->currentConversation == 1)
    {
        SaveData::Instance->SetFlag(u"TheoKnowsName");
    }
    else if (this->currentConversation == 5)
    {
        Celeste::NPC::get_Session()->SetFlag(u"theoDoneTalking", true);
        Monocle::Entity::Remove(this->Talker);
    }
    System::SharedPtr<Player> entity = Celeste::NPC::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        entity->StateMachine->Locked = false;
        entity->StateMachine->set_State(0);
    }
    Celeste::NPC::get_Session()->IncrementCounter(u"theo");
    this->currentConversation++;
    this->talkRoutine->Cancel();
    this->talkRoutine->RemoveSelf();
    this->Sprite->Play(u"idle", false, false);
}

System::SharedPtr<System::Collections::IEnumerator> NPC01_Theo::Yolo()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomTo (new Vector2 (128f, 128f), 2f, 0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Audio::Play(u"event:/char/theo/yolo_fist", this->Position);
    this->Sprite->Play(u"yolo", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->Level->DirectionalShake(-Microsoft::Xna::Framework::Vector2::get_UnitY(), 0.3f);
    this->Level->ParticlesFG->Emit(NPC01_Theo::P_YOLO, 6, this->Position + Microsoft::Xna::Framework::Vector2(-3.f, -24.f), Microsoft::Xna::Framework::Vector2::get_One() * 4.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

NPC01_Theo::~NPC01_Theo()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NPC01_Theo::GetSharedMembers(System::Object::shared_members_type& result) const
{
    NPC::GetSharedMembers(result);
    
    result.Add("Celeste::NPC01_Theo::talkRoutine", this->talkRoutine);
}
#endif

} // namespace Celeste
