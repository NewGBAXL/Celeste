#pragma once

#include <system/object.h>
#include <cstdint>

namespace FMOD {

// Token: 0x02000037 RID: 55
class PORT_INDEX : public System::Object, public System::Details::BoxableObjectBase
{
    typedef PORT_INDEX ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const uint64_t NONE;
    
    PORT_INDEX();
    
};

} // namespace FMOD


