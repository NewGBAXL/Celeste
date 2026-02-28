#include "NPC09_Granny_Outside.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>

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
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(458420679u, ::Celeste::NPC09_Granny_Outside, ThisTypeBaseTypesInfo);

const System::String NPC09_Granny_Outside::Flag = u"granny_outside";

NPC09_Granny_Outside::NPC09_Granny_Outside(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : NPC(data->Position + offset), talking(false), leaving(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"granny"));
    this->Sprite->Play(u"idle", false, false);
    Monocle::Entity::Add(this->LaughSfx = System::MakeObject<GrannyLaughSfx>(this->Sprite));
    this->MoveAnim = u"walk";
    this->IdleAnim = u"idle";
    this->Maxspeed = 40.f;
    Celeste::NPC::SetupGrannySpriteSounds();
}

void NPC09_Granny_Outside::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    if ((System::AsCast<Celeste::Level>(scene))->Session->GetFlag(u"granny_outside"))
    {
        Monocle::Entity::RemoveSelf();
    }
    scene->Add(this->Hahaha = System::MakeObject<Celeste::Hahaha>(this->Position + Microsoft::Xna::Framework::Vector2(8.f, -4.f), u"", false, nullptr));
    this->Hahaha->set_Enabled(false);
}

void NPC09_Granny_Outside::Update()
{
    if (!this->talking)
    {
        this->player = this->Level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (this->player != nullptr && this->player->get_X() > Celeste::NPC::get_X() - 48.f)
        {
            (System::AsCast<Celeste::Level>(Celeste::NPC::get_Scene()))->StartCutscene(System::Action<System::SharedPtr<Celeste::Level>>(std::bind(&Celeste::NPC09_Granny_Outside::EndTalking, System::WeakPtr<NPC09_Granny_Outside>(this), std::placeholders::_1)), true, false, true);
            Monocle::Entity::Add(System::MakeObject<Coroutine>(this->TalkRoutine(this->player), true));
            this->talking = true;
        }
    }
    this->Hahaha->set_Enabled((this->Sprite->get_CurrentAnimationID() == u"laugh"));
    Celeste::NPC::Update();
}

System::SharedPtr<System::Collections::IEnumerator> NPC09_Granny_Outside::TalkRoutine(System::SharedPtr<Player> player)
{
    player->StateMachine->set_State(11);
    while (!player->OnGround(1))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return player.DummyWalkToExact ((int)base.X - 16, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomTo (new Vector2 (200f, 110f), 2f, 0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("APP_OLDLADY_A", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.MoveRight),
    	new Func<IEnumerator> (this.ExitRight)
    });
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    this->Sprite->Scale.X = 1.f;
    if (!this->leaving)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.ExitRight ();
        
    }
    while (Celeste::NPC::get_X() < (float)(this->Level->get_Bounds().get_Right() + 8))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Level->EndCutscene();
    this->EndTalking(this->Level);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC09_Granny_Outside::MoveRight()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return base.MoveTo (new Vector2 (base.X + 8f, base.Y), false, null, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC09_Granny_Outside::ExitRight()
{
    this->leaving = true;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(Celeste::NPC::MoveTo(Microsoft::Xna::Framework::Vector2((float)(this->Level->get_Bounds().get_Right() + 16), Celeste::NPC::get_Y()), false, nullptr, false), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void NPC09_Granny_Outside::EndTalking(System::SharedPtr<Celeste::Level> level)
{
    if (this->player != nullptr)
    {
        this->player->StateMachine->set_State(0);
    }
    this->Level->Session->SetFlag(u"granny_outside", true);
    Monocle::Entity::RemoveSelf();
}

NPC09_Granny_Outside::~NPC09_Granny_Outside()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NPC09_Granny_Outside::GetSharedMembers(System::Object::shared_members_type& result) const
{
    NPC::GetSharedMembers(result);
    
    result.Add("Celeste::NPC09_Granny_Outside::Hahaha", this->Hahaha);
    result.Add("Celeste::NPC09_Granny_Outside::LaughSfx", this->LaughSfx);
    result.Add("Celeste::NPC09_Granny_Outside::player", this->player);
}
#endif

} // namespace Celeste
