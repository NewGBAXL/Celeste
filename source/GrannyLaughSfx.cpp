#include "GrannyLaughSfx.h"

#include <system/string.h>
#include <cstdint>

#include "Monocle/Sprite.h"
#include "Monocle/Entity.h"
#include "FMOD/Studio/EventInstance.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3086979792u, ::Celeste::GrannyLaughSfx, ThisTypeBaseTypesInfo);

GrannyLaughSfx::GrannyLaughSfx(System::SharedPtr<Monocle::Sprite> sprite) : Component(true, false), FirstPlay(false)
    , ready(true)
{
    this->sprite = sprite;
}

void GrannyLaughSfx::Update()
{
    if (this->sprite->get_CurrentAnimationID() == u"laugh" && this->sprite->get_CurrentAnimationFrame() == 0 && this->ready)
    {
        if (this->FirstPlay)
        {
            Audio::Play(u"event:/char/granny/laugh_firstphrase", Monocle::Component::get_Entity()->Position);
        }
        else
        {
            Audio::Play(u"event:/char/granny/laugh_oneha", Monocle::Component::get_Entity()->Position);
        }
        this->ready = false;
    }
    if (!this->FirstPlay && (this->sprite->get_CurrentAnimationID() != u"laugh" || this->sprite->get_CurrentAnimationFrame() > 0))
    {
        this->ready = true;
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void GrannyLaughSfx::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::GrannyLaughSfx::sprite", this->sprite);
}
#endif

} // namespace Celeste
