#include "NPC02_Theo.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>

#include "TalkComponent.h"
#include "Session.h"
#include "Selfie.h"
#include "SaveData.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2793820547u, ::Celeste::NPC02_Theo, ThisTypeBaseTypesInfo);

const System::String NPC02_Theo::DoneTalking = u"theoDoneTalking";
const System::String NPC02_Theo::HadntMetAtStart = u"hadntMetTheoAtStart";

int32_t NPC02_Theo::get_CurrentConversation()
{
    return Celeste::NPC::get_Session()->GetCounter(u"theo");
}

void NPC02_Theo::set_CurrentConversation(int32_t value)
{
    Celeste::NPC::get_Session()->SetCounter(u"theo", value);
}

NPC02_Theo::NPC02_Theo(Microsoft::Xna::Framework::Vector2 position) : NPC(position)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"theo"));
    this->Sprite->Play(u"idle", false, false);
}

void NPC02_Theo::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    if (!Celeste::NPC::get_Session()->GetFlag(u"theoDoneTalking"))
    {
        Monocle::Entity::Add(this->Talker = System::MakeObject<TalkComponent>(Microsoft::Xna::Framework::Rectangle(-20, -8, 100, 8), Microsoft::Xna::Framework::Vector2(0.f, -24.f), static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&NPC02_Theo::OnTalk, this)), nullptr));
    }
}

void NPC02_Theo::OnTalk(System::SharedPtr<Player> player)
{
    if (!SaveData::Instance->HasFlag(u"MetTheo") || !SaveData::Instance->HasFlag(u"TheoKnowsName"))
    {
        this->set_CurrentConversation(-1);
    }
    this->Level->StartCutscene(System::Action<System::SharedPtr<Celeste::Level>>(std::bind(&Celeste::NPC02_Theo::OnTalkEnd, System::WeakPtr<NPC02_Theo>(this), std::placeholders::_1)), true, false, true);
    Monocle::Entity::Add(this->talkRoutine = System::MakeObject<Coroutine>(this->Talk(player), true));
}

System::SharedPtr<System::Collections::IEnumerator> NPC02_Theo::Talk(System::SharedPtr<Player> player)
{
    if (!SaveData::Instance->HasFlag(u"MetTheo"))
    {
        Celeste::NPC::get_Session()->SetFlag(u"hadntMetTheoAtStart", true);
        SaveData::Instance->SetFlag(u"MetTheo");
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return base.PlayerApproachRightSide (player, true, new float? ((float)48));
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH2_THEO_INTRO_NEVER_MET", new Func<IEnumerator>[0]);
        
    }
    else if (!SaveData::Instance->HasFlag(u"TheoKnowsName"))
    {
        Celeste::NPC::get_Session()->SetFlag(u"hadntMetTheoAtStart", true);
        SaveData::Instance->SetFlag(u"TheoKnowsName");
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return base.PlayerApproachRightSide (player, true, new float? ((float)48));
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH2_THEO_INTRO_NEVER_INTRODUCED", new Func<IEnumerator>[0]);
        
    }
    else if (this->get_CurrentConversation() <= 0)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return base.PlayerApproachRightSide (player, true, null);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.2f;
        
        if (Celeste::NPC::get_Session()->GetFlag(u"hadntMetTheoAtStart"))
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return base.PlayerApproach48px ();
            
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return Textbox.Say ("CH2_THEO_A", new Func<IEnumerator>[] {
            	new Func<IEnumerator> (this.ShowPhotos),
            	new Func<IEnumerator> (this.HidePhotos),
            	new Func<IEnumerator> (this.Selfie)
            });
            
        }
        else
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return Textbox.Say ("CH2_THEO_A_EXT", new Func<IEnumerator>[] {
            	new Func<IEnumerator> (this.ShowPhotos),
            	new Func<IEnumerator> (this.HidePhotos),
            	new Func<IEnumerator> (this.Selfie),
            	new Func<IEnumerator> (base.PlayerApproach48px)
            });
            
        }
    }
    else if (this->get_CurrentConversation() == 1)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return base.PlayerApproachRightSide (player, true, new float? ((float)48));
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH2_THEO_B", new Func<IEnumerator>[] {
        	new Func<IEnumerator> (this.SelfieFiltered)
        });
        
    }
    else if (this->get_CurrentConversation() == 2)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return base.PlayerApproachRightSide (player, true, new float? ((float)48));
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH2_THEO_C", new Func<IEnumerator>[0]);
        
    }
    else if (this->get_CurrentConversation() == 3)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return base.PlayerApproachRightSide (player, true, new float? ((float)48));
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH2_THEO_D", new Func<IEnumerator>[0]);
        
    }
    else if (this->get_CurrentConversation() == 4)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return base.PlayerApproachRightSide (player, true, new float? ((float)48));
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH2_THEO_E", new Func<IEnumerator>[0]);
        
    }
    this->Level->EndCutscene();
    this->OnTalkEnd(this->Level);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void NPC02_Theo::OnTalkEnd(System::SharedPtr<Celeste::Level> level)
{
    if (this->get_CurrentConversation() == 4)
    {
        Celeste::NPC::get_Session()->SetFlag(u"theoDoneTalking", true);
        Monocle::Entity::Remove(this->Talker);
    }
    System::SharedPtr<Player> entity = Celeste::NPC::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        entity->StateMachine->Locked = false;
        entity->StateMachine->set_State(0);
        if (level->SkippingCutscene)
        {
            entity->set_X((float)((int32_t)(Celeste::NPC::get_X() + 48.f)));
            entity->Facing = Celeste::Facings::Left;
        }
    }
    this->Sprite->Scale.X = 1.f;
    if (this->selfie != nullptr)
    {
        this->selfie->RemoveSelf();
    }
    int32_t currentConversation = this->get_CurrentConversation();
    this->set_CurrentConversation(currentConversation + 1);
    this->talkRoutine->Cancel();
    this->talkRoutine->RemoveSelf();
}

System::SharedPtr<System::Collections::IEnumerator> NPC02_Theo::ShowPhotos()
{
    System::SharedPtr<Player> entity = Celeste::NPC::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return base.PlayerApproach (entity, true, new float? ((float)10), null);
    
    this->Sprite->Play(u"getPhone", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC02_Theo::HidePhotos()
{
    this->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC02_Theo::Selfie()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    Audio::Play(u"event:/game/02_old_site/theoselfie_foley", this->Position);
    this->Sprite->Scale.X = -this->Sprite->Scale.X;
    this->Sprite->Play(u"takeSelfie", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    Celeste::NPC::get_Scene()->Add(this->selfie = System::MakeObject<Celeste::Selfie>(Monocle::Entity::SceneAs<System::SharedPtr<Celeste::Level> >()));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.selfie.PictureRoutine ("selfie");
    
    this->selfie.reset();
    this->Sprite->Scale.X = -this->Sprite->Scale.X;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC02_Theo::SelfieFiltered()
{
    Celeste::NPC::get_Scene()->Add(this->selfie = System::MakeObject<Celeste::Selfie>(Monocle::Entity::SceneAs<System::SharedPtr<Celeste::Level> >()));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.selfie.FilterRoutine ();
    
    this->selfie.reset();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

NPC02_Theo::~NPC02_Theo()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NPC02_Theo::GetSharedMembers(System::Object::shared_members_type& result) const
{
    NPC::GetSharedMembers(result);
    
    result.Add("Celeste::NPC02_Theo::talkRoutine", this->talkRoutine);
    result.Add("Celeste::NPC02_Theo::selfie", this->selfie);
}
#endif

} // namespace Celeste
