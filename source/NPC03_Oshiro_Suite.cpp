#include "NPC03_Oshiro_Suite.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>

#include "VertexLight.h"
#include "TalkComponent.h"
#include "Session.h"
#include "Player.h"
#include "OshiroSprite.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "CS03_OshiroMasterSuite.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(857787679u, ::Celeste::NPC03_Oshiro_Suite, ThisTypeBaseTypesInfo);

const System::String NPC03_Oshiro_Suite::ConversationCounter = u"oshiroSuiteSadConversation";

NPC03_Oshiro_Suite::NPC03_Oshiro_Suite(Microsoft::Xna::Framework::Vector2 position) : NPC(position)
    , finishedTalking(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = System::MakeObject<OshiroSprite>(1));
    Monocle::Entity::Add(this->Light = System::MakeObject<VertexLight>(-Microsoft::Xna::Framework::Vector2::get_UnitY() * 16.f, Microsoft::Xna::Framework::Color::get_White(), 1.f, 32, 64));
    Monocle::Entity::Add(this->Talker = System::MakeObject<TalkComponent>(Microsoft::Xna::Framework::Rectangle(-16, -8, 32, 8), Microsoft::Xna::Framework::Vector2(0.f, -24.f), static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&NPC03_Oshiro_Suite::OnTalk, this)), nullptr));
    this->Talker->Enabled = false;
    this->MoveAnim = u"move";
    this->IdleAnim = u"idle";
}

void NPC03_Oshiro_Suite::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    if (!Celeste::NPC::get_Session()->GetFlag(u"oshiro_resort_suite"))
    {
        Celeste::NPC::get_Scene()->Add(System::MakeObject<CS03_OshiroMasterSuite>(System::MakeSharedPtr(this)));
        return;
    }
    this->Sprite->Play(u"idle_ground", false, false);
    this->Talker->Enabled = true;
}

void NPC03_Oshiro_Suite::OnTalk(System::SharedPtr<Player> player)
{
    this->finishedTalking = false;
    this->Level->StartCutscene(System::Action<System::SharedPtr<Celeste::Level>>(std::bind(&Celeste::NPC03_Oshiro_Suite::EndTalking, System::WeakPtr<NPC03_Oshiro_Suite>(this), std::placeholders::_1)), true, false, true);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Talk(player), true));
}

System::SharedPtr<System::Collections::IEnumerator> NPC03_Oshiro_Suite::Talk(System::SharedPtr<Player> player)
{
    int32_t conversation = Celeste::NPC::get_Session()->GetCounter(u"oshiroSuiteSadConversation");
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return base.PlayerApproach (player, false, new float? ((float)12), null);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH3_OSHIRO_SUITE_SAD" + conversation, new Func<IEnumerator>[0]);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return base.PlayerLeave (player, null);
    
    this->EndTalking(Monocle::Entity::SceneAs<System::SharedPtr<Celeste::Level> >());
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void NPC03_Oshiro_Suite::EndTalking(System::SharedPtr<Celeste::Level> level)
{
    System::SharedPtr<Player> player = Celeste::NPC::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<Player> >();
    if (player != nullptr)
    {
        player->StateMachine->Locked = false;
        player->StateMachine->set_State(0);
    }
    if (!this->finishedTalking)
    {
        int32_t num = Celeste::NPC::get_Session()->GetCounter(u"oshiroSuiteSadConversation");
        num++;
        num %= 7;
        if (num == 0)
        {
            num++;
        }
        Celeste::NPC::get_Session()->SetCounter(u"oshiroSuiteSadConversation", num);
        this->finishedTalking = true;
    }
}

NPC03_Oshiro_Suite::~NPC03_Oshiro_Suite()
{
}

} // namespace Celeste
