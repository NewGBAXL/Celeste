#pragma once

#include <system/array.h>
#include <cstdint>

#include "FMOD/HandleBase.h"

namespace FMOD
{
class DSP;
enum class DSPCONNECTION_TYPE;
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000048 RID: 72
class DSPConnection : public HandleBase
{
    typedef DSPConnection ThisType;
    typedef HandleBase BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RESULT getInput(System::SharedPtr<DSP>& input);
    RESULT getOutput(System::SharedPtr<DSP>& output);
    RESULT setMix(float volume);
    RESULT getMix(float& volume);
    RESULT setMixMatrix(System::ArrayPtr<float> matrix, int32_t outchannels, int32_t inchannels, int32_t inchannel_hop = 0);
    RESULT getMixMatrix(System::ArrayPtr<float> matrix, int32_t& outchannels, int32_t& inchannels, int32_t inchannel_hop = 0);
    RESULT getType(DSPCONNECTION_TYPE& type);
    RESULT setUserData(IntPtr userdata);
    RESULT getUserData(IntPtr& userdata);
    
    DSPConnection(IntPtr raw);
    
private:

    static RESULT FMOD_DSPConnection_GetInput(IntPtr dspconnection, IntPtr& input);
    static RESULT FMOD_DSPConnection_GetOutput(IntPtr dspconnection, IntPtr& output);
    static RESULT FMOD_DSPConnection_SetMix(IntPtr dspconnection, float volume);
    static RESULT FMOD_DSPConnection_GetMix(IntPtr dspconnection, float& volume);
    static RESULT FMOD_DSPConnection_SetMixMatrix(IntPtr dspconnection, System::ArrayPtr<float> matrix, int32_t outchannels, int32_t inchannels, int32_t inchannel_hop);
    static RESULT FMOD_DSPConnection_GetMixMatrix(IntPtr dspconnection, System::ArrayPtr<float> matrix, int32_t& outchannels, int32_t& inchannels, int32_t inchannel_hop);
    static RESULT FMOD_DSPConnection_GetType(IntPtr dspconnection, DSPCONNECTION_TYPE& type);
    static RESULT FMOD_DSPConnection_SetUserData(IntPtr dspconnection, IntPtr userdata);
    static RESULT FMOD_DSPConnection_GetUserData(IntPtr dspconnection, IntPtr& userdata);
    
};

} // namespace FMOD


