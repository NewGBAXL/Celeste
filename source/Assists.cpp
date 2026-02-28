#include "Assists.h"

#include "Monocle/Calc.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(917194305u, ::Celeste::Assists, ThisTypeBaseTypesInfo);

Assists Assists::get_Default()
{
    return [&]{ auto tmp_0 = Assists(); tmp_0.GameSpeed = 10; return tmp_0; }();
}

void Assists::EnfornceAssistMode()
{
    (*this).GameSpeed = Calc::Clamp((*this).GameSpeed, 5, 10);
    (*this).MirrorMode = false;
    (*this).ThreeSixtyDashing = false;
    (*this).InvisibleMotion = false;
    (*this).NoGrabbing = false;
    (*this).LowFriction = false;
    (*this).SuperDashing = false;
    (*this).Hiccups = false;
    (*this).PlayAsBadeline = false;
}

Assists::Assists() : GameSpeed(0), Invincible(false), DashMode(((Celeste::Assists::DashModes)0)), DashAssist(false)
    , InfiniteStamina(false), MirrorMode(false), ThreeSixtyDashing(false), InvisibleMotion(false), NoGrabbing(false)
    , LowFriction(false), SuperDashing(false), Hiccups(false), PlayAsBadeline(false)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Assists::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Assists::DashMode", this->DashMode);
}
#endif

} // namespace Celeste
