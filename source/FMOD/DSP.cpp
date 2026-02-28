#include "FMOD/DSP.h"

#include <system/type_info.h>
#include <system/text/string_builder.h>
#include <system/runtime/interop_services/marshal.h>
#include <system/object_ext.h>
#include <system/default.h>

#include "FMOD/System_.h"
#include "FMOD/StringMarshalHelper.h"
#include "FMOD/SPEAKERMODE.h"
#include "FMOD/RESULT.h"
#include "FMOD/DSPConnection.h"
#include "FMOD/DSP_TYPE.h"
#include "FMOD/DSP_PARAMETER_DESC.h"
#include "FMOD/DSP_METERING_INFO.h"
#include "FMOD/CHANNELMASK.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(3494763973u, ::FMOD::DSP, ThisTypeBaseTypesInfo);

RESULT DSP::release()
{
    RESULT result = DSP::FMOD_DSP_Release(FMOD::HandleBase::getRaw());
    if (result == FMOD::RESULT::OK)
    {
        this->rawPtr = IntPtrZero;
    }
    return result;
}

RESULT DSP::getSystemObject(System::SharedPtr<System>& system)
{
    system.reset();
    IntPtr raw;
    RESULT result = DSP::FMOD_DSP_GetSystemObject(this->rawPtr, raw);
    system = System::MakeObject<System>(raw);
    return result;
}

RESULT DSP::addInput(System::SharedPtr<DSP> target, System::SharedPtr<DSPConnection>& connection, DSPCONNECTION_TYPE type /* = FMOD::DSPCONNECTION_TYPE::STANDARD*/)
{
    connection.reset();
    IntPtr raw;
    RESULT result = DSP::FMOD_DSP_AddInput(this->rawPtr, target->getRaw(), raw, type);
    connection = System::MakeObject<DSPConnection>(raw);
    return result;
}

RESULT DSP::disconnectFrom(System::SharedPtr<DSP> target, System::SharedPtr<DSPConnection> connection /* = nullptr*/)
{
    return DSP::FMOD_DSP_DisconnectFrom(this->rawPtr, target->getRaw(), (connection != nullptr) ? connection->getRaw() : ((IntPtr)0));
}

RESULT DSP::disconnectAll(bool inputs, bool outputs)
{
    return DSP::FMOD_DSP_DisconnectAll(this->rawPtr, inputs, outputs);
}

RESULT DSP::getNumInputs(int32_t& numinputs)
{
    return DSP::FMOD_DSP_GetNumInputs(this->rawPtr, numinputs);
}

RESULT DSP::getNumOutputs(int32_t& numoutputs)
{
    return DSP::FMOD_DSP_GetNumOutputs(this->rawPtr, numoutputs);
}

RESULT DSP::getInput(int32_t index, System::SharedPtr<DSP>& input, System::SharedPtr<DSPConnection>& inputconnection)
{
    input.reset();
    inputconnection.reset();
    IntPtr raw;
    IntPtr raw2;
    RESULT result = DSP::FMOD_DSP_GetInput(this->rawPtr, index, raw, raw2);
    input = System::MakeObject<DSP>(raw);
    inputconnection = System::MakeObject<DSPConnection>(raw2);
    return result;
}

RESULT DSP::getOutput(int32_t index, System::SharedPtr<DSP>& output, System::SharedPtr<DSPConnection>& outputconnection)
{
    output.reset();
    outputconnection.reset();
    IntPtr raw;
    IntPtr raw2;
    RESULT result = DSP::FMOD_DSP_GetOutput(this->rawPtr, index, raw, raw2);
    output = System::MakeObject<DSP>(raw);
    outputconnection = System::MakeObject<DSPConnection>(raw2);
    return result;
}

RESULT DSP::setActive(bool active)
{
    return DSP::FMOD_DSP_SetActive(this->rawPtr, active);
}

RESULT DSP::getActive(bool& active)
{
    return DSP::FMOD_DSP_GetActive(this->rawPtr, active);
}

RESULT DSP::setBypass(bool bypass)
{
    return DSP::FMOD_DSP_SetBypass(this->rawPtr, bypass);
}

RESULT DSP::getBypass(bool& bypass)
{
    return DSP::FMOD_DSP_GetBypass(this->rawPtr, bypass);
}

RESULT DSP::setWetDryMix(float prewet, float postwet, float dry)
{
    return DSP::FMOD_DSP_SetWetDryMix(this->rawPtr, prewet, postwet, dry);
}

RESULT DSP::getWetDryMix(float& prewet, float& postwet, float& dry)
{
    return DSP::FMOD_DSP_GetWetDryMix(this->rawPtr, prewet, postwet, dry);
}

RESULT DSP::setChannelFormat(CHANNELMASK channelmask, int32_t numchannels, SPEAKERMODE source_speakermode)
{
    return DSP::FMOD_DSP_SetChannelFormat(this->rawPtr, channelmask, numchannels, source_speakermode);
}

RESULT DSP::getChannelFormat(CHANNELMASK& channelmask, int32_t& numchannels, SPEAKERMODE& source_speakermode)
{
    return DSP::FMOD_DSP_GetChannelFormat(this->rawPtr, channelmask, numchannels, source_speakermode);
}

RESULT DSP::getOutputChannelFormat(CHANNELMASK inmask, int32_t inchannels, SPEAKERMODE inspeakermode, CHANNELMASK& outmask, int32_t& outchannels, SPEAKERMODE& outspeakermode)
{
    return DSP::FMOD_DSP_GetOutputChannelFormat(this->rawPtr, inmask, inchannels, inspeakermode, outmask, outchannels, outspeakermode);
}

RESULT DSP::reset()
{
    return DSP::FMOD_DSP_Reset(this->rawPtr);
}

RESULT DSP::setParameterFloat(int32_t index, float value)
{
    return DSP::FMOD_DSP_SetParameterFloat(this->rawPtr, index, value);
}

RESULT DSP::setParameterInt(int32_t index, int32_t value)
{
    return DSP::FMOD_DSP_SetParameterInt(this->rawPtr, index, value);
}

RESULT DSP::setParameterBool(int32_t index, bool value)
{
    return DSP::FMOD_DSP_SetParameterBool(this->rawPtr, index, value);
}

RESULT DSP::setParameterData(int32_t index, System::ArrayPtr<uint8_t> data)
{
    return DSP::FMOD_DSP_SetParameterData(this->rawPtr, index, System::Runtime::InteropServices::Marshal::UnsafeAddrOfPinnedArrayElement<uint8_t>(data, 0), (uint32_t)data->get_Length());
}

RESULT DSP::getParameterFloat(int32_t index, float& value)
{
    IntPtr zero = IntPtrZero;
    return DSP::FMOD_DSP_GetParameterFloat(this->rawPtr, index, value, zero, 0);
}

RESULT DSP::getParameterInt(int32_t index, int32_t& value)
{
    IntPtr zero = IntPtrZero;
    return DSP::FMOD_DSP_GetParameterInt(this->rawPtr, index, value, zero, 0);
}

RESULT DSP::getParameterBool(int32_t index, bool& value)
{
    return DSP::FMOD_DSP_GetParameterBool(this->rawPtr, index, value, IntPtrZero, 0);
}

RESULT DSP::getParameterData(int32_t index, IntPtr& data, uint32_t& length)
{
    return DSP::FMOD_DSP_GetParameterData(this->rawPtr, index, data, length, IntPtrZero, 0);
}

RESULT DSP::getNumParameters(int32_t& numparams)
{
    return DSP::FMOD_DSP_GetNumParameters(this->rawPtr, numparams);
}

RESULT DSP::getParameterInfo(int32_t index, DSP_PARAMETER_DESC& desc)
{
    IntPtr ptr;
    RESULT result = DSP::FMOD_DSP_GetParameterInfo(this->rawPtr, index, ptr);
    if (result == FMOD::RESULT::OK)
    {
        desc = System::ExplicitCast<FMOD::DSP_PARAMETER_DESC>(System::Runtime::InteropServices::Marshal::PtrToStructure(ptr, System::ObjectExt::GetType<DSP_PARAMETER_DESC>()));
        return result;
    }
    desc = System::Default<DSP_PARAMETER_DESC>();
    return result;
}

RESULT DSP::getDataParameterIndex(int32_t datatype, int32_t& index)
{
    return DSP::FMOD_DSP_GetDataParameterIndex(this->rawPtr, datatype, index);
}

RESULT DSP::showConfigDialog(IntPtr hwnd, bool show)
{
    return DSP::FMOD_DSP_ShowConfigDialog(this->rawPtr, hwnd, show);
}

RESULT DSP::getInfo(System::SharedPtr<System::Text::StringBuilder> name, uint32_t& version, int32_t& channels, int32_t& configwidth, int32_t& configheight)
{
    IntPtr intPtr = System::Runtime::InteropServices::Marshal::AllocHGlobal(32);
    RESULT result = DSP::FMOD_DSP_GetInfo(this->rawPtr, intPtr, version, channels, configwidth, configheight);
    StringMarshalHelper::NativeToBuilder(name, intPtr);
    System::Runtime::InteropServices::Marshal::FreeHGlobal(intPtr);
    return result;
}

RESULT DSP::getType(DSP_TYPE& type)
{
    return DSP::FMOD_DSP_GetType(this->rawPtr, type);
}

RESULT DSP::getIdle(bool& idle)
{
    return DSP::FMOD_DSP_GetIdle(this->rawPtr, idle);
}

RESULT DSP::setUserData(IntPtr userdata)
{
    return DSP::FMOD_DSP_SetUserData(this->rawPtr, userdata);
}

RESULT DSP::getUserData(IntPtr& userdata)
{
    return DSP::FMOD_DSP_GetUserData(this->rawPtr, userdata);
}

RESULT DSP::setMeteringEnabled(bool inputEnabled, bool outputEnabled)
{
    return DSP::FMOD_DSP_SetMeteringEnabled(this->rawPtr, inputEnabled, outputEnabled);
}

RESULT DSP::getMeteringEnabled(bool& inputEnabled, bool& outputEnabled)
{
    return DSP::FMOD_DSP_GetMeteringEnabled(this->rawPtr, inputEnabled, outputEnabled);
}

RESULT DSP::getMeteringInfo(System::SharedPtr<DSP_METERING_INFO> inputInfo, System::SharedPtr<DSP_METERING_INFO> outputInfo)
{
    return DSP::FMOD_DSP_GetMeteringInfo(this->rawPtr, inputInfo, outputInfo);
}

RESULT DSP::getCPUUsage(uint32_t& exclusive, uint32_t& inclusive)
{
    return DSP::FMOD_DSP_GetCPUUsage(this->rawPtr, exclusive, inclusive);
}

RESULT DSP::FMOD_DSP_Release(IntPtr dsp)
{
}

RESULT DSP::FMOD_DSP_GetSystemObject(IntPtr dsp, IntPtr& system)
{
}

RESULT DSP::FMOD_DSP_AddInput(IntPtr dsp, IntPtr target, IntPtr& connection, DSPCONNECTION_TYPE type)
{
}

RESULT DSP::FMOD_DSP_DisconnectFrom(IntPtr dsp, IntPtr target, IntPtr connection)
{
}

RESULT DSP::FMOD_DSP_DisconnectAll(IntPtr dsp, bool inputs, bool outputs)
{
}

RESULT DSP::FMOD_DSP_GetNumInputs(IntPtr dsp, int32_t& numinputs)
{
}

RESULT DSP::FMOD_DSP_GetNumOutputs(IntPtr dsp, int32_t& numoutputs)
{
}

RESULT DSP::FMOD_DSP_GetInput(IntPtr dsp, int32_t index, IntPtr& input, IntPtr& inputconnection)
{
}

RESULT DSP::FMOD_DSP_GetOutput(IntPtr dsp, int32_t index, IntPtr& output, IntPtr& outputconnection)
{
}

RESULT DSP::FMOD_DSP_SetActive(IntPtr dsp, bool active)
{
}

RESULT DSP::FMOD_DSP_GetActive(IntPtr dsp, bool& active)
{
}

RESULT DSP::FMOD_DSP_SetBypass(IntPtr dsp, bool bypass)
{
}

RESULT DSP::FMOD_DSP_GetBypass(IntPtr dsp, bool& bypass)
{
}

RESULT DSP::FMOD_DSP_SetWetDryMix(IntPtr dsp, float prewet, float postwet, float dry)
{
}

RESULT DSP::FMOD_DSP_GetWetDryMix(IntPtr dsp, float& prewet, float& postwet, float& dry)
{
}

RESULT DSP::FMOD_DSP_SetChannelFormat(IntPtr dsp, CHANNELMASK channelmask, int32_t numchannels, SPEAKERMODE source_speakermode)
{
}

RESULT DSP::FMOD_DSP_GetChannelFormat(IntPtr dsp, CHANNELMASK& channelmask, int32_t& numchannels, SPEAKERMODE& source_speakermode)
{
}

RESULT DSP::FMOD_DSP_GetOutputChannelFormat(IntPtr dsp, CHANNELMASK inmask, int32_t inchannels, SPEAKERMODE inspeakermode, CHANNELMASK& outmask, int32_t& outchannels, SPEAKERMODE& outspeakermode)
{
}

RESULT DSP::FMOD_DSP_Reset(IntPtr dsp)
{
}

RESULT DSP::FMOD_DSP_SetParameterFloat(IntPtr dsp, int32_t index, float value)
{
}

RESULT DSP::FMOD_DSP_SetParameterInt(IntPtr dsp, int32_t index, int32_t value)
{
}

RESULT DSP::FMOD_DSP_SetParameterBool(IntPtr dsp, int32_t index, bool value)
{
}

RESULT DSP::FMOD_DSP_SetParameterData(IntPtr dsp, int32_t index, IntPtr data, uint32_t length)
{
}

RESULT DSP::FMOD_DSP_GetParameterFloat(IntPtr dsp, int32_t index, float& value, IntPtr valuestr, int32_t valuestrlen)
{
}

RESULT DSP::FMOD_DSP_GetParameterInt(IntPtr dsp, int32_t index, int32_t& value, IntPtr valuestr, int32_t valuestrlen)
{
}

RESULT DSP::FMOD_DSP_GetParameterBool(IntPtr dsp, int32_t index, bool& value, IntPtr valuestr, int32_t valuestrlen)
{
}

RESULT DSP::FMOD_DSP_GetParameterData(IntPtr dsp, int32_t index, IntPtr& data, uint32_t& length, IntPtr valuestr, int32_t valuestrlen)
{
}

RESULT DSP::FMOD_DSP_GetNumParameters(IntPtr dsp, int32_t& numparams)
{
}

RESULT DSP::FMOD_DSP_GetParameterInfo(IntPtr dsp, int32_t index, IntPtr& desc)
{
}

RESULT DSP::FMOD_DSP_GetDataParameterIndex(IntPtr dsp, int32_t datatype, int32_t& index)
{
}

RESULT DSP::FMOD_DSP_ShowConfigDialog(IntPtr dsp, IntPtr hwnd, bool show)
{
}

RESULT DSP::FMOD_DSP_GetInfo(IntPtr dsp, IntPtr name, uint32_t& version, int32_t& channels, int32_t& configwidth, int32_t& configheight)
{
}

RESULT DSP::FMOD_DSP_GetType(IntPtr dsp, DSP_TYPE& type)
{
}

RESULT DSP::FMOD_DSP_GetIdle(IntPtr dsp, bool& idle)
{
}

RESULT DSP::FMOD_DSP_SetUserData(IntPtr dsp, IntPtr userdata)
{
}

RESULT DSP::FMOD_DSP_GetUserData(IntPtr dsp, IntPtr& userdata)
{
}

RESULT DSP::FMOD_DSP_SetMeteringEnabled(IntPtr dsp, bool inputEnabled, bool outputEnabled)
{
}

RESULT DSP::FMOD_DSP_GetMeteringEnabled(IntPtr dsp, bool& inputEnabled, bool& outputEnabled)
{
}

RESULT DSP::FMOD_DSP_GetMeteringInfo(IntPtr dsp, System::SharedPtr<DSP_METERING_INFO> inputInfo, System::SharedPtr<DSP_METERING_INFO> outputInfo)
{
}

RESULT DSP::FMOD_DSP_GetCPUUsage(IntPtr dsp, uint32_t& exclusive, uint32_t& inclusive)
{
}

DSP::DSP(IntPtr raw) : HandleBase(raw)
{
}

} // namespace FMOD
