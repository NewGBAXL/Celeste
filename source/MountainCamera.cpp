#include "MountainCamera.h"

#include <system/scope_guard.h>
#include <system/default.h>

#include "Monocle/QuaternionExt.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3283318811u, ::Celeste::MountainCamera, ThisTypeBaseTypesInfo);

MountainCamera::MountainCamera(Microsoft::Xna::Framework::Vector3 pos, Microsoft::Xna::Framework::Vector3 target)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    (*this).Position = pos;
    (*this).Target = target;
    (*this).Rotation = QuaternionExt::LookAt(System::Default<Microsoft::Xna::Framework::Quaternion>(), (*this).Position, (*this).Target, Microsoft::Xna::Framework::Vector3::get_Up());
}

void MountainCamera::LookAt(Microsoft::Xna::Framework::Vector3 pos)
{
    (*this).Target = pos;
    (*this).Rotation = QuaternionExt::LookAt(System::Default<Microsoft::Xna::Framework::Quaternion>(), (*this).Position, (*this).Target, Microsoft::Xna::Framework::Vector3::get_Up());
}

MountainCamera::MountainCamera()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MountainCamera::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::MountainCamera::Position", this->Position);
    result.Add("Celeste::MountainCamera::Target", this->Target);
    result.Add("Celeste::MountainCamera::Rotation", this->Rotation);
}
#endif

} // namespace Celeste
