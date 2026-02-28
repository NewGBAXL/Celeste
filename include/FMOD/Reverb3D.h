#pragma once

#include "FMOD/HandleBase.h"

namespace FMOD
{
enum class RESULT;
class REVERB_PROPERTIES;
class VECTOR;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200004A RID: 74
class Reverb3D : public HandleBase
{
    typedef Reverb3D ThisType;
    typedef HandleBase BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RESULT release();
    RESULT set3DAttributes(VECTOR& position, float mindistance, float maxdistance);
    RESULT get3DAttributes(VECTOR& position, float& mindistance, float& maxdistance);
    RESULT setProperties(REVERB_PROPERTIES& properties);
    RESULT getProperties(REVERB_PROPERTIES& properties);
    RESULT setActive(bool active);
    RESULT getActive(bool& active);
    RESULT setUserData(IntPtr userdata);
    RESULT getUserData(IntPtr& userdata);
    
    Reverb3D(IntPtr raw);
    
private:

    static RESULT FMOD_Reverb3D_Release(IntPtr reverb);
    static RESULT FMOD_Reverb3D_Set3DAttributes(IntPtr reverb, VECTOR& position, float mindistance, float maxdistance);
    static RESULT FMOD_Reverb3D_Get3DAttributes(IntPtr reverb, VECTOR& position, float& mindistance, float& maxdistance);
    static RESULT FMOD_Reverb3D_SetProperties(IntPtr reverb, REVERB_PROPERTIES& properties);
    static RESULT FMOD_Reverb3D_GetProperties(IntPtr reverb, REVERB_PROPERTIES& properties);
    static RESULT FMOD_Reverb3D_SetActive(IntPtr reverb, bool active);
    static RESULT FMOD_Reverb3D_GetActive(IntPtr reverb, bool& active);
    static RESULT FMOD_Reverb3D_SetUserData(IntPtr reverb, IntPtr userdata);
    static RESULT FMOD_Reverb3D_GetUserData(IntPtr reverb, IntPtr& userdata);
    
};

} // namespace FMOD


