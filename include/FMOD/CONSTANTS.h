#pragma once

#include <system/object.h>
#include <cstdint>

namespace FMOD {

// Token: 0x02000004 RID: 4
class CONSTANTS : public System::Object
{
    typedef CONSTANTS ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const int32_t MAX_CHANNEL_WIDTH;
    static const int32_t MAX_LISTENERS;
    static const int32_t REVERB_MAXINSTANCES;
    static const int32_t MAX_SYSTEMS;
    
};

} // namespace FMOD


