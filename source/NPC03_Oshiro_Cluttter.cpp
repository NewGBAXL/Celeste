#include "NPC03_Oshiro_Cluttter.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>

#include "VertexLight.h"
#include "TalkComponent.h"
#include "SoundSource.h"
#include "Session.h"
#include "Player.h"
#include "OshiroSprite.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "CS03_OshiroClutter.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(20817294u, ::Celeste::NPC03_Oshiro_Cluttter, ThisTypeBaseTypesInfo);

const System::String NPC03_Oshiro_Cluttter::TalkFlagsA = u"oshiro_clutter_";
const System::String NPC03_Oshiro_Cluttter::TalkFlagsB = u"oshiro_clutter_optional_";
const System::String NPC03_Oshiro_Cluttter::ClearedFlags = u"oshiro_clutter_cleared_";
const System::String NPC03_Oshiro_Cluttter::FinishedFlag = u"oshiro_clutter_finished";
const System::String NPC03_Oshiro_Cluttter::DoorOpenFlag = u"oshiro_clutter_door_open";

Microsoft::Xna::Framework::Vector2 NPC03_Oshiro_Cluttter::get_ZoomPoint()
{
    if (this->sectionsComplete < 2)
    {
        return this->Position + Microsoft::Xna::Framework::Vector2(0.f, -30.f) - this->Level->Camera->Position;
    }
    return this->Position + Microsoft::Xna::Framework::Vector2(0.f, -15.f) - this->Level->Camera->Position;
}

NPC03_Oshiro_Cluttter::NPC03_Oshiro_Cluttter(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : NPC(data->Position + offset), sectionsComplete(0), talked(false), inRoutine(false)
    , nodes(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>())
    , paceTimer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = System::MakeObject<OshiroSprite>(-1));
    Monocle::Entity::Add(this->Talker = System::MakeObject<TalkComponent>(Microsoft::Xna::Framework::Rectangle(-24, -8, 48, 8), Microsoft::Xna::Framework::Vector2(0.f, -24.f), static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&NPC03_Oshiro_Cluttter::OnTalk, this)), nullptr));
    Monocle::Entity::Add(this->Light = System::MakeObject<VertexLight>(-Microsoft::Xna::Framework::Vector2::get_UnitY() * 16.f, Microsoft::Xna::Framework::Color::get_White(), 1.f, 32, 64));
    this->MoveAnim = u"move";
    this->IdleAnim = u"idle";
    
    {
        for (Microsoft::Xna::Framework::Vector2 value : data->Nodes)
        {
            this->nodes->Add(value + offset);
        }
        
    }
    Monocle::Entity::Add(this->paceSfx = System::MakeObject<SoundSource>());
}

void NPC03_Oshiro_Cluttter::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    if (Celeste::NPC::get_Session()->GetFlag(u"oshiro_clutter_finished"))
    {
        Monocle::Entity::RemoveSelf();
    }
    else
    {
        if (Celeste::NPC::get_Session()->GetFlag(u"oshiro_clutter_cleared_0"))
        {
            this->sectionsComplete++;
        }
        if (Celeste::NPC::get_Session()->GetFlag(u"oshiro_clutter_cleared_1"))
        {
            this->sectionsComplete++;
        }
        if (Celeste::NPC::get_Session()->GetFlag(u"oshiro_clutter_cleared_2"))
        {
            this->sectionsComplete++;
        }
        if (this->sectionsComplete == 0 || this->sectionsComplete == 3)
        {
            this->Sprite->Scale.X = 1.f;
        }
        if (this->sectionsComplete > 0)
        {
            this->Position = this->nodes->idx_get(this->sectionsComplete - 1);
        }
        else if (!Celeste::NPC::get_Session()->GetFlag(u"oshiro_clutter_0"))
        {
            Monocle::Entity::Add(this->paceRoutine = System::MakeObject<Coroutine>(this->Pace(), true));
        }
        if (this->sectionsComplete == 0 && Celeste::NPC::get_Session()->GetFlag(u"oshiro_clutter_0") && !Celeste::NPC::get_Session()->GetFlag(u"oshiro_clutter_optional_0"))
        {
            this->Sprite->Play(u"idle_ground", false, false);
        }
        if (this->sectionsComplete == 3 || Celeste::NPC::get_Session()->GetFlag(System::String(u"oshiro_clutter_optional_") + this->sectionsComplete))
        {
            Monocle::Entity::Remove(this->Talker);
        }
    }
    this->HomePosition = this->Position;
}

void NPC03_Oshiro_Cluttter::OnTalk(System::SharedPtr<Player> player)
{
    this->talked = true;
    if (this->paceRoutine != nullptr)
    {
        this->paceRoutine->RemoveSelf();
    }
    this->paceRoutine.reset();
    if (!Celeste::NPC::get_Session()->GetFlag(System::String(u"oshiro_clutter_") + this->sectionsComplete))
    {
        Celeste::NPC::get_Scene()->Add(System::MakeObject<CS03_OshiroClutter>(player, System::MakeSharedPtr(this), this->sectionsComplete));
        return;
    }
    this->Level->StartCutscene(System::Action<System::SharedPtr<Celeste::Level>>(std::bind(&Celeste::NPC03_Oshiro_Cluttter::EndTalkRoutine, System::WeakPtr<NPC03_Oshiro_Cluttter>(this), std::placeholders::_1)), true, false, true);
    Celeste::NPC::get_Session()->SetFlag(System::String(u"oshiro_clutter_optional_") + this->sectionsComplete, true);
    Monocle::Entity::Add(this->talkRoutine = System::MakeObject<Coroutine>(this->TalkRoutine(player), true));
    if (this->Talker != nullptr)
    {
        this->Talker->Enabled = false;
    }
}

System::SharedPtr<System::Collections::IEnumerator> NPC03_Oshiro_Cluttter::TalkRoutine(System::SharedPtr<Player> player)
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return base.PlayerApproach (player, true, new float? ((float)24), new int? ((this.sectionsComplete == 1 || this.sectionsComplete == 2) ? -1 : 1));
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomTo (this.ZoomPoint, 2f, 0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH3_OSHIRO_CLUTTER" + this.sectionsComplete + "_B", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.StandUp)
    });
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    this->Level->EndCutscene();
    this->EndTalkRoutine(this->Level);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void NPC03_Oshiro_Cluttter::EndTalkRoutine(System::SharedPtr<Celeste::Level> level)
{
    if (this->talkRoutine != nullptr)
    {
        this->talkRoutine->RemoveSelf();
    }
    this->talkRoutine.reset();
    (System::AsCast<Celeste::OshiroSprite>(this->Sprite))->Pop(u"idle", false);
    System::SharedPtr<Player> entity = Celeste::NPC::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        entity->StateMachine->Locked = false;
        entity->StateMachine->set_State(0);
    }
}

System::SharedPtr<System::Collections::IEnumerator> NPC03_Oshiro_Cluttter::StandUp()
{
    Audio::Play(u"event:/char/oshiro/chat_get_up", this->Position);
    (System::AsCast<Celeste::OshiroSprite>(this->Sprite))->Pop(u"idle", false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC03_Oshiro_Cluttter::Pace()
{
    for (; ; )
    {
        (System::AsCast<Celeste::OshiroSprite>(this->Sprite))->Wiggle();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.PaceLeft ();
        
        while (this->paceTimer < 2.266f)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        this->paceTimer = 0.f;
        (System::AsCast<Celeste::OshiroSprite>(this->Sprite))->Wiggle();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.PaceRight ();
        
        while (this->paceTimer < 2.266f)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        this->paceTimer = 0.f;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC03_Oshiro_Cluttter::PaceRight()
{
    Microsoft::Xna::Framework::Vector2 homePosition = this->HomePosition;
    if ((this->Position - homePosition).Length() > 8.f)
    {
        this->paceSfx->Play(u"event:/char/oshiro/move_04_pace_right", nullptr, 0.f);
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return base.MoveTo (homePosition, false, null, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC03_Oshiro_Cluttter::PaceLeft()
{
    Microsoft::Xna::Framework::Vector2 vector = this->HomePosition + Microsoft::Xna::Framework::Vector2(-20.f, 0.f);
    if ((this->Position - vector).Length() > 8.f)
    {
        this->paceSfx->Play(u"event:/char/oshiro/move_04_pace_left", nullptr, 0.f);
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return base.MoveTo (vector, false, null, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void NPC03_Oshiro_Cluttter::Update()
{
    Celeste::NPC::Update();
    this->paceTimer += Engine::get_DeltaTime();
    System::SharedPtr<Player> entity = Celeste::NPC::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (this->sectionsComplete == 3 && !this->inRoutine && entity != nullptr && entity->get_X() < Celeste::NPC::get_X() + 32.f && entity->get_Y() <= Celeste::NPC::get_Y())
    {
        this->OnTalk(entity);
        this->inRoutine = true;
    }
    if (this->sectionsComplete == 0 && !this->talked)
    {
        System::SharedPtr<Celeste::Level> level = System::AsCast<Celeste::Level>(Celeste::NPC::get_Scene());
        if (entity != nullptr && !entity->get_Dead())
        {
            float num = Calc::ClampedMap(Microsoft::Xna::Framework::Vector2::Distance(Celeste::NPC::get_Center(), entity->get_Center()), 40.f, 128.f, 0.f, 1.f);
            level->Session->Audio->Music->Layer(1, num);
            level->Session->Audio->Music->Layer(2, 1.f - num);
            level->Session->Audio->Apply(false);
            return;
        }
        level->Session->Audio->Music->Layer(1, true);
        level->Session->Audio->Music->Layer(2, false);
        level->Session->Audio->Apply(false);
    }
}

NPC03_Oshiro_Cluttter::~NPC03_Oshiro_Cluttter()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NPC03_Oshiro_Cluttter::GetSharedMembers(System::Object::shared_members_type& result) const
{
    NPC::GetSharedMembers(result);
    
    result.Add("Celeste::NPC03_Oshiro_Cluttter::HomePosition", this->HomePosition);
    result.Add("Celeste::NPC03_Oshiro_Cluttter::nodes", this->nodes);
    result.Add("Celeste::NPC03_Oshiro_Cluttter::paceRoutine", this->paceRoutine);
    result.Add("Celeste::NPC03_Oshiro_Cluttter::talkRoutine", this->talkRoutine);
    result.Add("Celeste::NPC03_Oshiro_Cluttter::paceSfx", this->paceSfx);
}
#endif

} // namespace Celeste
