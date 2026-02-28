#pragma once

#include <system/array.h>
#include <cstdint>

namespace FMOD {

// Token: 0x0200008A RID: 138
class DSP_METERING_INFO : public System::Object
{
    typedef DSP_METERING_INFO ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t numsamples;
    System::ArrayPtr<float> peaklevel;
    System::ArrayPtr<float> rmslevel;
    int16_t numchannels;
    
    DSP_METERING_INFO();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace FMOD


