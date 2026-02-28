#pragma once

#include <system/object.h>
#include <cstdint>

namespace FMOD {

namespace Studio {

// Token: 0x020000BB RID: 187
class ADVANCEDSETTINGS : public System::Object, public System::Details::BoxableObjectBase
{
    typedef ADVANCEDSETTINGS ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t cbsize;
    int32_t commandqueuesize;
    int32_t handleinitialsize;
    int32_t studioupdateperiod;
    int32_t idlesampledatapoolsize;
    int32_t streamingscheduledelay;
    
    ADVANCEDSETTINGS();
    
};

} // namespace Studio
} // namespace FMOD


