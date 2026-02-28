#include "MusicTrigger.h"

#include <system/scope_guard.h>

#include "SFX.h"
#include "Session.h"
#include "Monocle/Entity.h"
#include "Level.h"
#include "EntityData.h"
#include "AudioTrackState.h"
#include "AudioState.h"
#include "Audio.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(672556060u, ::Celeste::MusicTrigger, ThisTypeBaseTypesInfo);

MusicTrigger::MusicTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset), SetInSession(false), ResetOnLeave(false), Progress(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Track = data->Attr(u"track", u"");
    this->ResetOnLeave = data->Bool(u"resetOnLeave", true);
    this->Progress = data->Int(u"progress", 0);
}

void MusicTrigger::OnEnter(System::SharedPtr<Player> player)
{
    if (this->ResetOnLeave)
    {
        this->oldTrack = Audio::CurrentMusic;
    }
    System::SharedPtr<Session> session = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session;
    session->Audio->Music->set_Event(SFX::EventnameByHandle(this->Track));
    if (this->Progress != 0)
    {
        session->Audio->Music->set_Progress(this->Progress);
    }
    session->Audio->Apply(false);
}

void MusicTrigger::OnLeave(System::SharedPtr<Player> player)
{
    if (this->ResetOnLeave)
    {
        System::SharedPtr<Session> session = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session;
        session->Audio->Music->set_Event(this->oldTrack);
        session->Audio->Apply(false);
    }
}

MusicTrigger::~MusicTrigger()
{
}

} // namespace Celeste
