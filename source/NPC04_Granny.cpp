#include "NPC04_Granny.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>

#include "TalkComponent.h"
#include "Session.h"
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
#include "CS04_Granny.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4192383590u, ::Celeste::NPC04_Granny, ThisTypeBaseTypesInfo);

const System::String NPC04_Granny::talkedFlagA = u"granny_2";
const System::String NPC04_Granny::talkedFlagB = u"granny_3";

NPC04_Granny::NPC04_Granny(Microsoft::Xna::Framework::Vector2 position) : NPC(position), cutscene(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"granny"));
    this->Sprite->Scale.X = -1.f;
    this->Sprite->Play(u"idle", false, false);
    Monocle::Entity::Add(System::MakeObject<GrannyLaughSfx>(this->Sprite));
}

void NPC04_Granny::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    scene->Add(this->Hahaha = System::MakeObject<Celeste::Hahaha>(this->Position + Microsoft::Xna::Framework::Vector2(8.f, -4.f), u"", false, nullptr));
    this->Hahaha->set_Enabled(false);
    if (Celeste::NPC::get_Session()->GetFlag(u"granny_1") && !Celeste::NPC::get_Session()->GetFlag(u"granny_2"))
    {
        this->Sprite->Play(u"laugh", false, false);
    }
    if (!Celeste::NPC::get_Session()->GetFlag(u"granny_3"))
    {
        Monocle::Entity::Add(this->Talker = System::MakeObject<TalkComponent>(Microsoft::Xna::Framework::Rectangle(-20, -16, 40, 16), Microsoft::Xna::Framework::Vector2(0.f, -24.f), static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&NPC04_Granny::OnTalk, this)), nullptr));
        if (!Celeste::NPC::get_Session()->GetFlag(u"granny_1"))
        {
            this->Talker->Enabled = false;
        }
    }
}

void NPC04_Granny::Update()
{
    System::SharedPtr<Player> entity = this->Level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr && !Celeste::NPC::get_Session()->GetFlag(u"granny_1") && !this->cutscene && entity->get_X() > Celeste::NPC::get_X() - 40.f)
    {
        this->cutscene = true;
        Celeste::NPC::get_Scene()->Add(System::MakeObject<CS04_Granny>(System::MakeSharedPtr(this), entity));
        if (this->Talker != nullptr)
        {
            this->Talker->Enabled = true;
        }
    }
    this->Hahaha->set_Enabled((this->Sprite->get_CurrentAnimationID() == u"laugh"));
    Celeste::NPC::Update();
}

void NPC04_Granny::OnTalk(System::SharedPtr<Player> player)
{
    this->Level->StartCutscene(System::Action<System::SharedPtr<Celeste::Level>>(std::bind(&Celeste::NPC04_Granny::TalkEnd, System::WeakPtr<NPC04_Granny>(this), std::placeholders::_1)), true, false, true);
    Monocle::Entity::Add(this->talkRoutine = System::MakeObject<Coroutine>(this->TalkRoutine(player), true));
}

System::SharedPtr<System::Collections::IEnumerator> NPC04_Granny::TalkRoutine(System::SharedPtr<Player> player)
{
    this->Sprite->Play(u"idle", false, false);
    player->ForceCameraUpdate = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return base.PlayerApproachLeftSide (player, true, new float? ((float)20));
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomTo (new Vector2 ((player.X + base.X) / 2f - this.Level.Camera.X, 116f), 2f, 0.5f);
    
    if (!Celeste::NPC::get_Session()->GetFlag(u"granny_2"))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH4_GRANNY_2", new Func<IEnumerator>[0]);
        
    }
    else
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH4_GRANNY_3", new Func<IEnumerator>[0]);
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    this->Level->EndCutscene();
    this->TalkEnd(this->Level);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void NPC04_Granny::TalkEnd(System::SharedPtr<Celeste::Level> level)
{
    if (!Celeste::NPC::get_Session()->GetFlag(u"granny_2"))
    {
        Celeste::NPC::get_Session()->SetFlag(u"granny_2", true);
    }
    else if (!Celeste::NPC::get_Session()->GetFlag(u"granny_3"))
    {
        Celeste::NPC::get_Session()->SetFlag(u"granny_3", true);
        Monocle::Entity::Remove(this->Talker);
    }
    if (this->talkRoutine != nullptr)
    {
        this->talkRoutine->RemoveSelf();
        this->talkRoutine.reset();
    }
    System::SharedPtr<Player> entity = this->Level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        entity->StateMachine->Locked = false;
        entity->StateMachine->set_State(0);
        entity->ForceCameraUpdate = false;
    }
}

NPC04_Granny::~NPC04_Granny()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NPC04_Granny::GetSharedMembers(System::Object::shared_members_type& result) const
{
    NPC::GetSharedMembers(result);
    
    result.Add("Celeste::NPC04_Granny::Hahaha", this->Hahaha);
    result.Add("Celeste::NPC04_Granny::talkRoutine", this->talkRoutine);
}
#endif

} // namespace Celeste
