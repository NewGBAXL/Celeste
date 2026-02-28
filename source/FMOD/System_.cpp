#include "FMOD/System_.h"

#include <system/text/string_builder.h>
#include <system/text/encoding.h>
#include <system/runtime/interop_services/marshal.h>
#include <system/guid.h>
#include <system/default.h>

#include "FMOD/VECTOR.h"
#include "FMOD/TIMEUNIT.h"
#include "FMOD/StringWrapper.h"
#include "FMOD/StringMarshalHelper.h"
#include "FMOD/SPEAKERMODE.h"
#include "FMOD/SPEAKER.h"
#include "FMOD/SoundGroup.h"
#include "FMOD/Sound.h"
#include "FMOD/Reverb3D.h"
#include "FMOD/REVERB_PROPERTIES.h"
#include "FMOD/RESULT.h"
#include "FMOD/PLUGINTYPE.h"
#include "FMOD/OUTPUTTYPE.h"
#include "FMOD/MODE.h"
#include "FMOD/INITFLAGS.h"
#include "FMOD/Geometry.h"
#include "FMOD/DSP_TYPE.h"
#include "FMOD/DSP_DESCRIPTION.h"
#include "FMOD/DSP.h"
#include "FMOD/DRIVER_STATE.h"
#include "FMOD/CREATESOUNDEXINFO.h"
#include "FMOD/ChannelGroup.h"
#include "FMOD/Channel.h"
#include "FMOD/ADVANCEDSETTINGS.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(554237099u, ::FMOD::System, ThisTypeBaseTypesInfo);

RESULT System::release()
{
    RESULT result = System::FMOD_System_Release(this->rawPtr);
    if (result == FMOD::RESULT::OK)
    {
        this->rawPtr = IntPtrZero;
    }
    return result;
}

RESULT System::setOutput(OUTPUTTYPE output)
{
    return System::FMOD_System_SetOutput(this->rawPtr, output);
}

RESULT System::getOutput(OUTPUTTYPE& output)
{
    return System::FMOD_System_GetOutput(this->rawPtr, output);
}

RESULT System::getNumDrivers(int32_t& numdrivers)
{
    return System::FMOD_System_GetNumDrivers(this->rawPtr, numdrivers);
}

RESULT System::getDriverInfo(int32_t id, System::SharedPtr<System::Text::StringBuilder> name, int32_t namelen, System::Guid& guid, int32_t& systemrate, SPEAKERMODE& speakermode, int32_t& speakermodechannels)
{
    IntPtr intPtr = System::Runtime::InteropServices::Marshal::AllocHGlobal(name->get_Capacity());
    RESULT result = System::FMOD_System_GetDriverInfo(this->rawPtr, id, intPtr, namelen, guid, systemrate, speakermode, speakermodechannels);
    StringMarshalHelper::NativeToBuilder(name, intPtr);
    System::Runtime::InteropServices::Marshal::FreeHGlobal(intPtr);
    return result;
}

RESULT System::setDriver(int32_t driver)
{
    return System::FMOD_System_SetDriver(this->rawPtr, driver);
}

RESULT System::getDriver(int32_t& driver)
{
    return System::FMOD_System_GetDriver(this->rawPtr, driver);
}

RESULT System::setSoftwareChannels(int32_t numsoftwarechannels)
{
    return System::FMOD_System_SetSoftwareChannels(this->rawPtr, numsoftwarechannels);
}

RESULT System::getSoftwareChannels(int32_t& numsoftwarechannels)
{
    return System::FMOD_System_GetSoftwareChannels(this->rawPtr, numsoftwarechannels);
}

RESULT System::setSoftwareFormat(int32_t samplerate, SPEAKERMODE speakermode, int32_t numrawspeakers)
{
    return System::FMOD_System_SetSoftwareFormat(this->rawPtr, samplerate, speakermode, numrawspeakers);
}

RESULT System::getSoftwareFormat(int32_t& samplerate, SPEAKERMODE& speakermode, int32_t& numrawspeakers)
{
    return System::FMOD_System_GetSoftwareFormat(this->rawPtr, samplerate, speakermode, numrawspeakers);
}

RESULT System::setDSPBufferSize(uint32_t bufferlength, int32_t numbuffers)
{
    return System::FMOD_System_SetDSPBufferSize(this->rawPtr, bufferlength, numbuffers);
}

RESULT System::getDSPBufferSize(uint32_t& bufferlength, int32_t& numbuffers)
{
    return System::FMOD_System_GetDSPBufferSize(this->rawPtr, bufferlength, numbuffers);
}

RESULT System::setFileSystem(FILE_OPENCALLBACK useropen, FILE_CLOSECALLBACK userclose, FILE_READCALLBACK userread, FILE_SEEKCALLBACK userseek, FILE_ASYNCREADCALLBACK userasyncread, FILE_ASYNCCANCELCALLBACK userasynccancel, int32_t blockalign)
{
    return System::FMOD_System_SetFileSystem(this->rawPtr, useropen, userclose, userread, userseek, userasyncread, userasynccancel, blockalign);
}

RESULT System::attachFileSystem(FILE_OPENCALLBACK useropen, FILE_CLOSECALLBACK userclose, FILE_READCALLBACK userread, FILE_SEEKCALLBACK userseek)
{
    return System::FMOD_System_AttachFileSystem(this->rawPtr, useropen, userclose, userread, userseek);
}

RESULT System::setAdvancedSettings(ADVANCEDSETTINGS& settings)
{
    settings.cbSize = System::Runtime::InteropServices::Marshal::SizeOf<ADVANCEDSETTINGS>(settings);
    return System::FMOD_System_SetAdvancedSettings(this->rawPtr, System::Ref(settings));
}

RESULT System::getAdvancedSettings(ADVANCEDSETTINGS& settings)
{
    settings.cbSize = System::Runtime::InteropServices::Marshal::SizeOf<ADVANCEDSETTINGS>(settings);
    return System::FMOD_System_GetAdvancedSettings(this->rawPtr, System::Ref(settings));
}

RESULT System::setCallback(SYSTEM_CALLBACK callback, SYSTEM_CALLBACK_TYPE callbackmask /* = FMOD::SYSTEM_CALLBACK_TYPE::ALL*/)
{
    return System::FMOD_System_SetCallback(this->rawPtr, callback, callbackmask);
}

RESULT System::setPluginPath(System::String path)
{
    return System::FMOD_System_SetPluginPath(this->rawPtr, System::Text::Encoding::get_UTF8()->GetBytes(path + u"\u0000"));
}

RESULT System::loadPlugin(System::String filename, uint32_t& handle, uint32_t priority /* = 0U*/)
{
    return System::FMOD_System_LoadPlugin(this->rawPtr, System::Text::Encoding::get_UTF8()->GetBytes(filename + u"\u0000"), handle, priority);
}

RESULT System::unloadPlugin(uint32_t handle)
{
    return System::FMOD_System_UnloadPlugin(this->rawPtr, handle);
}

RESULT System::getNumNestedPlugins(uint32_t handle, int32_t& count)
{
    return System::FMOD_System_GetNumNestedPlugins(this->rawPtr, handle, count);
}

RESULT System::getNestedPlugin(uint32_t handle, int32_t index, uint32_t& nestedhandle)
{
    return System::FMOD_System_GetNestedPlugin(this->rawPtr, handle, index, nestedhandle);
}

RESULT System::getNumPlugins(PLUGINTYPE plugintype, int32_t& numplugins)
{
    return System::FMOD_System_GetNumPlugins(this->rawPtr, plugintype, numplugins);
}

RESULT System::getPluginHandle(PLUGINTYPE plugintype, int32_t index, uint32_t& handle)
{
    return System::FMOD_System_GetPluginHandle(this->rawPtr, plugintype, index, handle);
}

RESULT System::getPluginInfo(uint32_t handle, PLUGINTYPE& plugintype, System::SharedPtr<System::Text::StringBuilder> name, int32_t namelen, uint32_t& version)
{
    IntPtr intPtr = System::Runtime::InteropServices::Marshal::AllocHGlobal(name->get_Capacity());
    RESULT result = System::FMOD_System_GetPluginInfo(this->rawPtr, handle, plugintype, intPtr, namelen, version);
    StringMarshalHelper::NativeToBuilder(name, intPtr);
    System::Runtime::InteropServices::Marshal::FreeHGlobal(intPtr);
    return result;
}

RESULT System::setOutputByPlugin(uint32_t handle)
{
    return System::FMOD_System_SetOutputByPlugin(this->rawPtr, handle);
}

RESULT System::getOutputByPlugin(uint32_t& handle)
{
    return System::FMOD_System_GetOutputByPlugin(this->rawPtr, handle);
}

RESULT System::createDSPByPlugin(uint32_t handle, System::SharedPtr<DSP>& dsp)
{
    dsp.reset();
    IntPtr raw;
    RESULT result = System::FMOD_System_CreateDSPByPlugin(this->rawPtr, handle, raw);
    dsp = System::MakeObject<DSP>(raw);
    return result;
}

RESULT System::getDSPInfoByPlugin(uint32_t handle, IntPtr& description)
{
    return System::FMOD_System_GetDSPInfoByPlugin(this->rawPtr, handle, description);
}

RESULT System::registerDSP(DSP_DESCRIPTION& description, uint32_t& handle)
{
    return System::FMOD_System_RegisterDSP(this->rawPtr, System::Ref(description), handle);
}

RESULT System::init(int32_t maxchannels, INITFLAGS flags, IntPtr extradriverdata)
{
    return System::FMOD_System_Init(this->rawPtr, maxchannels, flags, extradriverdata);
}

RESULT System::close()
{
    return System::FMOD_System_Close(this->rawPtr);
}

RESULT System::update()
{
    return System::FMOD_System_Update(this->rawPtr);
}

RESULT System::setSpeakerPosition(SPEAKER speaker, float x, float y, bool active)
{
    return System::FMOD_System_SetSpeakerPosition(this->rawPtr, speaker, x, y, active);
}

RESULT System::getSpeakerPosition(SPEAKER speaker, float& x, float& y, bool& active)
{
    return System::FMOD_System_GetSpeakerPosition(this->rawPtr, speaker, x, y, active);
}

RESULT System::setStreamBufferSize(uint32_t filebuffersize, TIMEUNIT filebuffersizetype)
{
    return System::FMOD_System_SetStreamBufferSize(this->rawPtr, filebuffersize, filebuffersizetype);
}

RESULT System::getStreamBufferSize(uint32_t& filebuffersize, TIMEUNIT& filebuffersizetype)
{
    return System::FMOD_System_GetStreamBufferSize(this->rawPtr, filebuffersize, filebuffersizetype);
}

RESULT System::set3DSettings(float dopplerscale, float distancefactor, float rolloffscale)
{
    return System::FMOD_System_Set3DSettings(this->rawPtr, dopplerscale, distancefactor, rolloffscale);
}

RESULT System::get3DSettings(float& dopplerscale, float& distancefactor, float& rolloffscale)
{
    return System::FMOD_System_Get3DSettings(this->rawPtr, dopplerscale, distancefactor, rolloffscale);
}

RESULT System::set3DNumListeners(int32_t numlisteners)
{
    return System::FMOD_System_Set3DNumListeners(this->rawPtr, numlisteners);
}

RESULT System::get3DNumListeners(int32_t& numlisteners)
{
    return System::FMOD_System_Get3DNumListeners(this->rawPtr, numlisteners);
}

RESULT System::set3DListenerAttributes(int32_t listener, VECTOR& pos, VECTOR& vel, VECTOR& forward, VECTOR& up)
{
    return System::FMOD_System_Set3DListenerAttributes(this->rawPtr, listener, System::Ref(pos), System::Ref(vel), System::Ref(forward), System::Ref(up));
}

RESULT System::get3DListenerAttributes(int32_t listener, VECTOR& pos, VECTOR& vel, VECTOR& forward, VECTOR& up)
{
    return System::FMOD_System_Get3DListenerAttributes(this->rawPtr, listener, pos, vel, forward, up);
}

RESULT System::set3DRolloffCallback(CB_3D_ROLLOFFCALLBACK callback)
{
    return System::FMOD_System_Set3DRolloffCallback(this->rawPtr, callback);
}

RESULT System::mixerSuspend()
{
    return System::FMOD_System_MixerSuspend(this->rawPtr);
}

RESULT System::mixerResume()
{
    return System::FMOD_System_MixerResume(this->rawPtr);
}

RESULT System::getDefaultMixMatrix(SPEAKERMODE sourcespeakermode, SPEAKERMODE targetspeakermode, System::ArrayPtr<float> matrix, int32_t matrixhop)
{
    return System::FMOD_System_GetDefaultMixMatrix(this->rawPtr, sourcespeakermode, targetspeakermode, matrix, matrixhop);
}

RESULT System::getSpeakerModeChannels(SPEAKERMODE mode, int32_t& channels)
{
    return System::FMOD_System_GetSpeakerModeChannels(this->rawPtr, mode, channels);
}

RESULT System::getVersion(uint32_t& version)
{
    return System::FMOD_System_GetVersion(this->rawPtr, version);
}

RESULT System::getOutputHandle(IntPtr& handle)
{
    return System::FMOD_System_GetOutputHandle(this->rawPtr, handle);
}

RESULT System::getChannelsPlaying(int32_t& channels, int32_t& realchannels)
{
    return System::FMOD_System_GetChannelsPlaying(this->rawPtr, channels, realchannels);
}

RESULT System::getCPUUsage(float& dsp, float& stream, float& geometry, float& update, float& total)
{
    return System::FMOD_System_GetCPUUsage(this->rawPtr, dsp, stream, geometry, update, total);
}

RESULT System::getFileUsage(int64_t& sampleBytesRead, int64_t& streamBytesRead, int64_t& otherBytesRead)
{
    return System::FMOD_System_GetFileUsage(this->rawPtr, sampleBytesRead, streamBytesRead, otherBytesRead);
}

RESULT System::getSoundRAM(int32_t& currentalloced, int32_t& maxalloced, int32_t& total)
{
    return System::FMOD_System_GetSoundRAM(this->rawPtr, currentalloced, maxalloced, total);
}

RESULT System::createSound(System::String name, MODE mode, CREATESOUNDEXINFO& exinfo, System::SharedPtr<Sound>& sound)
{
    sound.reset();
    System::ArrayPtr<uint8_t> bytes = System::Text::Encoding::get_UTF8()->GetBytes(name + u"\u0000");
    exinfo.cbsize = System::Runtime::InteropServices::Marshal::SizeOf<CREATESOUNDEXINFO>(exinfo);
    IntPtr raw;
    RESULT result = System::FMOD_System_CreateSound(this->rawPtr, bytes, mode, System::Ref(exinfo), raw);
    sound = System::MakeObject<Sound>(raw);
    return result;
}

RESULT System::createSound(System::ArrayPtr<uint8_t> data, MODE mode, CREATESOUNDEXINFO& exinfo, System::SharedPtr<Sound>& sound)
{
    sound.reset();
    exinfo.cbsize = System::Runtime::InteropServices::Marshal::SizeOf<CREATESOUNDEXINFO>(exinfo);
    IntPtr raw;
    RESULT result = System::FMOD_System_CreateSound(this->rawPtr, data, mode, System::Ref(exinfo), raw);
    sound = System::MakeObject<Sound>(raw);
    return result;
}

RESULT System::createSound(System::String name, MODE mode, System::SharedPtr<Sound>& sound)
{
    CREATESOUNDEXINFO createsoundexinfo = System::Default<CREATESOUNDEXINFO>();
    createsoundexinfo.cbsize = System::Runtime::InteropServices::Marshal::SizeOf<CREATESOUNDEXINFO>(createsoundexinfo);
    return this->createSound(name, mode, System::Ref(createsoundexinfo), sound);
}

RESULT System::createStream(System::String name, MODE mode, CREATESOUNDEXINFO& exinfo, System::SharedPtr<Sound>& sound)
{
    sound.reset();
    System::ArrayPtr<uint8_t> bytes = System::Text::Encoding::get_UTF8()->GetBytes(name + u"\u0000");
    exinfo.cbsize = System::Runtime::InteropServices::Marshal::SizeOf<CREATESOUNDEXINFO>(exinfo);
    IntPtr raw;
    RESULT result = System::FMOD_System_CreateStream(this->rawPtr, bytes, mode, System::Ref(exinfo), raw);
    sound = System::MakeObject<Sound>(raw);
    return result;
}

RESULT System::createStream(System::ArrayPtr<uint8_t> data, MODE mode, CREATESOUNDEXINFO& exinfo, System::SharedPtr<Sound>& sound)
{
    sound.reset();
    exinfo.cbsize = System::Runtime::InteropServices::Marshal::SizeOf<CREATESOUNDEXINFO>(exinfo);
    IntPtr raw;
    RESULT result = System::FMOD_System_CreateStream(this->rawPtr, data, mode, System::Ref(exinfo), raw);
    sound = System::MakeObject<Sound>(raw);
    return result;
}

RESULT System::createStream(System::String name, MODE mode, System::SharedPtr<Sound>& sound)
{
    CREATESOUNDEXINFO createsoundexinfo = System::Default<CREATESOUNDEXINFO>();
    createsoundexinfo.cbsize = System::Runtime::InteropServices::Marshal::SizeOf<CREATESOUNDEXINFO>(createsoundexinfo);
    return this->createStream(name, mode, System::Ref(createsoundexinfo), sound);
}

RESULT System::createDSP(DSP_DESCRIPTION& description, System::SharedPtr<DSP>& dsp)
{
    dsp.reset();
    IntPtr raw;
    RESULT result = System::FMOD_System_CreateDSP(this->rawPtr, System::Ref(description), raw);
    dsp = System::MakeObject<DSP>(raw);
    return result;
}

RESULT System::createDSPByType(DSP_TYPE type, System::SharedPtr<DSP>& dsp)
{
    dsp.reset();
    IntPtr raw;
    RESULT result = System::FMOD_System_CreateDSPByType(this->rawPtr, type, raw);
    dsp = System::MakeObject<DSP>(raw);
    return result;
}

RESULT System::createChannelGroup(System::String name, System::SharedPtr<ChannelGroup>& channelgroup)
{
    channelgroup.reset();
    System::ArrayPtr<uint8_t> bytes = System::Text::Encoding::get_UTF8()->GetBytes(name + u"\u0000");
    IntPtr raw;
    RESULT result = System::FMOD_System_CreateChannelGroup(this->rawPtr, bytes, raw);
    channelgroup = System::MakeObject<ChannelGroup>(raw);
    return result;
}

RESULT System::createSoundGroup(System::String name, System::SharedPtr<SoundGroup>& soundgroup)
{
    soundgroup.reset();
    System::ArrayPtr<uint8_t> bytes = System::Text::Encoding::get_UTF8()->GetBytes(name + u"\u0000");
    IntPtr raw;
    RESULT result = System::FMOD_System_CreateSoundGroup(this->rawPtr, bytes, raw);
    soundgroup = System::MakeObject<SoundGroup>(raw);
    return result;
}

RESULT System::createReverb3D(System::SharedPtr<Reverb3D>& reverb)
{
    IntPtr raw;
    RESULT result = System::FMOD_System_CreateReverb3D(this->rawPtr, raw);
    reverb = System::MakeObject<Reverb3D>(raw);
    return result;
}

RESULT System::playSound(System::SharedPtr<Sound> sound, System::SharedPtr<ChannelGroup> channelGroup, bool paused, System::SharedPtr<Channel>& channel)
{
    channel.reset();
    IntPtr channelGroup2 = (channelGroup != nullptr) ? channelGroup->getRaw() : IntPtrZero;
    IntPtr raw;
    RESULT result = System::FMOD_System_PlaySound(this->rawPtr, sound->getRaw(), channelGroup2, paused, raw);
    channel = System::MakeObject<Channel>(raw);
    return result;
}

RESULT System::playDSP(System::SharedPtr<DSP> dsp, System::SharedPtr<ChannelGroup> channelGroup, bool paused, System::SharedPtr<Channel>& channel)
{
    channel.reset();
    IntPtr channelGroup2 = (channelGroup != nullptr) ? channelGroup->getRaw() : IntPtrZero;
    IntPtr raw;
    RESULT result = System::FMOD_System_PlayDSP(this->rawPtr, dsp->getRaw(), channelGroup2, paused, raw);
    channel = System::MakeObject<Channel>(raw);
    return result;
}

RESULT System::getChannel(int32_t channelid, System::SharedPtr<Channel>& channel)
{
    channel.reset();
    IntPtr raw;
    RESULT result = System::FMOD_System_GetChannel(this->rawPtr, channelid, raw);
    channel = System::MakeObject<Channel>(raw);
    return result;
}

RESULT System::getMasterChannelGroup(System::SharedPtr<ChannelGroup>& channelgroup)
{
    channelgroup.reset();
    IntPtr raw;
    RESULT result = System::FMOD_System_GetMasterChannelGroup(this->rawPtr, raw);
    channelgroup = System::MakeObject<ChannelGroup>(raw);
    return result;
}

RESULT System::getMasterSoundGroup(System::SharedPtr<SoundGroup>& soundgroup)
{
    soundgroup.reset();
    IntPtr raw;
    RESULT result = System::FMOD_System_GetMasterSoundGroup(this->rawPtr, raw);
    soundgroup = System::MakeObject<SoundGroup>(raw);
    return result;
}

RESULT System::attachChannelGroupToPort(uint32_t portType, uint64_t portIndex, System::SharedPtr<ChannelGroup> channelgroup, bool passThru /* = false*/)
{
    return System::FMOD_System_AttachChannelGroupToPort(this->rawPtr, portType, portIndex, channelgroup->getRaw(), passThru);
}

RESULT System::detachChannelGroupFromPort(System::SharedPtr<ChannelGroup> channelgroup)
{
    return System::FMOD_System_DetachChannelGroupFromPort(this->rawPtr, channelgroup->getRaw());
}

RESULT System::setReverbProperties(int32_t instance, REVERB_PROPERTIES& prop)
{
    return System::FMOD_System_SetReverbProperties(this->rawPtr, instance, System::Ref(prop));
}

RESULT System::getReverbProperties(int32_t instance, REVERB_PROPERTIES& prop)
{
    return System::FMOD_System_GetReverbProperties(this->rawPtr, instance, prop);
}

RESULT System::lockDSP()
{
    return System::FMOD_System_LockDSP(this->rawPtr);
}

RESULT System::unlockDSP()
{
    return System::FMOD_System_UnlockDSP(this->rawPtr);
}

RESULT System::getRecordNumDrivers(int32_t& numdrivers, int32_t& numconnected)
{
    return System::FMOD_System_GetRecordNumDrivers(this->rawPtr, numdrivers, numconnected);
}

RESULT System::getRecordDriverInfo(int32_t id, System::SharedPtr<System::Text::StringBuilder> name, int32_t namelen, System::Guid& guid, int32_t& systemrate, SPEAKERMODE& speakermode, int32_t& speakermodechannels, DRIVER_STATE& state)
{
    IntPtr intPtr = System::Runtime::InteropServices::Marshal::AllocHGlobal(name->get_Capacity());
    RESULT result = System::FMOD_System_GetRecordDriverInfo(this->rawPtr, id, intPtr, namelen, guid, systemrate, speakermode, speakermodechannels, state);
    StringMarshalHelper::NativeToBuilder(name, intPtr);
    System::Runtime::InteropServices::Marshal::FreeHGlobal(intPtr);
    return result;
}

RESULT System::getRecordPosition(int32_t id, uint32_t& position)
{
    return System::FMOD_System_GetRecordPosition(this->rawPtr, id, position);
}

RESULT System::recordStart(int32_t id, System::SharedPtr<Sound> sound, bool loop)
{
    return System::FMOD_System_RecordStart(this->rawPtr, id, sound->getRaw(), loop);
}

RESULT System::recordStop(int32_t id)
{
    return System::FMOD_System_RecordStop(this->rawPtr, id);
}

RESULT System::isRecording(int32_t id, bool& recording)
{
    return System::FMOD_System_IsRecording(this->rawPtr, id, recording);
}

RESULT System::createGeometry(int32_t maxpolygons, int32_t maxvertices, System::SharedPtr<Geometry>& geometry)
{
    geometry.reset();
    IntPtr raw;
    RESULT result = System::FMOD_System_CreateGeometry(this->rawPtr, maxpolygons, maxvertices, raw);
    geometry = System::MakeObject<Geometry>(raw);
    return result;
}

RESULT System::setGeometrySettings(float maxworldsize)
{
    return System::FMOD_System_SetGeometrySettings(this->rawPtr, maxworldsize);
}

RESULT System::getGeometrySettings(float& maxworldsize)
{
    return System::FMOD_System_GetGeometrySettings(this->rawPtr, maxworldsize);
}

RESULT System::loadGeometry(IntPtr data, int32_t datasize, System::SharedPtr<Geometry>& geometry)
{
    geometry.reset();
    IntPtr raw;
    RESULT result = System::FMOD_System_LoadGeometry(this->rawPtr, data, datasize, raw);
    geometry = System::MakeObject<Geometry>(raw);
    return result;
}

RESULT System::getGeometryOcclusion(VECTOR& listener, VECTOR& source, float& direct, float& reverb)
{
    return System::FMOD_System_GetGeometryOcclusion(this->rawPtr, System::Ref(listener), System::Ref(source), direct, reverb);
}

RESULT System::setNetworkProxy(System::String proxy)
{
    return System::FMOD_System_SetNetworkProxy(this->rawPtr, System::Text::Encoding::get_UTF8()->GetBytes(proxy + u"\u0000"));
}

RESULT System::getNetworkProxy(System::SharedPtr<System::Text::StringBuilder> proxy, int32_t proxylen)
{
    IntPtr intPtr = System::Runtime::InteropServices::Marshal::AllocHGlobal(proxy->get_Capacity());
    RESULT result = System::FMOD_System_GetNetworkProxy(this->rawPtr, intPtr, proxylen);
    StringMarshalHelper::NativeToBuilder(proxy, intPtr);
    System::Runtime::InteropServices::Marshal::FreeHGlobal(intPtr);
    return result;
}

RESULT System::setNetworkTimeout(int32_t timeout)
{
    return System::FMOD_System_SetNetworkTimeout(this->rawPtr, timeout);
}

RESULT System::getNetworkTimeout(int32_t& timeout)
{
    return System::FMOD_System_GetNetworkTimeout(this->rawPtr, timeout);
}

RESULT System::setUserData(IntPtr userdata)
{
    return System::FMOD_System_SetUserData(this->rawPtr, userdata);
}

RESULT System::getUserData(IntPtr& userdata)
{
    return System::FMOD_System_GetUserData(this->rawPtr, userdata);
}

RESULT System::FMOD_System_Release(IntPtr system)
{
}

RESULT System::FMOD_System_SetOutput(IntPtr system, OUTPUTTYPE output)
{
}

RESULT System::FMOD_System_GetOutput(IntPtr system, OUTPUTTYPE& output)
{
}

RESULT System::FMOD_System_GetNumDrivers(IntPtr system, int32_t& numdrivers)
{
}

RESULT System::FMOD_System_GetDriverInfo(IntPtr system, int32_t id, IntPtr name, int32_t namelen, System::Guid& guid, int32_t& systemrate, SPEAKERMODE& speakermode, int32_t& speakermodechannels)
{
}

RESULT System::FMOD_System_SetDriver(IntPtr system, int32_t driver)
{
}

RESULT System::FMOD_System_GetDriver(IntPtr system, int32_t& driver)
{
}

RESULT System::FMOD_System_SetSoftwareChannels(IntPtr system, int32_t numsoftwarechannels)
{
}

RESULT System::FMOD_System_GetSoftwareChannels(IntPtr system, int32_t& numsoftwarechannels)
{
}

RESULT System::FMOD_System_SetSoftwareFormat(IntPtr system, int32_t samplerate, SPEAKERMODE speakermode, int32_t numrawspeakers)
{
}

RESULT System::FMOD_System_GetSoftwareFormat(IntPtr system, int32_t& samplerate, SPEAKERMODE& speakermode, int32_t& numrawspeakers)
{
}

RESULT System::FMOD_System_SetDSPBufferSize(IntPtr system, uint32_t bufferlength, int32_t numbuffers)
{
}

RESULT System::FMOD_System_GetDSPBufferSize(IntPtr system, uint32_t& bufferlength, int32_t& numbuffers)
{
}

RESULT System::FMOD_System_SetFileSystem(IntPtr system, FILE_OPENCALLBACK useropen, FILE_CLOSECALLBACK userclose, FILE_READCALLBACK userread, FILE_SEEKCALLBACK userseek, FILE_ASYNCREADCALLBACK userasyncread, FILE_ASYNCCANCELCALLBACK userasynccancel, int32_t blockalign)
{
}

RESULT System::FMOD_System_AttachFileSystem(IntPtr system, FILE_OPENCALLBACK useropen, FILE_CLOSECALLBACK userclose, FILE_READCALLBACK userread, FILE_SEEKCALLBACK userseek)
{
}

RESULT System::FMOD_System_SetPluginPath(IntPtr system, System::ArrayPtr<uint8_t> path)
{
}

RESULT System::FMOD_System_LoadPlugin(IntPtr system, System::ArrayPtr<uint8_t> filename, uint32_t& handle, uint32_t priority)
{
}

RESULT System::FMOD_System_UnloadPlugin(IntPtr system, uint32_t handle)
{
}

RESULT System::FMOD_System_GetNumNestedPlugins(IntPtr system, uint32_t handle, int32_t& count)
{
}

RESULT System::FMOD_System_GetNestedPlugin(IntPtr system, uint32_t handle, int32_t index, uint32_t& nestedhandle)
{
}

RESULT System::FMOD_System_GetNumPlugins(IntPtr system, PLUGINTYPE plugintype, int32_t& numplugins)
{
}

RESULT System::FMOD_System_GetPluginHandle(IntPtr system, PLUGINTYPE plugintype, int32_t index, uint32_t& handle)
{
}

RESULT System::FMOD_System_GetPluginInfo(IntPtr system, uint32_t handle, PLUGINTYPE& plugintype, IntPtr name, int32_t namelen, uint32_t& version)
{
}

RESULT System::FMOD_System_CreateDSPByPlugin(IntPtr system, uint32_t handle, IntPtr& dsp)
{
}

RESULT System::FMOD_System_SetOutputByPlugin(IntPtr system, uint32_t handle)
{
}

RESULT System::FMOD_System_GetOutputByPlugin(IntPtr system, uint32_t& handle)
{
}

RESULT System::FMOD_System_GetDSPInfoByPlugin(IntPtr system, uint32_t handle, IntPtr& description)
{
}

RESULT System::FMOD_System_RegisterDSP(IntPtr system, DSP_DESCRIPTION& description, uint32_t& handle)
{
}

RESULT System::FMOD_System_Init(IntPtr system, int32_t maxchannels, INITFLAGS flags, IntPtr extradriverdata)
{
}

RESULT System::FMOD_System_Close(IntPtr system)
{
}

RESULT System::FMOD_System_Update(IntPtr system)
{
}

RESULT System::FMOD_System_SetAdvancedSettings(IntPtr system, ADVANCEDSETTINGS& settings)
{
}

RESULT System::FMOD_System_GetAdvancedSettings(IntPtr system, ADVANCEDSETTINGS& settings)
{
}

RESULT System::FMOD_System_Set3DRolloffCallback(IntPtr system, CB_3D_ROLLOFFCALLBACK callback)
{
}

RESULT System::FMOD_System_MixerSuspend(IntPtr system)
{
}

RESULT System::FMOD_System_MixerResume(IntPtr system)
{
}

RESULT System::FMOD_System_GetDefaultMixMatrix(IntPtr system, SPEAKERMODE sourcespeakermode, SPEAKERMODE targetspeakermode, System::ArrayPtr<float> matrix, int32_t matrixhop)
{
}

RESULT System::FMOD_System_GetSpeakerModeChannels(IntPtr system, SPEAKERMODE mode, int32_t& channels)
{
}

RESULT System::FMOD_System_SetCallback(IntPtr system, SYSTEM_CALLBACK callback, SYSTEM_CALLBACK_TYPE callbackmask)
{
}

RESULT System::FMOD_System_SetSpeakerPosition(IntPtr system, SPEAKER speaker, float x, float y, bool active)
{
}

RESULT System::FMOD_System_GetSpeakerPosition(IntPtr system, SPEAKER speaker, float& x, float& y, bool& active)
{
}

RESULT System::FMOD_System_Set3DSettings(IntPtr system, float dopplerscale, float distancefactor, float rolloffscale)
{
}

RESULT System::FMOD_System_Get3DSettings(IntPtr system, float& dopplerscale, float& distancefactor, float& rolloffscale)
{
}

RESULT System::FMOD_System_Set3DNumListeners(IntPtr system, int32_t numlisteners)
{
}

RESULT System::FMOD_System_Get3DNumListeners(IntPtr system, int32_t& numlisteners)
{
}

RESULT System::FMOD_System_Set3DListenerAttributes(IntPtr system, int32_t listener, VECTOR& pos, VECTOR& vel, VECTOR& forward, VECTOR& up)
{
}

RESULT System::FMOD_System_Get3DListenerAttributes(IntPtr system, int32_t listener, VECTOR& pos, VECTOR& vel, VECTOR& forward, VECTOR& up)
{
}

RESULT System::FMOD_System_SetStreamBufferSize(IntPtr system, uint32_t filebuffersize, TIMEUNIT filebuffersizetype)
{
}

RESULT System::FMOD_System_GetStreamBufferSize(IntPtr system, uint32_t& filebuffersize, TIMEUNIT& filebuffersizetype)
{
}

RESULT System::FMOD_System_GetVersion(IntPtr system, uint32_t& version)
{
}

RESULT System::FMOD_System_GetOutputHandle(IntPtr system, IntPtr& handle)
{
}

RESULT System::FMOD_System_GetChannelsPlaying(IntPtr system, int32_t& channels, int32_t& realchannels)
{
}

RESULT System::FMOD_System_GetCPUUsage(IntPtr system, float& dsp, float& stream, float& geometry, float& update, float& total)
{
}

RESULT System::FMOD_System_GetFileUsage(IntPtr system, int64_t& sampleBytesRead, int64_t& streamBytesRead, int64_t& otherBytesRead)
{
}

RESULT System::FMOD_System_GetSoundRAM(IntPtr system, int32_t& currentalloced, int32_t& maxalloced, int32_t& total)
{
}

RESULT System::FMOD_System_CreateSound(IntPtr system, System::ArrayPtr<uint8_t> name_or_data, MODE mode, CREATESOUNDEXINFO& exinfo, IntPtr& sound)
{
}

RESULT System::FMOD_System_CreateStream(IntPtr system, System::ArrayPtr<uint8_t> name_or_data, MODE mode, CREATESOUNDEXINFO& exinfo, IntPtr& sound)
{
}

RESULT System::FMOD_System_CreateDSP(IntPtr system, DSP_DESCRIPTION& description, IntPtr& dsp)
{
}

RESULT System::FMOD_System_CreateDSPByType(IntPtr system, DSP_TYPE type, IntPtr& dsp)
{
}

RESULT System::FMOD_System_CreateChannelGroup(IntPtr system, System::ArrayPtr<uint8_t> name, IntPtr& channelgroup)
{
}

RESULT System::FMOD_System_CreateSoundGroup(IntPtr system, System::ArrayPtr<uint8_t> name, IntPtr& soundgroup)
{
}

RESULT System::FMOD_System_CreateReverb3D(IntPtr system, IntPtr& reverb)
{
}

RESULT System::FMOD_System_PlaySound(IntPtr system, IntPtr sound, IntPtr channelGroup, bool paused, IntPtr& channel)
{
}

RESULT System::FMOD_System_PlayDSP(IntPtr system, IntPtr dsp, IntPtr channelGroup, bool paused, IntPtr& channel)
{
}

RESULT System::FMOD_System_GetChannel(IntPtr system, int32_t channelid, IntPtr& channel)
{
}

RESULT System::FMOD_System_GetMasterChannelGroup(IntPtr system, IntPtr& channelgroup)
{
}

RESULT System::FMOD_System_GetMasterSoundGroup(IntPtr system, IntPtr& soundgroup)
{
}

RESULT System::FMOD_System_AttachChannelGroupToPort(IntPtr system, uint32_t portType, uint64_t portIndex, IntPtr channelgroup, bool passThru)
{
}

RESULT System::FMOD_System_DetachChannelGroupFromPort(IntPtr system, IntPtr channelgroup)
{
}

RESULT System::FMOD_System_SetReverbProperties(IntPtr system, int32_t instance, REVERB_PROPERTIES& prop)
{
}

RESULT System::FMOD_System_GetReverbProperties(IntPtr system, int32_t instance, REVERB_PROPERTIES& prop)
{
}

RESULT System::FMOD_System_LockDSP(IntPtr system)
{
}

RESULT System::FMOD_System_UnlockDSP(IntPtr system)
{
}

RESULT System::FMOD_System_GetRecordNumDrivers(IntPtr system, int32_t& numdrivers, int32_t& numconnected)
{
}

RESULT System::FMOD_System_GetRecordDriverInfo(IntPtr system, int32_t id, IntPtr name, int32_t namelen, System::Guid& guid, int32_t& systemrate, SPEAKERMODE& speakermode, int32_t& speakermodechannels, DRIVER_STATE& state)
{
}

RESULT System::FMOD_System_GetRecordPosition(IntPtr system, int32_t id, uint32_t& position)
{
}

RESULT System::FMOD_System_RecordStart(IntPtr system, int32_t id, IntPtr sound, bool loop)
{
}

RESULT System::FMOD_System_RecordStop(IntPtr system, int32_t id)
{
}

RESULT System::FMOD_System_IsRecording(IntPtr system, int32_t id, bool& recording)
{
}

RESULT System::FMOD_System_CreateGeometry(IntPtr system, int32_t maxpolygons, int32_t maxvertices, IntPtr& geometry)
{
}

RESULT System::FMOD_System_SetGeometrySettings(IntPtr system, float maxworldsize)
{
}

RESULT System::FMOD_System_GetGeometrySettings(IntPtr system, float& maxworldsize)
{
}

RESULT System::FMOD_System_LoadGeometry(IntPtr system, IntPtr data, int32_t datasize, IntPtr& geometry)
{
}

RESULT System::FMOD_System_GetGeometryOcclusion(IntPtr system, VECTOR& listener, VECTOR& source, float& direct, float& reverb)
{
}

RESULT System::FMOD_System_SetNetworkProxy(IntPtr system, System::ArrayPtr<uint8_t> proxy)
{
}

RESULT System::FMOD_System_GetNetworkProxy(IntPtr system, IntPtr proxy, int32_t proxylen)
{
}

RESULT System::FMOD_System_SetNetworkTimeout(IntPtr system, int32_t timeout)
{
}

RESULT System::FMOD_System_GetNetworkTimeout(IntPtr system, int32_t& timeout)
{
}

RESULT System::FMOD_System_SetUserData(IntPtr system, IntPtr userdata)
{
}

RESULT System::FMOD_System_GetUserData(IntPtr system, IntPtr& userdata)
{
}

System::System(IntPtr raw) : HandleBase(raw)
{
}

} // namespace FMOD
