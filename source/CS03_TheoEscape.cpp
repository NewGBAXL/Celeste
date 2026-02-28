#include "CS03_TheoEscape.h"

#include <system/setters_wrap.h>
#include <system/func.h>
#include <system/collections/ienumerator_ng.h>
#include <system/array.h>
#include <cstdint>

#include "TalkComponent.h"
#include "Solid.h"
#include "SaveData.h"
#include "Player.h"
#include "NPC03_Theo_Escaping.h"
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

RTTI_INFO_IMPL_HASH(1735626050u, ::Celeste::CS03_TheoEscape, ThisTypeBaseTypesInfo);

const System::String CS03_TheoEscape::Flag = u"resort_theo";

CS03_TheoEscape::CS03_TheoEscape(System::SharedPtr<NPC03_Theo_Escaping> theo, System::SharedPtr<Player> player)
    : CutsceneEntity(true, false)
{
    this->theo = theo;
    this->theoStart = theo->Position;
    this->player = player;
}

void CS03_TheoEscape::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS03_TheoEscape::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.theo.X - 64f, false, 1f, false);
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomTo (new Vector2 (240f, 135f), 2f, 0.5f);
    
    System::ArrayPtr<System::Func<System::SharedPtr<System::Collections::IEnumerator>>> events = System::MakeArray<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>({static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&CS03_TheoEscape::StopRemovingVent, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&CS03_TheoEscape::StartRemoveVent, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&CS03_TheoEscape::RemoveVent, this)), static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::Delegate<System::SharedPtr<System::Collections::IEnumerator>()>(&CS03_TheoEscape::GivePhone, this))});
    System::String dialog = u"CH3_THEO_INTRO";
    if (!SaveData::Instance->HasFlag(u"MetTheo"))
    {
        dialog = u"CH3_THEO_NEVER_MET";
    }
    else if (!SaveData::Instance->HasFlag(u"TheoKnowsName"))
    {
        dialog = u"CH3_THEO_NEVER_INTRODUCED";
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say (dialog, events);
    
    this->theo->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->theo->Sprite->Play(u"walk", false, false);
    while (!this->theo->CollideCheck<System::SharedPtr<Solid> >(this->theo->Position + Microsoft::Xna::Framework::Vector2(2.f, 0.f)))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        System::setter_add_wrap(this->theo.GetPointer(), &NPC03_Theo_Escaping::get_X, &NPC03_Theo_Escaping::set_X, 48.f * Engine::get_DeltaTime());
    }
    this->theo->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Audio::Play(u"event:/char/theo/resort_standtocrawl", this->theo->Position);
    this->theo->Sprite->Play(u"duck", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    if (this->theo->Talker != nullptr)
    {
        this->theo->Talker->Active = false;
    }
    level->Session->SetFlag(u"resort_theo", true);
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(0);
    this->theo->CrawlUntilOut();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return level.ZoomBack (0.5f);
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_TheoEscape::StartRemoveVent()
{
    this->theo->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    Audio::Play(u"event:/char/theo/resort_vent_grab", this->theo->Position);
    this->theo->Sprite->Play(u"goToVent", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_TheoEscape::StopRemovingVent()
{
    this->theo->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->theo->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_TheoEscape::RemoveVent()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    Audio::Play(u"event:/char/theo/resort_vent_rip", this->theo->Position);
    this->theo->Sprite->Play(u"fallVent", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    this->theo->grate->Fall();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    this->theo->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_TheoEscape::GivePhone()
{
    System::SharedPtr<Player> player = Celeste::CutsceneEntity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (player != nullptr)
    {
        this->theo->Sprite->Play(u"walk", false, false);
        this->theo->Sprite->Scale.X = -1.f;
        while (this->theo->get_X() > player->get_X() + 24.f)
        {
            System::setter_sub_wrap(this->theo.GetPointer(), &NPC03_Theo_Escaping::get_X, &NPC03_Theo_Escaping::set_X, 48.f * Engine::get_DeltaTime());
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
    }
    this->theo->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS03_TheoEscape::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(0);
    level->Session->SetFlag(u"resort_theo", true);
    SaveData::Instance->SetFlag(u"MetTheo");
    SaveData::Instance->SetFlag(u"TheoKnowsName");
    if (this->theo != nullptr && this->WasSkipped)
    {
        this->theo->Position = this->theoStart;
        this->theo->CrawlUntilOut();
        if (this->theo->grate != nullptr)
        {
            this->theo->grate->RemoveSelf();
        }
    }
}

CS03_TheoEscape::~CS03_TheoEscape()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS03_TheoEscape::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS03_TheoEscape::theo", this->theo);
    result.Add("Celeste::CS03_TheoEscape::player", this->player);
    result.Add("Celeste::CS03_TheoEscape::theoStart", this->theoStart);
}
#endif

} // namespace Celeste
