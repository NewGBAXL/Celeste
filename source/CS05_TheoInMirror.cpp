#include "CS05_TheoInMirror.h"

#include <system/nullable.h>
#include <system/multicast_delegate.h>
#include <system/collections/ienumerator_ng.h>

#include "Solid.h"
#include "Player.h"
#include "NPC.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "CollisionData.h"

namespace Celeste
{
using Collision = System::MulticastDelegate<void(Celeste::CollisionData)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1256428707u, ::Celeste::CS05_TheoInMirror, ThisTypeBaseTypesInfo);

const System::String CS05_TheoInMirror::Flag = u"theoInMirror";

CS05_TheoInMirror::CS05_TheoInMirror(System::SharedPtr<NPC> theo, System::SharedPtr<Player> player)
    : CutsceneEntity(true, false), playerFinalX(0)
{
    this->theo = theo;
    this->player = player;
    this->playerFinalX = (int32_t)theo->Position.X + 24;
}

void CS05_TheoInMirror::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS05_TheoInMirror::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.theo.X - 16f, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->theo->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("ch5_theo_mirror", new Func<IEnumerator>[0]);
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->theo->MoveTo(this->theo->Position + Microsoft::Xna::Framework::Vector2(64.f, 0.f), false, nullptr, false), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact (this.playerFinalX, false, 1f, false);
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS05_TheoInMirror::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(0);
    this->player->set_X((float)this->playerFinalX);
    this->player->MoveV(200.f, static_cast<Collision>(nullptr), nullptr);
    this->player->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    Celeste::CutsceneEntity::get_Scene()->Remove(this->theo);
    level->Session->SetFlag(u"theoInMirror", true);
}

CS05_TheoInMirror::~CS05_TheoInMirror()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS05_TheoInMirror::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS05_TheoInMirror::theo", this->theo);
    result.Add("Celeste::CS05_TheoInMirror::player", this->player);
}
#endif

} // namespace Celeste
