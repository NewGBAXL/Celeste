#include "NPC09_Granny_Inside.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>

#include "TalkComponent.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "Hahaha.h"
#include "GrannyLaughSfx.h"
#include "GFX.h"
#include "Facings.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2734114970u, ::Celeste::NPC09_Granny_Inside, ThisTypeBaseTypesInfo);

const System::String NPC09_Granny_Inside::DoorConversationAvailable = u"granny_door";
const System::String NPC09_Granny_Inside::DoorConversationDone = u"granny_door_done";
const System::String NPC09_Granny_Inside::CounterFlag = u"granny";
const int32_t NPC09_Granny_Inside::MaxConversation = 4;

bool NPC09_Granny_Inside::get_HasDoorConversation()
{
    return this->Level->Session->GetFlag(u"granny_door") && !this->Level->Session->GetFlag(u"granny_door_done");
}

bool NPC09_Granny_Inside::get_talkerEnabled()
{
    return (this->conversation > 0 && this->conversation < 4) || this->get_HasDoorConversation();
}

NPC09_Granny_Inside::NPC09_Granny_Inside(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : NPC(data->Position + offset), conversation(0), talking(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"granny"));
    this->Sprite->Play(u"idle", false, false);
    Monocle::Entity::Add(this->LaughSfx = System::MakeObject<GrannyLaughSfx>(this->Sprite));
    this->MoveAnim = u"walk";
    this->Maxspeed = 40.f;
    Monocle::Entity::Add(this->talker = System::MakeObject<TalkComponent>(Microsoft::Xna::Framework::Rectangle(-20, -8, 40, 8), Microsoft::Xna::Framework::Vector2(0.f, -24.f), static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&NPC09_Granny_Inside::OnTalk, this)), nullptr));
    this->talker->Enabled = false;
}

void NPC09_Granny_Inside::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    this->conversation = this->Level->Session->GetCounter(u"granny");
    scene->Add(this->Hahaha = System::MakeObject<Celeste::Hahaha>(this->Position + Microsoft::Xna::Framework::Vector2(8.f, -4.f), u"", false, nullptr));
    this->Hahaha->set_Enabled(false);
}

void NPC09_Granny_Inside::Update()
{
    if (!this->talking && this->conversation == 0)
    {
        this->player = this->Level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (this->player != nullptr && System::Math::Abs(this->player->get_X() - Celeste::NPC::get_X()) < 48.f)
        {
            this->OnTalk(this->player);
        }
    }
    this->talker->Enabled = this->get_talkerEnabled();
    this->Hahaha->set_Enabled((this->Sprite->get_CurrentAnimationID() == u"laugh"));
    Celeste::NPC::Update();
}

void NPC09_Granny_Inside::OnTalk(System::SharedPtr<Player> player)
{
    this->player = player;
    (System::AsCast<Celeste::Level>(Celeste::NPC::get_Scene()))->StartCutscene(System::Action<System::SharedPtr<Celeste::Level>>(std::bind(&Celeste::NPC09_Granny_Inside::EndTalking, System::WeakPtr<NPC09_Granny_Inside>(this), std::placeholders::_1)), true, false, true);
    Monocle::Entity::Add(this->talkRoutine = System::MakeObject<Coroutine>(this->TalkRoutine(player), true));
    this->talking = true;
}

System::SharedPtr<System::Collections::IEnumerator> NPC09_Granny_Inside::TalkRoutine(System::SharedPtr<Player> player)
{
    player->StateMachine->set_State(11);
    player->Dashes = 1;
    player->ForceCameraUpdate = true;
    while (!player->OnGround(1))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return player.DummyWalkToExact ((int)base.X - 16, false, 1f, false);
    
    player->Facing = Celeste::Facings::Right;
    player->ForceCameraUpdate = false;
    Microsoft::Xna::Framework::Vector2 zoomPoint(Celeste::NPC::get_X() - 8.f - this->Level->Camera->X, 110.f);
    if (this->get_HasDoorConversation())
    {
        this->Sprite->Scale.X = -1.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.Level.ZoomTo (zoomPoint, 2f, 0.5f);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("APP_OLDLADY_LOCKED", new Func<IEnumerator>[0]);
        
    }
    else if (this->conversation == 0)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.5f;
        
        this->Sprite->Scale.X = -1.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.25f;
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.Level.ZoomTo (zoomPoint, 2f, 0.5f);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("APP_OLDLADY_B", new Func<IEnumerator>[] {
        	new Func<IEnumerator> (this.StartLaughing),
        	new Func<IEnumerator> (this.StopLaughing)
        });
        
    }
    else if (this->conversation == 1)
    {
        this->Sprite->Scale.X = -1.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.Level.ZoomTo (zoomPoint, 2f, 0.5f);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("APP_OLDLADY_C", new Func<IEnumerator>[] {
        	new Func<IEnumerator> (this.StartLaughing),
        	new Func<IEnumerator> (this.StopLaughing)
        });
        
    }
    else if (this->conversation == 2)
    {
        this->Sprite->Scale.X = -1.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.Level.ZoomTo (zoomPoint, 2f, 0.5f);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("APP_OLDLADY_D", new Func<IEnumerator>[] {
        	new Func<IEnumerator> (this.StartLaughing),
        	new Func<IEnumerator> (this.StopLaughing)
        });
        
    }
    else if (this->conversation == 3)
    {
        this->Sprite->Scale.X = -1.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.Level.ZoomTo (zoomPoint, 2f, 0.5f);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("APP_OLDLADY_E", new Func<IEnumerator>[] {
        	new Func<IEnumerator> (this.StartLaughing),
        	new Func<IEnumerator> (this.StopLaughing)
        });
        
    }
    this->talker->Enabled = this->get_talkerEnabled();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    this->Level->EndCutscene();
    this->EndTalking(this->Level);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC09_Granny_Inside::StartLaughing()
{
    this->Sprite->Play(u"laugh", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC09_Granny_Inside::StopLaughing()
{
    this->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void NPC09_Granny_Inside::EndTalking(System::SharedPtr<Celeste::Level> level)
{
    if (this->player != nullptr)
    {
        this->player->StateMachine->set_State(0);
        this->player->ForceCameraUpdate = false;
    }
    if (this->get_HasDoorConversation())
    {
        this->Level->Session->SetFlag(u"granny_door_done", true);
    }
    else
    {
        this->Level->Session->IncrementCounter(u"granny");
        this->conversation++;
    }
    if (this->talkRoutine != nullptr)
    {
        this->talkRoutine->RemoveSelf();
        this->talkRoutine.reset();
    }
    this->Sprite->Play(u"idle", false, false);
    this->talking = false;
}

NPC09_Granny_Inside::~NPC09_Granny_Inside()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NPC09_Granny_Inside::GetSharedMembers(System::Object::shared_members_type& result) const
{
    NPC::GetSharedMembers(result);
    
    result.Add("Celeste::NPC09_Granny_Inside::Hahaha", this->Hahaha);
    result.Add("Celeste::NPC09_Granny_Inside::LaughSfx", this->LaughSfx);
    result.Add("Celeste::NPC09_Granny_Inside::player", this->player);
    result.Add("Celeste::NPC09_Granny_Inside::talker", this->talker);
    result.Add("Celeste::NPC09_Granny_Inside::talkRoutine", this->talkRoutine);
}
#endif

} // namespace Celeste
