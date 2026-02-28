#include "NPC03_Oshiro_Lobby.h"

#include <system/scope_guard.h>

#include "TalkComponent.h"
#include "Settings.h"
#include "Session.h"
#include "Player.h"
#include "OshiroSprite.h"
#include "OshiroLobbyBell.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Atlas.h"
#include "GFX.h"
#include "CS03_OshiroLobby.h"
#include "AudioTrackState.h"
#include "AudioState.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1023205053u, ::Celeste::NPC03_Oshiro_Lobby, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> NPC03_Oshiro_Lobby::P_AppearSpark;

NPC03_Oshiro_Lobby::NPC03_Oshiro_Lobby(Microsoft::Xna::Framework::Vector2 position) : NPC(position), startX(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = System::MakeObject<OshiroSprite>(-1));
    this->Sprite->Visible = false;
    System::SharedPtr<MTexture> texture = GFX::Gui->idx_get(u"hover/resort");
    if (GFX::Gui->Has(System::String(u"hover/resort_") + Settings::Instance->Language))
    {
        texture = GFX::Gui->idx_get(System::String(u"hover/resort_") + Settings::Instance->Language);
    }
    Monocle::Entity::Add(this->Talker = System::MakeObject<TalkComponent>(Microsoft::Xna::Framework::Rectangle(-30, -16, 42, 32), Microsoft::Xna::Framework::Vector2(-12.f, -24.f), static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&NPC03_Oshiro_Lobby::OnTalk, this)), [&]{ auto tmp_0 = System::MakeObject<TalkComponent::HoverDisplay>(); tmp_0->Texture = texture; tmp_0->InputPosition = Microsoft::Xna::Framework::Vector2(0.f, -75.f); tmp_0->SfxIn = u"event:/ui/game/hotspot_note_in"; tmp_0->SfxOut = u"event:/ui/game/hotspot_note_out"; return tmp_0; }()));
    this->Talker->PlayerMustBeFacing = false;
    this->MoveAnim = u"move";
    this->IdleAnim = u"idle";
    Celeste::NPC::set_Depth(9001);
}

void NPC03_Oshiro_Lobby::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    if (Celeste::NPC::get_Session()->GetFlag(u"oshiro_resort_talked_1"))
    {
        Celeste::NPC::get_Session()->Audio->Music->set_Event(u"event:/music/lvl3/explore");
        Celeste::NPC::get_Session()->Audio->Music->set_Progress(1);
        Celeste::NPC::get_Session()->Audio->Apply(false);
        Monocle::Entity::RemoveSelf();
    }
    else
    {
        Celeste::NPC::get_Session()->Audio->Music->set_Event(nullptr);
        Celeste::NPC::get_Session()->Audio->Apply(false);
    }
    scene->Add(System::MakeObject<OshiroLobbyBell>(Microsoft::Xna::Framework::Vector2(Celeste::NPC::get_X() - 14.f, Celeste::NPC::get_Y())));
    this->startX = this->Position.X;
}

void NPC03_Oshiro_Lobby::OnTalk(System::SharedPtr<Player> player)
{
    Celeste::NPC::get_Scene()->Add(System::MakeObject<CS03_OshiroLobby>(player, System::MakeSharedPtr(this)));
    this->Talker->Enabled = false;
}

void NPC03_Oshiro_Lobby::Update()
{
    Celeste::NPC::Update();
    if (Celeste::NPC::get_X() >= this->startX + 12.f)
    {
        Celeste::NPC::set_Depth(1000);
    }
}

NPC03_Oshiro_Lobby::~NPC03_Oshiro_Lobby()
{
}

} // namespace Celeste
