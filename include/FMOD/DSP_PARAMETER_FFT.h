#pragma once

#include <system/array.h>
#include <cstdint>

namespace FMOD {

// Token: 0x02000084 RID: 132
class DSP_PARAMETER_FFT : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_PARAMETER_FFT ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::ArrayPtr<System::ArrayPtr<float>> get_spectrum();
    
    int32_t length;
    int32_t numchannels;
    
    DSP_PARAMETER_FFT();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::ArrayPtr<IntPtr> spectrum_internal;
    
};

} // namespace FMOD


