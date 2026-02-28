#pragma once

#include <system/multicast_delegate.h>
#include <system/enum_helpers.h>
#include <system/array.h>

#include "FMOD/Studio/SYSTEM_CALLBACK_TYPE.h"
#include "FMOD/Studio/HandleBase_.h"

namespace FMOD
{
enum class RESULT;
namespace Studio
{
class _3D_ATTRIBUTES;
class ADVANCEDSETTINGS;
class Bank;
class BANK_INFO;
class BUFFER_USAGE;
class Bus;
enum class COMMANDCAPTURE_FLAGS : uint32_t;
class CommandReplay;
enum class COMMANDREPLAY_FLAGS : uint32_t;
class CPU_USAGE;
class EventDescription;
enum class INITFLAGS : uint32_t;
enum class LOAD_BANK_FLAGS : uint32_t;
enum class LOAD_MEMORY_MODE;
class SOUND_INFO;
class SOUND_INFO_INTERNAL;
using SYSTEM_CALLBACK = System::MulticastDelegate<FMOD::RESULT(IntPtr, FMOD::Studio::SYSTEM_CALLBACK_TYPE, IntPtr, IntPtr)>;
class VCA;
} // namespace Studio
} // namespace FMOD
namespace System
{
class Guid;
} // namespace System

namespace FMOD {

namespace Studio {

// Token: 0x020000DE RID: 222
class System : public HandleBase
{
    typedef System ThisType;
    typedef HandleBase BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static RESULT create(System::SharedPtr<System>& studiosystem);
    RESULT setAdvancedSettings(ADVANCEDSETTINGS settings);
    RESULT getAdvancedSettings(ADVANCEDSETTINGS& settings);
    RESULT initialize(int32_t maxchannels, INITFLAGS studioFlags, INITFLAGS flags, IntPtr extradriverdata);
    RESULT release();
    RESULT update();
    RESULT getLowLevelSystem(System::SharedPtr<System>& system);
    RESULT getEvent(System::String path, System::SharedPtr<EventDescription>& _event);
    RESULT getBus(System::String path, System::SharedPtr<Bus>& bus);
    RESULT getVCA(System::String path, System::SharedPtr<VCA>& vca);
    RESULT getBank(System::String path, System::SharedPtr<Bank>& bank);
    RESULT getEventByID(System::Guid guid, System::SharedPtr<EventDescription>& _event);
    RESULT getBusByID(System::Guid guid, System::SharedPtr<Bus>& bus);
    RESULT getVCAByID(System::Guid guid, System::SharedPtr<VCA>& vca);
    RESULT getBankByID(System::Guid guid, System::SharedPtr<Bank>& bank);
    RESULT getSoundInfo(System::String key, System::SharedPtr<SOUND_INFO>& info);
    RESULT lookupID(System::String path, System::Guid& guid);
    RESULT lookupPath(System::Guid guid, System::String& path);
    RESULT getNumListeners(int32_t& numlisteners);
    RESULT setNumListeners(int32_t numlisteners);
    RESULT getListenerAttributes(int32_t listener, _3D_ATTRIBUTES& attributes);
    RESULT setListenerAttributes(int32_t listener, _3D_ATTRIBUTES attributes);
    RESULT getListenerWeight(int32_t listener, float& weight);
    RESULT setListenerWeight(int32_t listener, float weight);
    RESULT loadBankFile(System::String name, LOAD_BANK_FLAGS flags, System::SharedPtr<Bank>& bank);
    RESULT loadBankMemory(System::ArrayPtr<uint8_t> buffer, LOAD_BANK_FLAGS flags, System::SharedPtr<Bank>& bank);
    RESULT loadBankCustom(BANK_INFO info, LOAD_BANK_FLAGS flags, System::SharedPtr<Bank>& bank);
    RESULT unloadAll();
    RESULT flushCommands();
    RESULT flushSampleLoading();
    RESULT startCommandCapture(System::String path, COMMANDCAPTURE_FLAGS flags);
    RESULT stopCommandCapture();
    RESULT loadCommandReplay(System::String path, COMMANDREPLAY_FLAGS flags, System::SharedPtr<CommandReplay>& replay);
    RESULT getBankCount(int32_t& count);
    RESULT getBankList(System::ArrayPtr<System::SharedPtr<Bank>>& array);
    RESULT getCPUUsage(CPU_USAGE& usage);
    RESULT getBufferUsage(BUFFER_USAGE& usage);
    RESULT resetBufferUsage();
    RESULT setCallback(SYSTEM_CALLBACK callback, SYSTEM_CALLBACK_TYPE callbackmask = FMOD::Studio::SYSTEM_CALLBACK_TYPE::ALL);
    RESULT getUserData(IntPtr& userdata);
    RESULT setUserData(IntPtr userdata);
    
    System(IntPtr raw);
    
protected:

    bool isValidInternal() override;
    
private:

    static RESULT FMOD_Studio_System_Create(IntPtr& studiosystem, uint32_t headerversion);
    static bool FMOD_Studio_System_IsValid(IntPtr studiosystem);
    static RESULT FMOD_Studio_System_SetAdvancedSettings(IntPtr studiosystem, ADVANCEDSETTINGS& settings);
    static RESULT FMOD_Studio_System_GetAdvancedSettings(IntPtr studiosystem, ADVANCEDSETTINGS& settings);
    static RESULT FMOD_Studio_System_Initialize(IntPtr studiosystem, int32_t maxchannels, INITFLAGS studioFlags, INITFLAGS flags, IntPtr extradriverdata);
    static RESULT FMOD_Studio_System_Release(IntPtr studiosystem);
    static RESULT FMOD_Studio_System_Update(IntPtr studiosystem);
    static RESULT FMOD_Studio_System_GetLowLevelSystem(IntPtr studiosystem, IntPtr& system);
    static RESULT FMOD_Studio_System_GetEvent(IntPtr studiosystem, System::ArrayPtr<uint8_t> path, IntPtr& description);
    static RESULT FMOD_Studio_System_GetBus(IntPtr studiosystem, System::ArrayPtr<uint8_t> path, IntPtr& bus);
    static RESULT FMOD_Studio_System_GetVCA(IntPtr studiosystem, System::ArrayPtr<uint8_t> path, IntPtr& vca);
    static RESULT FMOD_Studio_System_GetBank(IntPtr studiosystem, System::ArrayPtr<uint8_t> path, IntPtr& bank);
    static RESULT FMOD_Studio_System_GetEventByID(IntPtr studiosystem, System::Guid& guid, IntPtr& description);
    static RESULT FMOD_Studio_System_GetBusByID(IntPtr studiosystem, System::Guid& guid, IntPtr& bus);
    static RESULT FMOD_Studio_System_GetVCAByID(IntPtr studiosystem, System::Guid& guid, IntPtr& vca);
    static RESULT FMOD_Studio_System_GetBankByID(IntPtr studiosystem, System::Guid& guid, IntPtr& bank);
    static RESULT FMOD_Studio_System_GetSoundInfo(IntPtr studiosystem, System::ArrayPtr<uint8_t> key, SOUND_INFO_INTERNAL& info);
    static RESULT FMOD_Studio_System_LookupID(IntPtr studiosystem, System::ArrayPtr<uint8_t> path, System::Guid& guid);
    static RESULT FMOD_Studio_System_LookupPath(IntPtr studiosystem, System::Guid& guid, System::ArrayPtr<uint8_t> path, int32_t size, int32_t& retrieved);
    static RESULT FMOD_Studio_System_GetNumListeners(IntPtr studiosystem, int32_t& numlisteners);
    static RESULT FMOD_Studio_System_SetNumListeners(IntPtr studiosystem, int32_t numlisteners);
    static RESULT FMOD_Studio_System_GetListenerAttributes(IntPtr studiosystem, int32_t listener, _3D_ATTRIBUTES& attributes);
    static RESULT FMOD_Studio_System_SetListenerAttributes(IntPtr studiosystem, int32_t listener, _3D_ATTRIBUTES& attributes);
    static RESULT FMOD_Studio_System_GetListenerWeight(IntPtr studiosystem, int32_t listener, float& weight);
    static RESULT FMOD_Studio_System_SetListenerWeight(IntPtr studiosystem, int32_t listener, float weight);
    static RESULT FMOD_Studio_System_LoadBankFile(IntPtr studiosystem, System::ArrayPtr<uint8_t> filename, LOAD_BANK_FLAGS flags, IntPtr& bank);
    static RESULT FMOD_Studio_System_LoadBankMemory(IntPtr studiosystem, System::ArrayPtr<uint8_t> buffer, int32_t length, LOAD_MEMORY_MODE mode, LOAD_BANK_FLAGS flags, IntPtr& bank);
    static RESULT FMOD_Studio_System_LoadBankCustom(IntPtr studiosystem, BANK_INFO& info, LOAD_BANK_FLAGS flags, IntPtr& bank);
    static RESULT FMOD_Studio_System_UnloadAll(IntPtr studiosystem);
    static RESULT FMOD_Studio_System_FlushCommands(IntPtr studiosystem);
    static RESULT FMOD_Studio_System_FlushSampleLoading(IntPtr studiosystem);
    static RESULT FMOD_Studio_System_StartCommandCapture(IntPtr studiosystem, System::ArrayPtr<uint8_t> path, COMMANDCAPTURE_FLAGS flags);
    static RESULT FMOD_Studio_System_StopCommandCapture(IntPtr studiosystem);
    static RESULT FMOD_Studio_System_LoadCommandReplay(IntPtr studiosystem, System::ArrayPtr<uint8_t> path, COMMANDREPLAY_FLAGS flags, IntPtr& commandReplay);
    static RESULT FMOD_Studio_System_GetBankCount(IntPtr studiosystem, int32_t& count);
    static RESULT FMOD_Studio_System_GetBankList(IntPtr studiosystem, System::ArrayPtr<IntPtr> array, int32_t capacity, int32_t& count);
    static RESULT FMOD_Studio_System_GetCPUUsage(IntPtr studiosystem, CPU_USAGE& usage);
    static RESULT FMOD_Studio_System_GetBufferUsage(IntPtr studiosystem, BUFFER_USAGE& usage);
    static RESULT FMOD_Studio_System_ResetBufferUsage(IntPtr studiosystem);
    static RESULT FMOD_Studio_System_SetCallback(IntPtr studiosystem, SYSTEM_CALLBACK callback, SYSTEM_CALLBACK_TYPE callbackmask);
    static RESULT FMOD_Studio_System_GetUserData(IntPtr studiosystem, IntPtr& userdata);
    static RESULT FMOD_Studio_System_SetUserData(IntPtr studiosystem, IntPtr userdata);
    
};

} // namespace Studio
} // namespace FMOD


