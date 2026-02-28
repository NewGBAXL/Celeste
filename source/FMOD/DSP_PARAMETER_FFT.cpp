#include "FMOD/DSP_PARAMETER_FFT.h"

#include <system/runtime/interop_services/marshal.h>

namespace FMOD {

RTTI_INFO_IMPL_HASH(3078317028u, ::FMOD::DSP_PARAMETER_FFT, ThisTypeBaseTypesInfo);

System::ArrayPtr<System::ArrayPtr<float>> DSP_PARAMETER_FFT::get_spectrum()
{
    System::ArrayPtr<System::ArrayPtr<float>> array = System::MakeArray<System::ArrayPtr<float>>((*this).numchannels);
    for (int32_t i = 0; i < (*this).numchannels; i++)
    {
        array[i] = System::MakeArray<float>((*this).length, 0.0f);
        System::Runtime::InteropServices::Marshal::Copy((*this).spectrum_internal[i], array[i], 0, (*this).length);
    }
    return array;
}

DSP_PARAMETER_FFT::DSP_PARAMETER_FFT() : length(0), numchannels(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DSP_PARAMETER_FFT::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::DSP_PARAMETER_FFT::spectrum_internal", this->spectrum_internal);
}
#endif

} // namespace FMOD
