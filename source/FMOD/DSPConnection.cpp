#include "FMOD/DSPConnection.h"

#include "FMOD/RESULT.h"
#include "FMOD/DSPCONNECTION_TYPE.h"
#include "FMOD/DSP.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(3554393891u, ::FMOD::DSPConnection, ThisTypeBaseTypesInfo);

RESULT DSPConnection::getInput(System::SharedPtr<DSP>& input)
{
    input.reset();
    IntPtr raw;
    RESULT result = DSPConnection::FMOD_DSPConnection_GetInput(this->rawPtr, raw);
    input = System::MakeObject<DSP>(raw);
    return result;
}

RESULT DSPConnection::getOutput(System::SharedPtr<DSP>& output)
{
    output.reset();
    IntPtr raw;
    RESULT result = DSPConnection::FMOD_DSPConnection_GetOutput(this->rawPtr, raw);
    output = System::MakeObject<DSP>(raw);
    return result;
}

RESULT DSPConnection::setMix(float volume)
{
    return DSPConnection::FMOD_DSPConnection_SetMix(this->rawPtr, volume);
}

RESULT DSPConnection::getMix(float& volume)
{
    return DSPConnection::FMOD_DSPConnection_GetMix(this->rawPtr, volume);
}

RESULT DSPConnection::setMixMatrix(System::ArrayPtr<float> matrix, int32_t outchannels, int32_t inchannels, int32_t inchannel_hop /* = 0*/)
{
    return DSPConnection::FMOD_DSPConnection_SetMixMatrix(this->rawPtr, matrix, outchannels, inchannels, inchannel_hop);
}

RESULT DSPConnection::getMixMatrix(System::ArrayPtr<float> matrix, int32_t& outchannels, int32_t& inchannels, int32_t inchannel_hop /* = 0*/)
{
    return DSPConnection::FMOD_DSPConnection_GetMixMatrix(this->rawPtr, matrix, outchannels, inchannels, inchannel_hop);
}

RESULT DSPConnection::getType(DSPCONNECTION_TYPE& type)
{
    return DSPConnection::FMOD_DSPConnection_GetType(this->rawPtr, type);
}

RESULT DSPConnection::setUserData(IntPtr userdata)
{
    return DSPConnection::FMOD_DSPConnection_SetUserData(this->rawPtr, userdata);
}

RESULT DSPConnection::getUserData(IntPtr& userdata)
{
    return DSPConnection::FMOD_DSPConnection_GetUserData(this->rawPtr, userdata);
}

RESULT DSPConnection::FMOD_DSPConnection_GetInput(IntPtr dspconnection, IntPtr& input)
{
}

RESULT DSPConnection::FMOD_DSPConnection_GetOutput(IntPtr dspconnection, IntPtr& output)
{
}

RESULT DSPConnection::FMOD_DSPConnection_SetMix(IntPtr dspconnection, float volume)
{
}

RESULT DSPConnection::FMOD_DSPConnection_GetMix(IntPtr dspconnection, float& volume)
{
}

RESULT DSPConnection::FMOD_DSPConnection_SetMixMatrix(IntPtr dspconnection, System::ArrayPtr<float> matrix, int32_t outchannels, int32_t inchannels, int32_t inchannel_hop)
{
}

RESULT DSPConnection::FMOD_DSPConnection_GetMixMatrix(IntPtr dspconnection, System::ArrayPtr<float> matrix, int32_t& outchannels, int32_t& inchannels, int32_t inchannel_hop)
{
}

RESULT DSPConnection::FMOD_DSPConnection_GetType(IntPtr dspconnection, DSPCONNECTION_TYPE& type)
{
}

RESULT DSPConnection::FMOD_DSPConnection_SetUserData(IntPtr dspconnection, IntPtr userdata)
{
}

RESULT DSPConnection::FMOD_DSPConnection_GetUserData(IntPtr dspconnection, IntPtr& userdata)
{
}

DSPConnection::DSPConnection(IntPtr raw) : HandleBase(raw)
{
}

} // namespace FMOD
