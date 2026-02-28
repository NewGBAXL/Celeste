#pragma once

#include <system/object.h>

namespace FMOD
{
class REVERB_PROPERTIES;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200003A RID: 58
class PRESET : public System::Object
{
    typedef PRESET ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static REVERB_PROPERTIES OFF();
    static REVERB_PROPERTIES GENERIC();
    static REVERB_PROPERTIES PADDEDCELL();
    static REVERB_PROPERTIES ROOM();
    static REVERB_PROPERTIES BATHROOM();
    static REVERB_PROPERTIES LIVINGROOM();
    static REVERB_PROPERTIES STONEROOM();
    static REVERB_PROPERTIES AUDITORIUM();
    static REVERB_PROPERTIES CONCERTHALL();
    static REVERB_PROPERTIES CAVE();
    static REVERB_PROPERTIES ARENA();
    static REVERB_PROPERTIES HANGAR();
    static REVERB_PROPERTIES CARPETTEDHALLWAY();
    static REVERB_PROPERTIES HALLWAY();
    static REVERB_PROPERTIES STONECORRIDOR();
    static REVERB_PROPERTIES ALLEY();
    static REVERB_PROPERTIES FOREST();
    static REVERB_PROPERTIES CITY();
    static REVERB_PROPERTIES MOUNTAINS();
    static REVERB_PROPERTIES QUARRY();
    static REVERB_PROPERTIES PLAIN();
    static REVERB_PROPERTIES PARKINGLOT();
    static REVERB_PROPERTIES SEWERPIPE();
    static REVERB_PROPERTIES UNDERWATER();
    
};

} // namespace FMOD


