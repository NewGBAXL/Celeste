#include "NPC05_Theo_Mirror.h"

#include <system/scope_guard.h>

#include "Session.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "MirrorReflection.h"
#include "GFX.h"
#include "CS05_TheoInMirror.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1186163774u, ::Celeste::NPC05_Theo_Mirror, ThisTypeBaseTypesInfo);

NPC05_Theo_Mirror::NPC05_Theo_Mirror(Microsoft::Xna::Framework::Vector2 position) : NPC(position), started(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"theo"));
    this->IdleAnim = u"idle";
    this->MoveAnim = u"walk";
    this->Visible = false;
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<MirrorReflection>(); tmp_0->IgnoreEntityVisible = true; return tmp_0; }());
    this->Sprite->Scale.X = 1.f;
    this->Maxspeed = 48.f;
}

void NPC05_Theo_Mirror::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    if (Celeste::NPC::get_Session()->GetFlag(u"theoInMirror"))
    {
        Monocle::Entity::RemoveSelf();
    }
}

void NPC05_Theo_Mirror::Update()
{
    Celeste::NPC::Update();
    System::SharedPtr<Player> entity = Celeste::NPC::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (!this->started && entity != nullptr && entity->get_X() > Celeste::NPC::get_X() - 64.f)
    {
        this->started = true;
        Celeste::NPC::get_Scene()->Add(System::MakeObject<CS05_TheoInMirror>(System::MakeSharedPtr(this), entity));
    }
}

NPC05_Theo_Mirror::~NPC05_Theo_Mirror()
{
}

} // namespace Celeste
