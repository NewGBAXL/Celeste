#include "OshiroLobbyBell.h"

#include <system/scope_guard.h>

#include "TalkComponent.h"
#include "Player.h"
#include "NPC03_Oshiro_Lobby.h"
#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "FMOD/Studio/EventInstance.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3636442190u, ::Celeste::OshiroLobbyBell, ThisTypeBaseTypesInfo);

OshiroLobbyBell::OshiroLobbyBell(Microsoft::Xna::Framework::Vector2 position) : Entity(position)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->talker = System::MakeObject<TalkComponent>(Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16), Microsoft::Xna::Framework::Vector2(0.f, -24.f), static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&OshiroLobbyBell::OnTalk, this)), nullptr));
    this->talker->Enabled = false;
}

void OshiroLobbyBell::OnTalk(System::SharedPtr<Player> player)
{
    Audio::Play(u"event:/game/03_resort/deskbell_again", this->Position);
}

void OshiroLobbyBell::Update()
{
    if (!this->talker->Enabled && Monocle::Entity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<NPC03_Oshiro_Lobby> >() == nullptr)
    {
        this->talker->Enabled = true;
    }
    Monocle::Entity::Update();
}

OshiroLobbyBell::~OshiroLobbyBell()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OshiroLobbyBell::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::OshiroLobbyBell::talker", this->talker);
}
#endif

} // namespace Celeste
