#pragma once

#include <system/object.h>
#include <cstdint>

namespace FMOD {

// Token: 0x0200001B RID: 27
class CHANNELCONTROL_DSP_INDEX : public System::Object, public System::Details::BoxableObjectBase
{
    typedef CHANNELCONTROL_DSP_INDEX ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const int32_t HEAD;
    static const int32_t FADER;
    static const int32_t TAIL;
    
    CHANNELCONTROL_DSP_INDEX();
    
};

} // namespace FMOD


