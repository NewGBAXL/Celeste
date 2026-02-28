#include "FMOD/Reverb3D.h"

#include "FMOD/VECTOR.h"
#include "FMOD/REVERB_PROPERTIES.h"
#include "FMOD/RESULT.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(3378483711u, ::FMOD::Reverb3D, ThisTypeBaseTypesInfo);

RESULT Reverb3D::release()
{
    RESULT result = Reverb3D::FMOD_Reverb3D_Release(FMOD::HandleBase::getRaw());
    if (result == FMOD::RESULT::OK)
    {
        this->rawPtr = IntPtrZero;
    }
    return result;
}

RESULT Reverb3D::set3DAttributes(VECTOR& position, float mindistance, float maxdistance)
{
    return Reverb3D::FMOD_Reverb3D_Set3DAttributes(this->rawPtr, System::Ref(position), mindistance, maxdistance);
}

RESULT Reverb3D::get3DAttributes(VECTOR& position, float& mindistance, float& maxdistance)
{
    return Reverb3D::FMOD_Reverb3D_Get3DAttributes(this->rawPtr, System::Ref(position), System::Ref(mindistance), System::Ref(maxdistance));
}

RESULT Reverb3D::setProperties(REVERB_PROPERTIES& properties)
{
    return Reverb3D::FMOD_Reverb3D_SetProperties(this->rawPtr, System::Ref(properties));
}

RESULT Reverb3D::getProperties(REVERB_PROPERTIES& properties)
{
    return Reverb3D::FMOD_Reverb3D_GetProperties(this->rawPtr, System::Ref(properties));
}

RESULT Reverb3D::setActive(bool active)
{
    return Reverb3D::FMOD_Reverb3D_SetActive(this->rawPtr, active);
}

RESULT Reverb3D::getActive(bool& active)
{
    return Reverb3D::FMOD_Reverb3D_GetActive(this->rawPtr, active);
}

RESULT Reverb3D::setUserData(IntPtr userdata)
{
    return Reverb3D::FMOD_Reverb3D_SetUserData(this->rawPtr, userdata);
}

RESULT Reverb3D::getUserData(IntPtr& userdata)
{
    return Reverb3D::FMOD_Reverb3D_GetUserData(this->rawPtr, userdata);
}

RESULT Reverb3D::FMOD_Reverb3D_Release(IntPtr reverb)
{
}

RESULT Reverb3D::FMOD_Reverb3D_Set3DAttributes(IntPtr reverb, VECTOR& position, float mindistance, float maxdistance)
{
}

RESULT Reverb3D::FMOD_Reverb3D_Get3DAttributes(IntPtr reverb, VECTOR& position, float& mindistance, float& maxdistance)
{
}

RESULT Reverb3D::FMOD_Reverb3D_SetProperties(IntPtr reverb, REVERB_PROPERTIES& properties)
{
}

RESULT Reverb3D::FMOD_Reverb3D_GetProperties(IntPtr reverb, REVERB_PROPERTIES& properties)
{
}

RESULT Reverb3D::FMOD_Reverb3D_SetActive(IntPtr reverb, bool active)
{
}

RESULT Reverb3D::FMOD_Reverb3D_GetActive(IntPtr reverb, bool& active)
{
}

RESULT Reverb3D::FMOD_Reverb3D_SetUserData(IntPtr reverb, IntPtr userdata)
{
}

RESULT Reverb3D::FMOD_Reverb3D_GetUserData(IntPtr reverb, IntPtr& userdata)
{
}

Reverb3D::Reverb3D(IntPtr raw) : HandleBase(raw)
{
}

} // namespace FMOD
