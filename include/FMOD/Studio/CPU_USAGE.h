#pragma once

#include <system/object.h>

namespace FMOD {

namespace Studio {

// Token: 0x020000BC RID: 188
class CPU_USAGE : public System::Object, public System::Details::BoxableObjectBase
{
    typedef CPU_USAGE ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float dspusage;
    float streamusage;
    float geometryusage;
    float updateusage;
    float studiousage;
    
    CPU_USAGE();
    
};

} // namespace Studio
} // namespace FMOD


