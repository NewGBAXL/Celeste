#pragma once

#include <system/multicast_delegate.h>
#include <system/enum_helpers.h>
#include <system/array.h>

#include "FMOD/SYSTEM_CALLBACK_TYPE_.h"
#include "FMOD/HandleBase.h"

namespace FMOD
{
class ADVANCEDSETTINGS;
using CB_3D_ROLLOFFCALLBACK = System::MulticastDelegate<float(IntPtr, float)>;
class Channel;
class ChannelGroup;
class CREATESOUNDEXINFO;
enum class DRIVER_STATE : uint32_t;
class DSP;
class DSP_DESCRIPTION;
enum class DSP_TYPE;
class Geometry;
enum class INITFLAGS : uint32_t;
enum class MODE : uint32_t;
enum class OUTPUTTYPE;
enum class PLUGINTYPE;
enum class RESULT;
using FILE_ASYNCCANCELCALLBACK = System::MulticastDelegate<FMOD::RESULT(IntPtr, IntPtr)>;
using FILE_ASYNCREADCALLBACK = System::MulticastDelegate<FMOD::RESULT(IntPtr, IntPtr, IntPtr)>;
using FILE_CLOSECALLBACK = System::MulticastDelegate<FMOD::RESULT(IntPtr, IntPtr)>;
using FILE_READCALLBACK = System::MulticastDelegate<FMOD::RESULT(IntPtr, IntPtr, uint32_t, uint32_t&, IntPtr)>;
using FILE_SEEKCALLBACK = System::MulticastDelegate<FMOD::RESULT(IntPtr, uint32_t, IntPtr)>;
class REVERB_PROPERTIES;
class Reverb3D;
class Sound;
class SoundGroup;
enum class SPEAKER;
enum class SPEAKERMODE;
class StringWrapper;
using FILE_OPENCALLBACK = System::MulticastDelegate<FMOD::RESULT(FMOD::StringWrapper, uint32_t&, IntPtr&, IntPtr)>;
using SYSTEM_CALLBACK = System::MulticastDelegate<FMOD::RESULT(IntPtr, FMOD::SYSTEM_CALLBACK_TYPE, IntPtr, IntPtr, IntPtr)>;
enum class TIMEUNIT : uint32_t;
class VECTOR;
} // namespace FMOD
namespace System
{
class Guid;
namespace Text
{
class StringBuilder;
} // namespace Text
} // namespace System

namespace FMOD {

// Token: 0x02000041 RID: 65
class System : public HandleBase
{
    typedef System ThisType;
    typedef HandleBase BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RESULT release();
    RESULT setOutput(OUTPUTTYPE output);
    RESULT getOutput(OUTPUTTYPE& output);
    RESULT getNumDrivers(int32_t& numdrivers);
    RESULT getDriverInfo(int32_t id, System::SharedPtr<System::Text::StringBuilder> name, int32_t namelen, System::Guid& guid, int32_t& systemrate, SPEAKERMODE& speakermode, int32_t& speakermodechannels);
    RESULT setDriver(int32_t driver);
    RESULT getDriver(int32_t& driver);
    RESULT setSoftwareChannels(int32_t numsoftwarechannels);
    RESULT getSoftwareChannels(int32_t& numsoftwarechannels);
    RESULT setSoftwareFormat(int32_t samplerate, SPEAKERMODE speakermode, int32_t numrawspeakers);
    RESULT getSoftwareFormat(int32_t& samplerate, SPEAKERMODE& speakermode, int32_t& numrawspeakers);
    RESULT setDSPBufferSize(uint32_t bufferlength, int32_t numbuffers);
    RESULT getDSPBufferSize(uint32_t& bufferlength, int32_t& numbuffers);
    RESULT setFileSystem(FILE_OPENCALLBACK useropen, FILE_CLOSECALLBACK userclose, FILE_READCALLBACK userread, FILE_SEEKCALLBACK userseek, FILE_ASYNCREADCALLBACK userasyncread, FILE_ASYNCCANCELCALLBACK userasynccancel, int32_t blockalign);
    RESULT attachFileSystem(FILE_OPENCALLBACK useropen, FILE_CLOSECALLBACK userclose, FILE_READCALLBACK userread, FILE_SEEKCALLBACK userseek);
    RESULT setAdvancedSettings(ADVANCEDSETTINGS& settings);
    RESULT getAdvancedSettings(ADVANCEDSETTINGS& settings);
    RESULT setCallback(SYSTEM_CALLBACK callback, SYSTEM_CALLBACK_TYPE callbackmask = FMOD::SYSTEM_CALLBACK_TYPE::ALL);
    RESULT setPluginPath(System::String path);
    RESULT loadPlugin(System::String filename, uint32_t& handle, uint32_t priority = 0U);
    RESULT unloadPlugin(uint32_t handle);
    RESULT getNumNestedPlugins(uint32_t handle, int32_t& count);
    RESULT getNestedPlugin(uint32_t handle, int32_t index, uint32_t& nestedhandle);
    RESULT getNumPlugins(PLUGINTYPE plugintype, int32_t& numplugins);
    RESULT getPluginHandle(PLUGINTYPE plugintype, int32_t index, uint32_t& handle);
    RESULT getPluginInfo(uint32_t handle, PLUGINTYPE& plugintype, System::SharedPtr<System::Text::StringBuilder> name, int32_t namelen, uint32_t& version);
    RESULT setOutputByPlugin(uint32_t handle);
    RESULT getOutputByPlugin(uint32_t& handle);
    RESULT createDSPByPlugin(uint32_t handle, System::SharedPtr<DSP>& dsp);
    RESULT getDSPInfoByPlugin(uint32_t handle, IntPtr& description);
    RESULT registerDSP(DSP_DESCRIPTION& description, uint32_t& handle);
    RESULT init(int32_t maxchannels, INITFLAGS flags, IntPtr extradriverdata);
    RESULT close();
    RESULT update();
    RESULT setSpeakerPosition(SPEAKER speaker, float x, float y, bool active);
    RESULT getSpeakerPosition(SPEAKER speaker, float& x, float& y, bool& active);
    RESULT setStreamBufferSize(uint32_t filebuffersize, TIMEUNIT filebuffersizetype);
    RESULT getStreamBufferSize(uint32_t& filebuffersize, TIMEUNIT& filebuffersizetype);
    RESULT set3DSettings(float dopplerscale, float distancefactor, float rolloffscale);
    RESULT get3DSettings(float& dopplerscale, float& distancefactor, float& rolloffscale);
    RESULT set3DNumListeners(int32_t numlisteners);
    RESULT get3DNumListeners(int32_t& numlisteners);
    RESULT set3DListenerAttributes(int32_t listener, VECTOR& pos, VECTOR& vel, VECTOR& forward, VECTOR& up);
    RESULT get3DListenerAttributes(int32_t listener, VECTOR& pos, VECTOR& vel, VECTOR& forward, VECTOR& up);
    RESULT set3DRolloffCallback(CB_3D_ROLLOFFCALLBACK callback);
    RESULT mixerSuspend();
    RESULT mixerResume();
    RESULT getDefaultMixMatrix(SPEAKERMODE sourcespeakermode, SPEAKERMODE targetspeakermode, System::ArrayPtr<float> matrix, int32_t matrixhop);
    RESULT getSpeakerModeChannels(SPEAKERMODE mode, int32_t& channels);
    RESULT getVersion(uint32_t& version);
    RESULT getOutputHandle(IntPtr& handle);
    RESULT getChannelsPlaying(int32_t& channels, int32_t& realchannels);
    RESULT getCPUUsage(float& dsp, float& stream, float& geometry, float& update, float& total);
    RESULT getFileUsage(int64_t& sampleBytesRead, int64_t& streamBytesRead, int64_t& otherBytesRead);
    RESULT getSoundRAM(int32_t& currentalloced, int32_t& maxalloced, int32_t& total);
    RESULT createSound(System::String name, MODE mode, CREATESOUNDEXINFO& exinfo, System::SharedPtr<Sound>& sound);
    RESULT createSound(System::ArrayPtr<uint8_t> data, MODE mode, CREATESOUNDEXINFO& exinfo, System::SharedPtr<Sound>& sound);
    RESULT createSound(System::String name, MODE mode, System::SharedPtr<Sound>& sound);
    RESULT createStream(System::String name, MODE mode, CREATESOUNDEXINFO& exinfo, System::SharedPtr<Sound>& sound);
    RESULT createStream(System::ArrayPtr<uint8_t> data, MODE mode, CREATESOUNDEXINFO& exinfo, System::SharedPtr<Sound>& sound);
    RESULT createStream(System::String name, MODE mode, System::SharedPtr<Sound>& sound);
    RESULT createDSP(DSP_DESCRIPTION& description, System::SharedPtr<DSP>& dsp);
    RESULT createDSPByType(DSP_TYPE type, System::SharedPtr<DSP>& dsp);
    RESULT createChannelGroup(System::String name, System::SharedPtr<ChannelGroup>& channelgroup);
    RESULT createSoundGroup(System::String name, System::SharedPtr<SoundGroup>& soundgroup);
    RESULT createReverb3D(System::SharedPtr<Reverb3D>& reverb);
    RESULT playSound(System::SharedPtr<Sound> sound, System::SharedPtr<ChannelGroup> channelGroup, bool paused, System::SharedPtr<Channel>& channel);
    RESULT playDSP(System::SharedPtr<DSP> dsp, System::SharedPtr<ChannelGroup> channelGroup, bool paused, System::SharedPtr<Channel>& channel);
    RESULT getChannel(int32_t channelid, System::SharedPtr<Channel>& channel);
    RESULT getMasterChannelGroup(System::SharedPtr<ChannelGroup>& channelgroup);
    RESULT getMasterSoundGroup(System::SharedPtr<SoundGroup>& soundgroup);
    RESULT attachChannelGroupToPort(uint32_t portType, uint64_t portIndex, System::SharedPtr<ChannelGroup> channelgroup, bool passThru = false);
    RESULT detachChannelGroupFromPort(System::SharedPtr<ChannelGroup> channelgroup);
    RESULT setReverbProperties(int32_t instance, REVERB_PROPERTIES& prop);
    RESULT getReverbProperties(int32_t instance, REVERB_PROPERTIES& prop);
    RESULT lockDSP();
    RESULT unlockDSP();
    RESULT getRecordNumDrivers(int32_t& numdrivers, int32_t& numconnected);
    RESULT getRecordDriverInfo(int32_t id, System::SharedPtr<System::Text::StringBuilder> name, int32_t namelen, System::Guid& guid, int32_t& systemrate, SPEAKERMODE& speakermode, int32_t& speakermodechannels, DRIVER_STATE& state);
    RESULT getRecordPosition(int32_t id, uint32_t& position);
    RESULT recordStart(int32_t id, System::SharedPtr<Sound> sound, bool loop);
    RESULT recordStop(int32_t id);
    RESULT isRecording(int32_t id, bool& recording);
    RESULT createGeometry(int32_t maxpolygons, int32_t maxvertices, System::SharedPtr<Geometry>& geometry);
    RESULT setGeometrySettings(float maxworldsize);
    RESULT getGeometrySettings(float& maxworldsize);
    RESULT loadGeometry(IntPtr data, int32_t datasize, System::SharedPtr<Geometry>& geometry);
    RESULT getGeometryOcclusion(VECTOR& listener, VECTOR& source, float& direct, float& reverb);
    RESULT setNetworkProxy(System::String proxy);
    RESULT getNetworkProxy(System::SharedPtr<System::Text::StringBuilder> proxy, int32_t proxylen);
    RESULT setNetworkTimeout(int32_t timeout);
    RESULT getNetworkTimeout(int32_t& timeout);
    RESULT setUserData(IntPtr userdata);
    RESULT getUserData(IntPtr& userdata);
    
    System(IntPtr raw);
    
private:

    static RESULT FMOD_System_Release(IntPtr system);
    static RESULT FMOD_System_SetOutput(IntPtr system, OUTPUTTYPE output);
    static RESULT FMOD_System_GetOutput(IntPtr system, OUTPUTTYPE& output);
    static RESULT FMOD_System_GetNumDrivers(IntPtr system, int32_t& numdrivers);
    static RESULT FMOD_System_GetDriverInfo(IntPtr system, int32_t id, IntPtr name, int32_t namelen, System::Guid& guid, int32_t& systemrate, SPEAKERMODE& speakermode, int32_t& speakermodechannels);
    static RESULT FMOD_System_SetDriver(IntPtr system, int32_t driver);
    static RESULT FMOD_System_GetDriver(IntPtr system, int32_t& driver);
    static RESULT FMOD_System_SetSoftwareChannels(IntPtr system, int32_t numsoftwarechannels);
    static RESULT FMOD_System_GetSoftwareChannels(IntPtr system, int32_t& numsoftwarechannels);
    static RESULT FMOD_System_SetSoftwareFormat(IntPtr system, int32_t samplerate, SPEAKERMODE speakermode, int32_t numrawspeakers);
    static RESULT FMOD_System_GetSoftwareFormat(IntPtr system, int32_t& samplerate, SPEAKERMODE& speakermode, int32_t& numrawspeakers);
    static RESULT FMOD_System_SetDSPBufferSize(IntPtr system, uint32_t bufferlength, int32_t numbuffers);
    static RESULT FMOD_System_GetDSPBufferSize(IntPtr system, uint32_t& bufferlength, int32_t& numbuffers);
    static RESULT FMOD_System_SetFileSystem(IntPtr system, FILE_OPENCALLBACK useropen, FILE_CLOSECALLBACK userclose, FILE_READCALLBACK userread, FILE_SEEKCALLBACK userseek, FILE_ASYNCREADCALLBACK userasyncread, FILE_ASYNCCANCELCALLBACK userasynccancel, int32_t blockalign);
    static RESULT FMOD_System_AttachFileSystem(IntPtr system, FILE_OPENCALLBACK useropen, FILE_CLOSECALLBACK userclose, FILE_READCALLBACK userread, FILE_SEEKCALLBACK userseek);
    static RESULT FMOD_System_SetPluginPath(IntPtr system, System::ArrayPtr<uint8_t> path);
    static RESULT FMOD_System_LoadPlugin(IntPtr system, System::ArrayPtr<uint8_t> filename, uint32_t& handle, uint32_t priority);
    static RESULT FMOD_System_UnloadPlugin(IntPtr system, uint32_t handle);
    static RESULT FMOD_System_GetNumNestedPlugins(IntPtr system, uint32_t handle, int32_t& count);
    static RESULT FMOD_System_GetNestedPlugin(IntPtr system, uint32_t handle, int32_t index, uint32_t& nestedhandle);
    static RESULT FMOD_System_GetNumPlugins(IntPtr system, PLUGINTYPE plugintype, int32_t& numplugins);
    static RESULT FMOD_System_GetPluginHandle(IntPtr system, PLUGINTYPE plugintype, int32_t index, uint32_t& handle);
    static RESULT FMOD_System_GetPluginInfo(IntPtr system, uint32_t handle, PLUGINTYPE& plugintype, IntPtr name, int32_t namelen, uint32_t& version);
    static RESULT FMOD_System_CreateDSPByPlugin(IntPtr system, uint32_t handle, IntPtr& dsp);
    static RESULT FMOD_System_SetOutputByPlugin(IntPtr system, uint32_t handle);
    static RESULT FMOD_System_GetOutputByPlugin(IntPtr system, uint32_t& handle);
    static RESULT FMOD_System_GetDSPInfoByPlugin(IntPtr system, uint32_t handle, IntPtr& description);
    static RESULT FMOD_System_RegisterDSP(IntPtr system, DSP_DESCRIPTION& description, uint32_t& handle);
    static RESULT FMOD_System_Init(IntPtr system, int32_t maxchannels, INITFLAGS flags, IntPtr extradriverdata);
    static RESULT FMOD_System_Close(IntPtr system);
    static RESULT FMOD_System_Update(IntPtr system);
    static RESULT FMOD_System_SetAdvancedSettings(IntPtr system, ADVANCEDSETTINGS& settings);
    static RESULT FMOD_System_GetAdvancedSettings(IntPtr system, ADVANCEDSETTINGS& settings);
    static RESULT FMOD_System_Set3DRolloffCallback(IntPtr system, CB_3D_ROLLOFFCALLBACK callback);
    static RESULT FMOD_System_MixerSuspend(IntPtr system);
    static RESULT FMOD_System_MixerResume(IntPtr system);
    static RESULT FMOD_System_GetDefaultMixMatrix(IntPtr system, SPEAKERMODE sourcespeakermode, SPEAKERMODE targetspeakermode, System::ArrayPtr<float> matrix, int32_t matrixhop);
    static RESULT FMOD_System_GetSpeakerModeChannels(IntPtr system, SPEAKERMODE mode, int32_t& channels);
    static RESULT FMOD_System_SetCallback(IntPtr system, SYSTEM_CALLBACK callback, SYSTEM_CALLBACK_TYPE callbackmask);
    static RESULT FMOD_System_SetSpeakerPosition(IntPtr system, SPEAKER speaker, float x, float y, bool active);
    static RESULT FMOD_System_GetSpeakerPosition(IntPtr system, SPEAKER speaker, float& x, float& y, bool& active);
    static RESULT FMOD_System_Set3DSettings(IntPtr system, float dopplerscale, float distancefactor, float rolloffscale);
    static RESULT FMOD_System_Get3DSettings(IntPtr system, float& dopplerscale, float& distancefactor, float& rolloffscale);
    static RESULT FMOD_System_Set3DNumListeners(IntPtr system, int32_t numlisteners);
    static RESULT FMOD_System_Get3DNumListeners(IntPtr system, int32_t& numlisteners);
    static RESULT FMOD_System_Set3DListenerAttributes(IntPtr system, int32_t listener, VECTOR& pos, VECTOR& vel, VECTOR& forward, VECTOR& up);
    static RESULT FMOD_System_Get3DListenerAttributes(IntPtr system, int32_t listener, VECTOR& pos, VECTOR& vel, VECTOR& forward, VECTOR& up);
    static RESULT FMOD_System_SetStreamBufferSize(IntPtr system, uint32_t filebuffersize, TIMEUNIT filebuffersizetype);
    static RESULT FMOD_System_GetStreamBufferSize(IntPtr system, uint32_t& filebuffersize, TIMEUNIT& filebuffersizetype);
    static RESULT FMOD_System_GetVersion(IntPtr system, uint32_t& version);
    static RESULT FMOD_System_GetOutputHandle(IntPtr system, IntPtr& handle);
    static RESULT FMOD_System_GetChannelsPlaying(IntPtr system, int32_t& channels, int32_t& realchannels);
    static RESULT FMOD_System_GetCPUUsage(IntPtr system, float& dsp, float& stream, float& geometry, float& update, float& total);
    static RESULT FMOD_System_GetFileUsage(IntPtr system, int64_t& sampleBytesRead, int64_t& streamBytesRead, int64_t& otherBytesRead);
    static RESULT FMOD_System_GetSoundRAM(IntPtr system, int32_t& currentalloced, int32_t& maxalloced, int32_t& total);
    static RESULT FMOD_System_CreateSound(IntPtr system, System::ArrayPtr<uint8_t> name_or_data, MODE mode, CREATESOUNDEXINFO& exinfo, IntPtr& sound);
    static RESULT FMOD_System_CreateStream(IntPtr system, System::ArrayPtr<uint8_t> name_or_data, MODE mode, CREATESOUNDEXINFO& exinfo, IntPtr& sound);
    static RESULT FMOD_System_CreateDSP(IntPtr system, DSP_DESCRIPTION& description, IntPtr& dsp);
    static RESULT FMOD_System_CreateDSPByType(IntPtr system, DSP_TYPE type, IntPtr& dsp);
    static RESULT FMOD_System_CreateChannelGroup(IntPtr system, System::ArrayPtr<uint8_t> name, IntPtr& channelgroup);
    static RESULT FMOD_System_CreateSoundGroup(IntPtr system, System::ArrayPtr<uint8_t> name, IntPtr& soundgroup);
    static RESULT FMOD_System_CreateReverb3D(IntPtr system, IntPtr& reverb);
    static RESULT FMOD_System_PlaySound(IntPtr system, IntPtr sound, IntPtr channelGroup, bool paused, IntPtr& channel);
    static RESULT FMOD_System_PlayDSP(IntPtr system, IntPtr dsp, IntPtr channelGroup, bool paused, IntPtr& channel);
    static RESULT FMOD_System_GetChannel(IntPtr system, int32_t channelid, IntPtr& channel);
    static RESULT FMOD_System_GetMasterChannelGroup(IntPtr system, IntPtr& channelgroup);
    static RESULT FMOD_System_GetMasterSoundGroup(IntPtr system, IntPtr& soundgroup);
    static RESULT FMOD_System_AttachChannelGroupToPort(IntPtr system, uint32_t portType, uint64_t portIndex, IntPtr channelgroup, bool passThru);
    static RESULT FMOD_System_DetachChannelGroupFromPort(IntPtr system, IntPtr channelgroup);
    static RESULT FMOD_System_SetReverbProperties(IntPtr system, int32_t instance, REVERB_PROPERTIES& prop);
    static RESULT FMOD_System_GetReverbProperties(IntPtr system, int32_t instance, REVERB_PROPERTIES& prop);
    static RESULT FMOD_System_LockDSP(IntPtr system);
    static RESULT FMOD_System_UnlockDSP(IntPtr system);
    static RESULT FMOD_System_GetRecordNumDrivers(IntPtr system, int32_t& numdrivers, int32_t& numconnected);
    static RESULT FMOD_System_GetRecordDriverInfo(IntPtr system, int32_t id, IntPtr name, int32_t namelen, System::Guid& guid, int32_t& systemrate, SPEAKERMODE& speakermode, int32_t& speakermodechannels, DRIVER_STATE& state);
    static RESULT FMOD_System_GetRecordPosition(IntPtr system, int32_t id, uint32_t& position);
    static RESULT FMOD_System_RecordStart(IntPtr system, int32_t id, IntPtr sound, bool loop);
    static RESULT FMOD_System_RecordStop(IntPtr system, int32_t id);
    static RESULT FMOD_System_IsRecording(IntPtr system, int32_t id, bool& recording);
    static RESULT FMOD_System_CreateGeometry(IntPtr system, int32_t maxpolygons, int32_t maxvertices, IntPtr& geometry);
    static RESULT FMOD_System_SetGeometrySettings(IntPtr system, float maxworldsize);
    static RESULT FMOD_System_GetGeometrySettings(IntPtr system, float& maxworldsize);
    static RESULT FMOD_System_LoadGeometry(IntPtr system, IntPtr data, int32_t datasize, IntPtr& geometry);
    static RESULT FMOD_System_GetGeometryOcclusion(IntPtr system, VECTOR& listener, VECTOR& source, float& direct, float& reverb);
    static RESULT FMOD_System_SetNetworkProxy(IntPtr system, System::ArrayPtr<uint8_t> proxy);
    static RESULT FMOD_System_GetNetworkProxy(IntPtr system, IntPtr proxy, int32_t proxylen);
    static RESULT FMOD_System_SetNetworkTimeout(IntPtr system, int32_t timeout);
    static RESULT FMOD_System_GetNetworkTimeout(IntPtr system, int32_t& timeout);
    static RESULT FMOD_System_SetUserData(IntPtr system, IntPtr userdata);
    static RESULT FMOD_System_GetUserData(IntPtr system, IntPtr& userdata);
    
};

} // namespace FMOD


