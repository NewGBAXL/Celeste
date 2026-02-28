#pragma once

#include <system/object.h>
#include <cstdint>

namespace FMOD {

namespace Studio {

// Token: 0x020000BA RID: 186
class TIMELINE_BEAT_PROPERTIES : public System::Object, public System::Details::BoxableObjectBase
{
    typedef TIMELINE_BEAT_PROPERTIES ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t bar;
    int32_t beat;
    int32_t position;
    float tempo;
    int32_t timesignatureupper;
    int32_t timesignaturelower;
    
    TIMELINE_BEAT_PROPERTIES();
    
};

} // namespace Studio
} // namespace FMOD


