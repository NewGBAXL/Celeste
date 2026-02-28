#include "Tags.h"

#include <system/string.h>

#include "Monocle/BitTag.h"


using namespace Monocle;
namespace Celeste {

System::SharedPtr<Monocle::BitTag> Tags::PauseUpdate;
System::SharedPtr<Monocle::BitTag> Tags::FrozenUpdate;
System::SharedPtr<Monocle::BitTag> Tags::TransitionUpdate;
System::SharedPtr<Monocle::BitTag> Tags::HUD;
System::SharedPtr<Monocle::BitTag> Tags::Persistent;
System::SharedPtr<Monocle::BitTag> Tags::Global;

void Tags::Initialize()
{
    Tags::PauseUpdate = System::MakeObject<BitTag>(u"pauseUpdate");
    Tags::FrozenUpdate = System::MakeObject<BitTag>(u"frozenUpdate");
    Tags::TransitionUpdate = System::MakeObject<BitTag>(u"transitionUpdate");
    Tags::HUD = System::MakeObject<BitTag>(u"hud");
    Tags::Persistent = System::MakeObject<BitTag>(u"persistent");
    Tags::Global = System::MakeObject<BitTag>(u"global");
}

} // namespace Celeste
