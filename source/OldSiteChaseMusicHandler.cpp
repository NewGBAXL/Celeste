#include "OldSiteChaseMusicHandler.h"

#include <system/scope_guard.h>
#include <cstdint>

#include "Tags.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/BitTag.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4158591374u, ::Celeste::OldSiteChaseMusicHandler, ThisTypeBaseTypesInfo);

OldSiteChaseMusicHandler::OldSiteChaseMusicHandler()
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::TransitionUpdate) | BitTag::to_Int32(Tags::Global)));
}

void OldSiteChaseMusicHandler::Update()
{
    Monocle::Entity::Update();
    int32_t num = 1150;
    int32_t num2 = 2832;
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr && Audio::CurrentMusic == u"event:/music/lvl2/chase")
    {
        float value = (entity->get_X() - (float)num) / (float)(num2 - num);
        Audio::SetMusicParam(u"escape", value);
    }
}

OldSiteChaseMusicHandler::~OldSiteChaseMusicHandler()
{
}

} // namespace Celeste
