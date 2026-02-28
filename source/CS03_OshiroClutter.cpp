#include "CS03_OshiroClutter.h"

#include <system/object_ext.h>
#include <system/default.h>
#include <system/comparison.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <functional>

#include "SoundSource.h"
#include "Session.h"
#include "Player.h"
#include "OshiroSprite.h"
#include "NPC03_Oshiro_Cluttter.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "ClutterDoor.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2158153524u, ::Celeste::CS03_OshiroClutter, ThisTypeBaseTypesInfo);

CS03_OshiroClutter::CS03_OshiroClutter(System::SharedPtr<Player> player, System::SharedPtr<NPC03_Oshiro_Cluttter> oshiro, int32_t index)
    : CutsceneEntity(true, false), index(0)
{
    this->player = player;
    this->oshiro = oshiro;
    this->index = index;
}

void CS03_OshiroClutter::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    this->doors = Celeste::CutsceneEntity::get_Scene()->get_Entities()->FindAll<System::SharedPtr<ClutterDoor> >();
    this->doors->Sort(static_cast<System::Comparison<System::SharedPtr<ClutterDoor>>>(static_cast<std::function<int32_t(System::SharedPtr<ClutterDoor> a, System::SharedPtr<ClutterDoor> b)>>([](System::SharedPtr<ClutterDoor> a, System::SharedPtr<ClutterDoor> b) -> int32_t
    {
        return (int32_t)(a->get_Y() - b->get_Y());
    })), true);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroClutter::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    int32_t num;
    if (this->index == 1 || this->index == 2)
    {
        num = -1;
    }
    else
    {
        num = 1;
    }
    if (num == -1)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.player.DummyWalkToExact ((int)this.oshiro.X - 24, false, 1f, false);
        
        this->player->Facing = Celeste::Facings::Right;
        this->oshiro->Sprite->Scale.X = -1.f;
    }
    else
    {
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->oshiro->PaceRight(), true));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.player.DummyWalkToExact ((int)this.oshiro.HomePosition.X + 24, false, 1f, false);
        
        this->player->Facing = Celeste::Facings::Left;
        this->oshiro->Sprite->Scale.X = 1.f;
    }
    if (this->index < 3)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.Level.ZoomTo (this.oshiro.ZoomPoint, 2f, 0.5f);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH3_OSHIRO_CLUTTER" + this.index, new Func<IEnumerator>[] {
        	new Func<IEnumerator> (this.Collapse),
        	new Func<IEnumerator> (this.oshiro.PaceLeft),
        	new Func<IEnumerator> (this.oshiro.PaceRight)
        });
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.Level.ZoomBack (0.5f);
        
        level->Session->SetFlag(u"oshiro_clutter_door_open", true);
        if (this->index == 0)
        {
            this->SetMusic();
        }
        
        {
            auto clutterDoor_enumerator = (this->doors)->GetEnumerator();
            while (clutterDoor_enumerator->MoveNext())
            {
                auto&& clutterDoor = clutterDoor_enumerator->get_Current();
                
                if (!clutterDoor->IsLocked(level->Session))
                {
                    // CSPORTCPP: Unsupported statement type YieldReturnStatement
                    //yield return clutterDoor.UnlockRoutine ();
                    
                }
            }
        }
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ClutterDoor>>::Enumerator> enumerator = System::Default<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ClutterDoor>>::Enumerator>>();
    }
    else
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return CutsceneEntity.CameraTo (new Vector2 ((float)this.Level.Bounds.X, (float)this.Level.Bounds.Y), 0.5f, null, 0f);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.Level.ZoomTo (new Vector2 (90f, 60f), 2f, 0.5f);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH3_OSHIRO_CLUTTER_ENDING", new Func<IEnumerator>[0]);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.oshiro.MoveTo (new Vector2 (this.oshiro.X, (float)(level.Bounds.Top - 32)), false, null, false);
        
        this->oshiro->Add(System::MakeObject<SoundSource>(u"event:/char/oshiro/move_05_09b_exit"));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.Level.ZoomBack (0.5f);
        
    }
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroClutter::Collapse()
{
    Audio::Play(u"event:/char/oshiro/chat_collapse", this->oshiro->Position);
    this->oshiro->Sprite->Play(u"fall", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS03_OshiroClutter::SetMusic()
{
    System::SharedPtr<Celeste::Level> level = System::AsCast<Celeste::Level>(Celeste::CutsceneEntity::get_Scene());
    level->Session->Audio->Music->Event = u"event:/music/lvl3/clean";
    level->Session->Audio->Music->Progress = 1;
    level->Session->Audio->Apply(false);
}

void CS03_OshiroClutter::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(0);
    if (this->oshiro->Sprite->get_CurrentAnimationID() == u"side")
    {
        (System::AsCast<Celeste::OshiroSprite>(this->oshiro->Sprite))->Pop(u"idle", true);
    }
    if (this->index < 3)
    {
        level->Session->SetFlag(u"oshiro_clutter_door_open", true);
        level->Session->SetFlag(System::String(u"oshiro_clutter_") + this->index, true);
        if (this->index == 0 && this->WasSkipped)
        {
            this->SetMusic();
        }
        
        {
            auto clutterDoor_enumerator = (this->doors)->GetEnumerator();
            while (clutterDoor_enumerator->MoveNext())
            {
                auto&& clutterDoor = clutterDoor_enumerator->get_Current();
                
                if (!clutterDoor->IsLocked(level->Session))
                {
                    clutterDoor->InstantUnlock();
                }
            }
        }
        if (this->WasSkipped && this->index == 0)
        {
            this->oshiro->Sprite->Play(u"idle_ground", false, false);
            return;
        }
    }
    else
    {
        level->Session->SetFlag(u"oshiro_clutter_finished", true);
        Celeste::CutsceneEntity::get_Scene()->Remove(this->oshiro);
    }
}

CS03_OshiroClutter::~CS03_OshiroClutter()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS03_OshiroClutter::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS03_OshiroClutter::player", this->player);
    result.Add("Celeste::CS03_OshiroClutter::oshiro", this->oshiro);
    result.Add("Celeste::CS03_OshiroClutter::doors", this->doors);
}
#endif

} // namespace Celeste
