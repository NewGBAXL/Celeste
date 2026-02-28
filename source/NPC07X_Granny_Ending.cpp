#include "NPC07X_Granny_Ending.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>

#include "TalkComponent.h"
#include "Player.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "Language.h"
#include "Hahaha.h"
#include "GrannyLaughSfx.h"
#include "GFX.h"
#include "Facings.h"
#include "EntityData.h"
#include "Dialog.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(997469565u, ::Celeste::NPC07X_Granny_Ending, ThisTypeBaseTypesInfo);

NPC07X_Granny_Ending::NPC07X_Granny_Ending(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, bool ch9EasterEgg /* = false*/)
    : NPC(data->Position + offset), conversation(0), ch9EasterEgg(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"granny"));
    this->Sprite->Play(u"idle", false, false);
    this->Sprite->Scale.X = -1.f;
    Monocle::Entity::Add(this->LaughSfx = System::MakeObject<GrannyLaughSfx>(this->Sprite));
    Monocle::Entity::Add(this->talker = System::MakeObject<TalkComponent>(Microsoft::Xna::Framework::Rectangle(-20, -8, 40, 8), Microsoft::Xna::Framework::Vector2(0.f, -24.f), static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&NPC07X_Granny_Ending::OnTalk, this)), nullptr));
    this->MoveAnim = u"walk";
    this->Maxspeed = 40.f;
    this->ch9EasterEgg = ch9EasterEgg;
}

void NPC07X_Granny_Ending::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    scene->Add(this->Hahaha = System::MakeObject<Celeste::Hahaha>(this->Position + Microsoft::Xna::Framework::Vector2(8.f, -4.f), u"", false, nullptr));
    this->Hahaha->set_Enabled(false);
}

void NPC07X_Granny_Ending::Update()
{
    this->Hahaha->set_Enabled((this->Sprite->get_CurrentAnimationID() == u"laugh"));
    Celeste::NPC::Update();
}

void NPC07X_Granny_Ending::OnTalk(System::SharedPtr<Player> player)
{
    this->player = player;
    (System::AsCast<Celeste::Level>(Celeste::NPC::get_Scene()))->StartCutscene(System::Action<System::SharedPtr<Celeste::Level>>(std::bind(&Celeste::NPC07X_Granny_Ending::EndTalking, System::WeakPtr<NPC07X_Granny_Ending>(this), std::placeholders::_1)), true, false, true);
    Monocle::Entity::Add(this->talkRoutine = System::MakeObject<Coroutine>(this->TalkRoutine(player), true));
}

System::SharedPtr<System::Collections::IEnumerator> NPC07X_Granny_Ending::TalkRoutine(System::SharedPtr<Player> player)
{
    player->StateMachine->set_State(11);
    player->ForceCameraUpdate = true;
    while (!player->OnGround(1))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return player.DummyWalkToExact ((int)base.X - 16, false, 1f, false);
    
    player->Facing = Celeste::Facings::Right;
    if (this->ch9EasterEgg)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.5f;
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.Level.ZoomTo (this.Position - this.Level.Camera.Position + new Vector2 (0f, -32f), 2f, 0.5f);
        
        Dialog::Language->Dialog->idx_set(u"CH10_GRANNY_EASTEREGG", u"{portrait GRANNY right mock} I see you have discovered Debug Mode.");
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH10_GRANNY_EASTEREGG", new Func<IEnumerator>[0]);
        
        this->talker->Enabled = false;
    }
    else if (this->conversation == 0)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.5f;
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.Level.ZoomTo (this.Position - this.Level.Camera.Position + new Vector2 (0f, -32f), 2f, 0.5f);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH7_CSIDE_OLDLADY", new Func<IEnumerator>[] {
        	new Func<IEnumerator> (this.StartLaughing),
        	new Func<IEnumerator> (this.StopLaughing)
        });
        
    }
    else if (this->conversation == 1)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.5f;
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.Level.ZoomTo (this.Position - this.Level.Camera.Position + new Vector2 (0f, -32f), 2f, 0.5f);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH7_CSIDE_OLDLADY_B", new Func<IEnumerator>[] {
        	new Func<IEnumerator> (this.StartLaughing),
        	new Func<IEnumerator> (this.StopLaughing)
        });
        
        this->talker->Enabled = false;
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    this->Level->EndCutscene();
    this->EndTalking(this->Level);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC07X_Granny_Ending::StartLaughing()
{
    this->Sprite->Play(u"laugh", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC07X_Granny_Ending::StopLaughing()
{
    this->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void NPC07X_Granny_Ending::EndTalking(System::SharedPtr<Celeste::Level> level)
{
    if (this->player != nullptr)
    {
        this->player->StateMachine->set_State(0);
        this->player->ForceCameraUpdate = false;
    }
    this->conversation++;
    if (this->talkRoutine != nullptr)
    {
        this->talkRoutine->RemoveSelf();
        this->talkRoutine.reset();
    }
    this->Sprite->Play(u"idle", false, false);
}

NPC07X_Granny_Ending::~NPC07X_Granny_Ending()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NPC07X_Granny_Ending::GetSharedMembers(System::Object::shared_members_type& result) const
{
    NPC::GetSharedMembers(result);
    
    result.Add("Celeste::NPC07X_Granny_Ending::Hahaha", this->Hahaha);
    result.Add("Celeste::NPC07X_Granny_Ending::LaughSfx", this->LaughSfx);
    result.Add("Celeste::NPC07X_Granny_Ending::player", this->player);
    result.Add("Celeste::NPC07X_Granny_Ending::talker", this->talker);
    result.Add("Celeste::NPC07X_Granny_Ending::talkRoutine", this->talkRoutine);
}
#endif

} // namespace Celeste
