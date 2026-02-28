#include "AltMusicTrigger.h"

#include <system/scope_guard.h>

#include "SFX.h"
#include "EntityData.h"
#include "Audio.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(3657736723u, ::Celeste::AltMusicTrigger, ThisTypeBaseTypesInfo);

AltMusicTrigger::AltMusicTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset), ResetOnLeave(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Track = data->Attr(u"track", u"");
    this->ResetOnLeave = data->Bool(u"resetOnLeave", true);
}

void AltMusicTrigger::OnEnter(System::SharedPtr<Player> player)
{
    Audio::SetAltMusic(SFX::EventnameByHandle(this->Track));
}

void AltMusicTrigger::OnLeave(System::SharedPtr<Player> player)
{
    if (this->ResetOnLeave)
    {
        Audio::SetAltMusic(nullptr);
    }
}

AltMusicTrigger::~AltMusicTrigger()
{
}

} // namespace Celeste
