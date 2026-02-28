#include "CS05_SaveTheo.h"

#include <system/nullable.h>
#include <system/multicast_delegate.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>

#include "TheoCrystalPedestal.h"
#include "TheoCrystal.h"
#include "Solid.h"
#include "SaveData.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerSpriteMode.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "Monocle/VirtualIntegerAxis.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Scene.h"
#include "Monocle/MInput.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "Leader.h"
#include "Input.h"
#include "Follower.h"
#include "Facings.h"
#include "CollisionData.h"
#include "Assists.h"

namespace Celeste
{
using Collision = System::MulticastDelegate<void(Celeste::CollisionData)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2760385884u, ::Celeste::CS05_SaveTheo, ThisTypeBaseTypesInfo);

const System::String CS05_SaveTheo::Flag = u"foundTheoInCrystal";

CS05_SaveTheo::CS05_SaveTheo(System::SharedPtr<Player> player) : CutsceneEntity(true, false), wasDashAssistOn(false)
{
    this->player = player;
}

void CS05_SaveTheo::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    this->theo = level->get_Tracker()->GetEntity<System::SharedPtr<TheoCrystal> >();
    this->playerEndPosition = this->theo->Position + Microsoft::Xna::Framework::Vector2(-24.f, 0.f);
    this->wasDashAssistOn = SaveData::Instance->Assists.DashAssist;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS05_SaveTheo::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    this->player->ForceCameraUpdate = true;
    level->Session->Audio->Music->Layer(6, 0.f);
    level->Session->Audio->Apply(false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.theo.X - 18f, false, 1f, false);
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("ch5_found_theo", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.TryToBreakCrystal)
    });
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS05_SaveTheo::TryToBreakCrystal()
{
    Celeste::CutsceneEntity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<TheoCrystalPedestal> >()->Collidable = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.theo.X, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomTo (new Vector2 (160f, 90f), 2f, 0.5f);
    
    this->player->DummyAutoAnimate = false;
    this->player->Sprite->Play(u"lookUp", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->wasDashAssistOn = SaveData::Instance->Assists.DashAssist;
    SaveData::Instance->Assists.DashAssist = false;
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    MInput::Disabled = true;
    this->player->OverrideDashDirection = System::Nullable<Microsoft::Xna::Framework::Vector2>(Microsoft::Xna::Framework::Vector2(0.f, -1.f));
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(this->player->StartDash());
    this->player->Dashes = 0;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    while (!this->player->OnGround(1) || this->player->Speed.Y < 0.f)
    {
        this->player->Dashes = 0;
        Input::MoveY->Value = -1;
        Input::MoveX->Value = 0;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->OverrideDashDirection.reset();
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    MInput::Disabled = false;
    this->player->DummyAutoAnimate = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.playerEndPosition.X, true, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS05_SaveTheo::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    SaveData::Instance->Assists.DashAssist = this->wasDashAssistOn;
    this->player->Position = this->playerEndPosition;
    while (!this->player->OnGround(1))
    {
        this->player->MoveV(1.f, static_cast<Collision>(nullptr), nullptr);
    }
    level->Camera->Position = this->player->get_CameraTarget();
    level->Session->SetFlag(u"foundTheoInCrystal", true);
    level->ResetZoom();
    level->Session->Audio->Music->Layer(6, 1.f);
    level->Session->Audio->Apply(false);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Follower>>> list = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Follower>>>(this->player->Leader->Followers);
    this->player->RemoveSelf();
    level->Add(this->player = System::MakeObject<Player>(this->player->Position, this->player->DefaultSpriteMode));
    
    {
        auto follower_enumerator = (list)->GetEnumerator();
        while (follower_enumerator->MoveNext())
        {
            auto&& follower = follower_enumerator->get_Current();
            
            this->player->Leader->Followers->Add(follower);
            follower->Leader = this->player->Leader;
        }
    }
    this->player->Facing = Celeste::Facings::Right;
    this->player->IntroType = Celeste::Player::IntroTypes::None;
    System::SharedPtr<TheoCrystalPedestal> theoCrystalPedestal = Celeste::CutsceneEntity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<TheoCrystalPedestal> >();
    theoCrystalPedestal->Collidable = false;
    theoCrystalPedestal->DroppedTheo = true;
    this->theo->set_Depth(100);
    this->theo->OnPedestal = false;
    this->theo->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    while (!this->theo->OnGround(1))
    {
        this->theo->MoveV(1.f, static_cast<Collision>(nullptr), nullptr);
    }
}

CS05_SaveTheo::~CS05_SaveTheo()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS05_SaveTheo::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS05_SaveTheo::player", this->player);
    result.Add("Celeste::CS05_SaveTheo::theo", this->theo);
    result.Add("Celeste::CS05_SaveTheo::playerEndPosition", this->playerEndPosition);
}
#endif

} // namespace Celeste
