#pragma once

#include <system/enum_helpers.h>
#include <system/array.h>
#include <cstdint>

#include "FMOD/HandleBase.h"
#include "FMOD/DSPCONNECTION_TYPE.h"

namespace FMOD
{
enum class CHANNELMASK : uint32_t;
class DSP_METERING_INFO;
class DSP_PARAMETER_DESC;
enum class DSP_TYPE;
class DSPConnection;
enum class RESULT;
enum class SPEAKERMODE;
class System;
} // namespace FMOD
namespace System
{
namespace Text
{
class StringBuilder;
} // namespace Text
} // namespace System

namespace FMOD {

// Token: 0x02000047 RID: 71
class DSP : public HandleBase
{
    typedef DSP ThisType;
    typedef HandleBase BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RESULT release();
    RESULT getSystemObject(System::SharedPtr<System>& system);
    RESULT addInput(System::SharedPtr<DSP> target, System::SharedPtr<DSPConnection>& connection, DSPCONNECTION_TYPE type = FMOD::DSPCONNECTION_TYPE::STANDARD);
    RESULT disconnectFrom(System::SharedPtr<DSP> target, System::SharedPtr<DSPConnection> connection = nullptr);
    RESULT disconnectAll(bool inputs, bool outputs);
    RESULT getNumInputs(int32_t& numinputs);
    RESULT getNumOutputs(int32_t& numoutputs);
    RESULT getInput(int32_t index, System::SharedPtr<DSP>& input, System::SharedPtr<DSPConnection>& inputconnection);
    RESULT getOutput(int32_t index, System::SharedPtr<DSP>& output, System::SharedPtr<DSPConnection>& outputconnection);
    RESULT setActive(bool active);
    RESULT getActive(bool& active);
    RESULT setBypass(bool bypass);
    RESULT getBypass(bool& bypass);
    RESULT setWetDryMix(float prewet, float postwet, float dry);
    RESULT getWetDryMix(float& prewet, float& postwet, float& dry);
    RESULT setChannelFormat(CHANNELMASK channelmask, int32_t numchannels, SPEAKERMODE source_speakermode);
    RESULT getChannelFormat(CHANNELMASK& channelmask, int32_t& numchannels, SPEAKERMODE& source_speakermode);
    RESULT getOutputChannelFormat(CHANNELMASK inmask, int32_t inchannels, SPEAKERMODE inspeakermode, CHANNELMASK& outmask, int32_t& outchannels, SPEAKERMODE& outspeakermode);
    RESULT reset();
    RESULT setParameterFloat(int32_t index, float value);
    RESULT setParameterInt(int32_t index, int32_t value);
    RESULT setParameterBool(int32_t index, bool value);
    RESULT setParameterData(int32_t index, System::ArrayPtr<uint8_t> data);
    RESULT getParameterFloat(int32_t index, float& value);
    RESULT getParameterInt(int32_t index, int32_t& value);
    RESULT getParameterBool(int32_t index, bool& value);
    RESULT getParameterData(int32_t index, IntPtr& data, uint32_t& length);
    RESULT getNumParameters(int32_t& numparams);
    RESULT getParameterInfo(int32_t index, DSP_PARAMETER_DESC& desc);
    RESULT getDataParameterIndex(int32_t datatype, int32_t& index);
    RESULT showConfigDialog(IntPtr hwnd, bool show);
    RESULT getInfo(System::SharedPtr<System::Text::StringBuilder> name, uint32_t& version, int32_t& channels, int32_t& configwidth, int32_t& configheight);
    RESULT getType(DSP_TYPE& type);
    RESULT getIdle(bool& idle);
    RESULT setUserData(IntPtr userdata);
    RESULT getUserData(IntPtr& userdata);
    RESULT setMeteringEnabled(bool inputEnabled, bool outputEnabled);
    RESULT getMeteringEnabled(bool& inputEnabled, bool& outputEnabled);
    RESULT getMeteringInfo(System::SharedPtr<DSP_METERING_INFO> inputInfo, System::SharedPtr<DSP_METERING_INFO> outputInfo);
    RESULT getCPUUsage(uint32_t& exclusive, uint32_t& inclusive);
    static RESULT FMOD_DSP_SetMeteringEnabled(IntPtr dsp, bool inputEnabled, bool outputEnabled);
    static RESULT FMOD_DSP_GetMeteringEnabled(IntPtr dsp, bool& inputEnabled, bool& outputEnabled);
    static RESULT FMOD_DSP_GetMeteringInfo(IntPtr dsp, System::SharedPtr<DSP_METERING_INFO> inputInfo, System::SharedPtr<DSP_METERING_INFO> outputInfo);
    static RESULT FMOD_DSP_GetCPUUsage(IntPtr dsp, uint32_t& exclusive, uint32_t& inclusive);
    
    DSP(IntPtr raw);
    
private:

    static RESULT FMOD_DSP_Release(IntPtr dsp);
    static RESULT FMOD_DSP_GetSystemObject(IntPtr dsp, IntPtr& system);
    static RESULT FMOD_DSP_AddInput(IntPtr dsp, IntPtr target, IntPtr& connection, DSPCONNECTION_TYPE type);
    static RESULT FMOD_DSP_DisconnectFrom(IntPtr dsp, IntPtr target, IntPtr connection);
    static RESULT FMOD_DSP_DisconnectAll(IntPtr dsp, bool inputs, bool outputs);
    static RESULT FMOD_DSP_GetNumInputs(IntPtr dsp, int32_t& numinputs);
    static RESULT FMOD_DSP_GetNumOutputs(IntPtr dsp, int32_t& numoutputs);
    static RESULT FMOD_DSP_GetInput(IntPtr dsp, int32_t index, IntPtr& input, IntPtr& inputconnection);
    static RESULT FMOD_DSP_GetOutput(IntPtr dsp, int32_t index, IntPtr& output, IntPtr& outputconnection);
    static RESULT FMOD_DSP_SetActive(IntPtr dsp, bool active);
    static RESULT FMOD_DSP_GetActive(IntPtr dsp, bool& active);
    static RESULT FMOD_DSP_SetBypass(IntPtr dsp, bool bypass);
    static RESULT FMOD_DSP_GetBypass(IntPtr dsp, bool& bypass);
    static RESULT FMOD_DSP_SetWetDryMix(IntPtr dsp, float prewet, float postwet, float dry);
    static RESULT FMOD_DSP_GetWetDryMix(IntPtr dsp, float& prewet, float& postwet, float& dry);
    static RESULT FMOD_DSP_SetChannelFormat(IntPtr dsp, CHANNELMASK channelmask, int32_t numchannels, SPEAKERMODE source_speakermode);
    static RESULT FMOD_DSP_GetChannelFormat(IntPtr dsp, CHANNELMASK& channelmask, int32_t& numchannels, SPEAKERMODE& source_speakermode);
    static RESULT FMOD_DSP_GetOutputChannelFormat(IntPtr dsp, CHANNELMASK inmask, int32_t inchannels, SPEAKERMODE inspeakermode, CHANNELMASK& outmask, int32_t& outchannels, SPEAKERMODE& outspeakermode);
    static RESULT FMOD_DSP_Reset(IntPtr dsp);
    static RESULT FMOD_DSP_SetParameterFloat(IntPtr dsp, int32_t index, float value);
    static RESULT FMOD_DSP_SetParameterInt(IntPtr dsp, int32_t index, int32_t value);
    static RESULT FMOD_DSP_SetParameterBool(IntPtr dsp, int32_t index, bool value);
    static RESULT FMOD_DSP_SetParameterData(IntPtr dsp, int32_t index, IntPtr data, uint32_t length);
    static RESULT FMOD_DSP_GetParameterFloat(IntPtr dsp, int32_t index, float& value, IntPtr valuestr, int32_t valuestrlen);
    static RESULT FMOD_DSP_GetParameterInt(IntPtr dsp, int32_t index, int32_t& value, IntPtr valuestr, int32_t valuestrlen);
    static RESULT FMOD_DSP_GetParameterBool(IntPtr dsp, int32_t index, bool& value, IntPtr valuestr, int32_t valuestrlen);
    static RESULT FMOD_DSP_GetParameterData(IntPtr dsp, int32_t index, IntPtr& data, uint32_t& length, IntPtr valuestr, int32_t valuestrlen);
    static RESULT FMOD_DSP_GetNumParameters(IntPtr dsp, int32_t& numparams);
    static RESULT FMOD_DSP_GetParameterInfo(IntPtr dsp, int32_t index, IntPtr& desc);
    static RESULT FMOD_DSP_GetDataParameterIndex(IntPtr dsp, int32_t datatype, int32_t& index);
    static RESULT FMOD_DSP_ShowConfigDialog(IntPtr dsp, IntPtr hwnd, bool show);
    static RESULT FMOD_DSP_GetInfo(IntPtr dsp, IntPtr name, uint32_t& version, int32_t& channels, int32_t& configwidth, int32_t& configheight);
    static RESULT FMOD_DSP_GetType(IntPtr dsp, DSP_TYPE& type);
    static RESULT FMOD_DSP_GetIdle(IntPtr dsp, bool& idle);
    static RESULT FMOD_DSP_SetUserData(IntPtr dsp, IntPtr userdata);
    static RESULT FMOD_DSP_GetUserData(IntPtr dsp, IntPtr& userdata);
    
};

} // namespace FMOD


