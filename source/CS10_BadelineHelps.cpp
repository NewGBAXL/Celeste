#include "CS10_BadelineHelps.h"

#include <system/scope_guard.h>
#include <system/multicast_delegate.h>
#include <system/collections/ienumerator_ng.h>

#include "Solid.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "CollisionData.h"
#include "CassetteBlockManager.h"
#include "BadelineDummy.h"
#include "Audio.h"

namespace Celeste
{
using Collision = System::MulticastDelegate<void(Celeste::CollisionData)>;
} // namespace Celeste


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1476039863u, ::Celeste::CS10_BadelineHelps, ThisTypeBaseTypesInfo);

const System::String CS10_BadelineHelps::Flag = u"badeline_helps";

CS10_BadelineHelps::CS10_BadelineHelps(System::SharedPtr<Player> player) : CutsceneEntity(true, false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::CutsceneEntity::set_Depth(-8500);
    this->player = player;
}

void CS10_BadelineHelps::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS10_BadelineHelps::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    Microsoft::Xna::Framework::Vector2 spawn = level->GetSpawnPoint(this->player->Position);
    this->player->Dashes = 2;
    this->player->StateMachine->set_State(11);
    this->player->DummyGravity = false;
    this->entrySfx = Audio::Play(u"event:/new_content/char/madeline/screenentry_stubborn", this->player->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.MoonLanding (spawn);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return level.ZoomTo (new Vector2 (spawn.X - level.Camera.X, 134f), 2f, 0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.BadelineAppears ();
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH9_HELPING_HAND", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.MadelineFacesAway),
    	new Func<IEnumerator> (this.MadelineFacesBadeline),
    	new Func<IEnumerator> (this.MadelineStepsForwards)
    });
    
    if (this->badeline != nullptr)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.BadelineVanishes ();
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return level.ZoomBack (0.5f);
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_BadelineHelps::BadelineAppears()
{
    this->StartMusic();
    Audio::Play(u"event:/char/badeline/maddy_split", this->player->Position);
    this->Level->Add(this->badeline = System::MakeObject<BadelineDummy>(this->player->get_Center()));
    this->Level->Displacement->AddBurst(this->badeline->get_Center(), 0.5f, 8.f, 32.f, 0.5f, nullptr, nullptr);
    this->player->Dashes = 1;
    this->badeline->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.badeline.FloatTo (this.player.Center + new Vector2 (18f, -10f), new int? (-1), false, false, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_BadelineHelps::MadelineFacesAway()
{
    this->Level->NextColorGrade(u"feelingdown", 0.1f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.player.X - 16f, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_BadelineHelps::MadelineFacesBadeline()
{
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_BadelineHelps::MadelineStepsForwards()
{
    Microsoft::Xna::Framework::Vector2 spawnPoint = this->Level->GetSpawnPoint(this->player->Position);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->player->DummyWalkToExact((int32_t)spawnPoint.X, false, 1.f, false), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.badeline.FloatTo (this.badeline.Position + new Vector2 (20f, 0f), null, false, false, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_BadelineHelps::BadelineVanishes()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->badeline->Vanish();
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    this->badeline.reset();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS10_BadelineHelps::StartMusic()
{
    if (this->Level->Session->Audio->Music->Event != u"event:/new_content/music/lvl10/cassette_rooms")
    {
        int32_t num = 0;
        System::SharedPtr<CassetteBlockManager> entity = this->Level->get_Tracker()->GetEntity<System::SharedPtr<CassetteBlockManager> >();
        if (entity != nullptr)
        {
            num = entity->GetSixteenthNote();
        }
        this->Level->Session->Audio->Music->Event = u"event:/new_content/music/lvl10/cassette_rooms";
        this->Level->Session->Audio->Music->Param(u"sixteenth_note", (float)num);
        this->Level->Session->Audio->Apply(true);
        this->Level->Session->Audio->Music->Param(u"sixteenth_note", 7.f);
    }
}

void CS10_BadelineHelps::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->Level->Session->Inventory->Dashes = 1;
    this->player->Dashes = 1;
    this->player->set_Depth(0);
    this->player->Dashes = 1;
    this->player->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->player->Position = level->GetSpawnPoint(this->player->Position);
    this->player->Position -= Microsoft::Xna::Framework::Vector2::get_UnitY() * 12.f;
    this->player->MoveVExact(100, static_cast<Collision>(nullptr), nullptr);
    this->player->Active = true;
    this->player->Visible = true;
    this->player->StateMachine->set_State(0);
    if (this->badeline != nullptr)
    {
        this->badeline->RemoveSelf();
    }
    level->ResetZoom();
    level->Session->SetFlag(u"badeline_helps", true);
    if (this->WasSkipped)
    {
        Audio::Stop(this->entrySfx, true);
        this->StartMusic();
        level->SnapColorGrade(u"feelingdown");
    }
}

CS10_BadelineHelps::~CS10_BadelineHelps()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS10_BadelineHelps::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS10_BadelineHelps::player", this->player);
    result.Add("Celeste::CS10_BadelineHelps::badeline", this->badeline);
    result.Add("Celeste::CS10_BadelineHelps::entrySfx", this->entrySfx);
}
#endif

} // namespace Celeste
