#pragma once

#include <system/object.h>
#include <cstdint>

namespace FMOD {

namespace Studio {

// Token: 0x020000BD RID: 189
class BUFFER_INFO : public System::Object, public System::Details::BoxableObjectBase
{
    typedef BUFFER_INFO ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t currentusage;
    int32_t peakusage;
    int32_t capacity;
    int32_t stallcount;
    float stalltime;
    
    BUFFER_INFO();
    
};

} // namespace Studio
} // namespace FMOD


