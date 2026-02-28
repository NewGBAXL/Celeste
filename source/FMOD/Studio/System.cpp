#include "FMOD/Studio/System.h"

#include <system/type_info.h>
#include <system/text/encoding.h>
#include <system/runtime/interop_services/marshal.h>
#include <system/object_ext.h>
#include <system/guid.h>

#include "FMOD/Studio/VCA.h"
#include "FMOD/Studio/SOUND_INFO_INTERNAL.h"
#include "FMOD/Studio/SOUND_INFO.h"
#include "FMOD/Studio/LOAD_MEMORY_MODE.h"
#include "FMOD/Studio/LOAD_BANK_FLAGS.h"
#include "FMOD/Studio/INITFLAGS_.h"
#include "FMOD/Studio/EventDescription.h"
#include "FMOD/Studio/CPU_USAGE.h"
#include "FMOD/Studio/COMMANDREPLAY_FLAGS.h"
#include "FMOD/Studio/CommandReplay.h"
#include "FMOD/Studio/COMMANDCAPTURE_FLAGS.h"
#include "FMOD/Studio/Bus.h"
#include "FMOD/Studio/BUFFER_USAGE.h"
#include "FMOD/Studio/BANK_INFO.h"
#include "FMOD/Studio/Bank.h"
#include "FMOD/Studio/ADVANCEDSETTINGS_.h"
#include "FMOD/Studio/_3D_ATTRIBUTES.h"
#include "FMOD/RESULT.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(1790954241u, ::FMOD::Studio::System, ThisTypeBaseTypesInfo);

RESULT System::create(System::SharedPtr<System>& studiosystem)
{
    studiosystem.reset();
    IntPtr raw;
    RESULT result = System::FMOD_Studio_System_Create(raw, 69652U);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    studiosystem = System::MakeObject<System>(raw);
    return result;
}

RESULT System::setAdvancedSettings(ADVANCEDSETTINGS settings)
{
    settings.cbsize = System::Runtime::InteropServices::Marshal::SizeOf(System::ObjectExt::GetType<ADVANCEDSETTINGS>());
    return System::FMOD_Studio_System_SetAdvancedSettings(this->rawPtr, System::Ref(settings));
}

RESULT System::getAdvancedSettings(ADVANCEDSETTINGS& settings)
{
    settings.cbsize = System::Runtime::InteropServices::Marshal::SizeOf(System::ObjectExt::GetType<ADVANCEDSETTINGS>());
    return System::FMOD_Studio_System_GetAdvancedSettings(this->rawPtr, settings);
}

RESULT System::initialize(int32_t maxchannels, INITFLAGS studioFlags, INITFLAGS flags, IntPtr extradriverdata)
{
    return System::FMOD_Studio_System_Initialize(this->rawPtr, maxchannels, studioFlags, flags, extradriverdata);
}

RESULT System::release()
{
    return System::FMOD_Studio_System_Release(this->rawPtr);
}

RESULT System::update()
{
    return System::FMOD_Studio_System_Update(this->rawPtr);
}

RESULT System::getLowLevelSystem(System::SharedPtr<System>& system)
{
    system.reset();
    IntPtr raw = 0;
    RESULT result = System::FMOD_Studio_System_GetLowLevelSystem(this->rawPtr, raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    system = System::MakeObject<System>(raw);
    return result;
}

RESULT System::getEvent(System::String path, System::SharedPtr<EventDescription>& _event)
{
    _event.reset();
    IntPtr raw = 0;
    RESULT result = System::FMOD_Studio_System_GetEvent(this->rawPtr, System::Text::Encoding::get_UTF8()->GetBytes(path + u"\u0000"), raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    _event = System::MakeObject<EventDescription>(raw);
    return result;
}

RESULT System::getBus(System::String path, System::SharedPtr<Bus>& bus)
{
    bus.reset();
    IntPtr raw = 0;
    RESULT result = System::FMOD_Studio_System_GetBus(this->rawPtr, System::Text::Encoding::get_UTF8()->GetBytes(path + u"\u0000"), raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    bus = System::MakeObject<Bus>(raw);
    return result;
}

RESULT System::getVCA(System::String path, System::SharedPtr<VCA>& vca)
{
    vca.reset();
    IntPtr raw = 0;
    RESULT result = System::FMOD_Studio_System_GetVCA(this->rawPtr, System::Text::Encoding::get_UTF8()->GetBytes(path + u"\u0000"), raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    vca = System::MakeObject<VCA>(raw);
    return result;
}

RESULT System::getBank(System::String path, System::SharedPtr<Bank>& bank)
{
    bank.reset();
    IntPtr raw = 0;
    RESULT result = System::FMOD_Studio_System_GetBank(this->rawPtr, System::Text::Encoding::get_UTF8()->GetBytes(path + u"\u0000"), raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    bank = System::MakeObject<Bank>(raw);
    return result;
}

RESULT System::getEventByID(System::Guid guid, System::SharedPtr<EventDescription>& _event)
{
    _event.reset();
    IntPtr raw = 0;
    RESULT result = System::FMOD_Studio_System_GetEventByID(this->rawPtr, System::Ref(guid), raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    _event = System::MakeObject<EventDescription>(raw);
    return result;
}

RESULT System::getBusByID(System::Guid guid, System::SharedPtr<Bus>& bus)
{
    bus.reset();
    IntPtr raw = 0;
    RESULT result = System::FMOD_Studio_System_GetBusByID(this->rawPtr, System::Ref(guid), raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    bus = System::MakeObject<Bus>(raw);
    return result;
}

RESULT System::getVCAByID(System::Guid guid, System::SharedPtr<VCA>& vca)
{
    vca.reset();
    IntPtr raw = 0;
    RESULT result = System::FMOD_Studio_System_GetVCAByID(this->rawPtr, System::Ref(guid), raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    vca = System::MakeObject<VCA>(raw);
    return result;
}

RESULT System::getBankByID(System::Guid guid, System::SharedPtr<Bank>& bank)
{
    bank.reset();
    IntPtr raw = 0;
    RESULT result = System::FMOD_Studio_System_GetBankByID(this->rawPtr, System::Ref(guid), raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    bank = System::MakeObject<Bank>(raw);
    return result;
}

RESULT System::getSoundInfo(System::String key, System::SharedPtr<SOUND_INFO>& info)
{
    SOUND_INFO_INTERNAL sound_INFO_INTERNAL;
    RESULT result = System::FMOD_Studio_System_GetSoundInfo(this->rawPtr, System::Text::Encoding::get_UTF8()->GetBytes(key + u"\u0000"), sound_INFO_INTERNAL);
    if (result != FMOD::RESULT::OK)
    {
        info = System::MakeObject<SOUND_INFO>();
        return result;
    }
    sound_INFO_INTERNAL.assign(info);
    return result;
}

RESULT System::lookupID(System::String path, System::Guid& guid)
{
    return System::FMOD_Studio_System_LookupID(this->rawPtr, System::Text::Encoding::get_UTF8()->GetBytes(path + u"\u0000"), guid);
}

RESULT System::lookupPath(System::Guid guid, System::String& path)
{
    path.reset();
    System::ArrayPtr<uint8_t> array = System::MakeArray<uint8_t>(256, 0);
    int32_t num = 0;
    RESULT result = System::FMOD_Studio_System_LookupPath(this->rawPtr, System::Ref(guid), array, array->get_Length(), num);
    if (result == FMOD::RESULT::ERR_TRUNCATED)
    {
        array = System::MakeArray<uint8_t>(num, 0);
        result = System::FMOD_Studio_System_LookupPath(this->rawPtr, System::Ref(guid), array, array->get_Length(), num);
    }
    if (result == FMOD::RESULT::OK)
    {
        path = System::Text::Encoding::get_UTF8()->GetString(array, 0, num - 1);
    }
    return result;
}

RESULT System::getNumListeners(int32_t& numlisteners)
{
    return System::FMOD_Studio_System_GetNumListeners(this->rawPtr, numlisteners);
}

RESULT System::setNumListeners(int32_t numlisteners)
{
    return System::FMOD_Studio_System_SetNumListeners(this->rawPtr, numlisteners);
}

RESULT System::getListenerAttributes(int32_t listener, _3D_ATTRIBUTES& attributes)
{
    return System::FMOD_Studio_System_GetListenerAttributes(this->rawPtr, listener, attributes);
}

RESULT System::setListenerAttributes(int32_t listener, _3D_ATTRIBUTES attributes)
{
    return System::FMOD_Studio_System_SetListenerAttributes(this->rawPtr, listener, System::Ref(attributes));
}

RESULT System::getListenerWeight(int32_t listener, float& weight)
{
    return System::FMOD_Studio_System_GetListenerWeight(this->rawPtr, listener, weight);
}

RESULT System::setListenerWeight(int32_t listener, float weight)
{
    return System::FMOD_Studio_System_SetListenerWeight(this->rawPtr, listener, weight);
}

RESULT System::loadBankFile(System::String name, LOAD_BANK_FLAGS flags, System::SharedPtr<Bank>& bank)
{
    bank.reset();
    IntPtr raw = 0;
    RESULT result = System::FMOD_Studio_System_LoadBankFile(this->rawPtr, System::Text::Encoding::get_UTF8()->GetBytes(name + u"\u0000"), flags, raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    bank = System::MakeObject<Bank>(raw);
    return result;
}

RESULT System::loadBankMemory(System::ArrayPtr<uint8_t> buffer, LOAD_BANK_FLAGS flags, System::SharedPtr<Bank>& bank)
{
    bank.reset();
    IntPtr raw = 0;
    RESULT result = System::FMOD_Studio_System_LoadBankMemory(this->rawPtr, buffer, buffer->get_Length(), FMOD::Studio::LOAD_MEMORY_MODE::LOAD_MEMORY, flags, raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    bank = System::MakeObject<Bank>(raw);
    return result;
}

RESULT System::loadBankCustom(BANK_INFO info, LOAD_BANK_FLAGS flags, System::SharedPtr<Bank>& bank)
{
    bank.reset();
    info.size = System::Runtime::InteropServices::Marshal::SizeOf<BANK_INFO>(info);
    IntPtr raw = 0;
    RESULT result = System::FMOD_Studio_System_LoadBankCustom(this->rawPtr, System::Ref(info), flags, raw);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    bank = System::MakeObject<Bank>(raw);
    return result;
}

RESULT System::unloadAll()
{
    return System::FMOD_Studio_System_UnloadAll(this->rawPtr);
}

RESULT System::flushCommands()
{
    return System::FMOD_Studio_System_FlushCommands(this->rawPtr);
}

RESULT System::flushSampleLoading()
{
    return System::FMOD_Studio_System_FlushSampleLoading(this->rawPtr);
}

RESULT System::startCommandCapture(System::String path, COMMANDCAPTURE_FLAGS flags)
{
    return System::FMOD_Studio_System_StartCommandCapture(this->rawPtr, System::Text::Encoding::get_UTF8()->GetBytes(path + u"\u0000"), flags);
}

RESULT System::stopCommandCapture()
{
    return System::FMOD_Studio_System_StopCommandCapture(this->rawPtr);
}

RESULT System::loadCommandReplay(System::String path, COMMANDREPLAY_FLAGS flags, System::SharedPtr<CommandReplay>& replay)
{
    replay.reset();
    IntPtr raw = 0;
    RESULT result = System::FMOD_Studio_System_LoadCommandReplay(this->rawPtr, System::Text::Encoding::get_UTF8()->GetBytes(path + u"\u0000"), flags, raw);
    if (result == FMOD::RESULT::OK)
    {
        replay = System::MakeObject<CommandReplay>(raw);
    }
    return result;
}

RESULT System::getBankCount(int32_t& count)
{
    return System::FMOD_Studio_System_GetBankCount(this->rawPtr, count);
}

RESULT System::getBankList(System::ArrayPtr<System::SharedPtr<Bank>>& array)
{
    array.reset();
    int32_t num;
    RESULT result = System::FMOD_Studio_System_GetBankCount(this->rawPtr, num);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    if (num == 0)
    {
        array = System::MakeArray<System::SharedPtr<FMOD::Studio::Bank>>(0);
        return result;
    }
    System::ArrayPtr<IntPtr> array2 = System::MakeArray<IntPtr>(num, IntPtrZero);
    int32_t num2;
    result = System::FMOD_Studio_System_GetBankList(this->rawPtr, array2, num, num2);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    if (num2 > num)
    {
        num2 = num;
    }
    array = System::MakeArray<System::SharedPtr<FMOD::Studio::Bank>>(num2);
    for (int32_t i = 0; i < num2; i++)
    {
        array[i] = System::MakeObject<Bank>(array2[i]);
    }
    return FMOD::RESULT::OK;
}

RESULT System::getCPUUsage(CPU_USAGE& usage)
{
    return System::FMOD_Studio_System_GetCPUUsage(this->rawPtr, usage);
}

RESULT System::getBufferUsage(BUFFER_USAGE& usage)
{
    return System::FMOD_Studio_System_GetBufferUsage(this->rawPtr, usage);
}

RESULT System::resetBufferUsage()
{
    return System::FMOD_Studio_System_ResetBufferUsage(this->rawPtr);
}

RESULT System::setCallback(SYSTEM_CALLBACK callback, SYSTEM_CALLBACK_TYPE callbackmask /* = FMOD::Studio::SYSTEM_CALLBACK_TYPE::ALL*/)
{
    return System::FMOD_Studio_System_SetCallback(this->rawPtr, callback, callbackmask);
}

RESULT System::getUserData(IntPtr& userdata)
{
    return System::FMOD_Studio_System_GetUserData(this->rawPtr, userdata);
}

RESULT System::setUserData(IntPtr userdata)
{
    return System::FMOD_Studio_System_SetUserData(this->rawPtr, userdata);
}

RESULT System::FMOD_Studio_System_Create(IntPtr& studiosystem, uint32_t headerversion)
{
}

bool System::FMOD_Studio_System_IsValid(IntPtr studiosystem)
{
}

RESULT System::FMOD_Studio_System_SetAdvancedSettings(IntPtr studiosystem, ADVANCEDSETTINGS& settings)
{
}

RESULT System::FMOD_Studio_System_GetAdvancedSettings(IntPtr studiosystem, ADVANCEDSETTINGS& settings)
{
}

RESULT System::FMOD_Studio_System_Initialize(IntPtr studiosystem, int32_t maxchannels, INITFLAGS studioFlags, INITFLAGS flags, IntPtr extradriverdata)
{
}

RESULT System::FMOD_Studio_System_Release(IntPtr studiosystem)
{
}

RESULT System::FMOD_Studio_System_Update(IntPtr studiosystem)
{
}

RESULT System::FMOD_Studio_System_GetLowLevelSystem(IntPtr studiosystem, IntPtr& system)
{
}

RESULT System::FMOD_Studio_System_GetEvent(IntPtr studiosystem, System::ArrayPtr<uint8_t> path, IntPtr& description)
{
}

RESULT System::FMOD_Studio_System_GetBus(IntPtr studiosystem, System::ArrayPtr<uint8_t> path, IntPtr& bus)
{
}

RESULT System::FMOD_Studio_System_GetVCA(IntPtr studiosystem, System::ArrayPtr<uint8_t> path, IntPtr& vca)
{
}

RESULT System::FMOD_Studio_System_GetBank(IntPtr studiosystem, System::ArrayPtr<uint8_t> path, IntPtr& bank)
{
}

RESULT System::FMOD_Studio_System_GetEventByID(IntPtr studiosystem, System::Guid& guid, IntPtr& description)
{
}

RESULT System::FMOD_Studio_System_GetBusByID(IntPtr studiosystem, System::Guid& guid, IntPtr& bus)
{
}

RESULT System::FMOD_Studio_System_GetVCAByID(IntPtr studiosystem, System::Guid& guid, IntPtr& vca)
{
}

RESULT System::FMOD_Studio_System_GetBankByID(IntPtr studiosystem, System::Guid& guid, IntPtr& bank)
{
}

RESULT System::FMOD_Studio_System_GetSoundInfo(IntPtr studiosystem, System::ArrayPtr<uint8_t> key, SOUND_INFO_INTERNAL& info)
{
}

RESULT System::FMOD_Studio_System_LookupID(IntPtr studiosystem, System::ArrayPtr<uint8_t> path, System::Guid& guid)
{
}

RESULT System::FMOD_Studio_System_LookupPath(IntPtr studiosystem, System::Guid& guid, System::ArrayPtr<uint8_t> path, int32_t size, int32_t& retrieved)
{
}

RESULT System::FMOD_Studio_System_GetNumListeners(IntPtr studiosystem, int32_t& numlisteners)
{
}

RESULT System::FMOD_Studio_System_SetNumListeners(IntPtr studiosystem, int32_t numlisteners)
{
}

RESULT System::FMOD_Studio_System_GetListenerAttributes(IntPtr studiosystem, int32_t listener, _3D_ATTRIBUTES& attributes)
{
}

RESULT System::FMOD_Studio_System_SetListenerAttributes(IntPtr studiosystem, int32_t listener, _3D_ATTRIBUTES& attributes)
{
}

RESULT System::FMOD_Studio_System_GetListenerWeight(IntPtr studiosystem, int32_t listener, float& weight)
{
}

RESULT System::FMOD_Studio_System_SetListenerWeight(IntPtr studiosystem, int32_t listener, float weight)
{
}

RESULT System::FMOD_Studio_System_LoadBankFile(IntPtr studiosystem, System::ArrayPtr<uint8_t> filename, LOAD_BANK_FLAGS flags, IntPtr& bank)
{
}

RESULT System::FMOD_Studio_System_LoadBankMemory(IntPtr studiosystem, System::ArrayPtr<uint8_t> buffer, int32_t length, LOAD_MEMORY_MODE mode, LOAD_BANK_FLAGS flags, IntPtr& bank)
{
}

RESULT System::FMOD_Studio_System_LoadBankCustom(IntPtr studiosystem, BANK_INFO& info, LOAD_BANK_FLAGS flags, IntPtr& bank)
{
}

RESULT System::FMOD_Studio_System_UnloadAll(IntPtr studiosystem)
{
}

RESULT System::FMOD_Studio_System_FlushCommands(IntPtr studiosystem)
{
}

RESULT System::FMOD_Studio_System_FlushSampleLoading(IntPtr studiosystem)
{
}

RESULT System::FMOD_Studio_System_StartCommandCapture(IntPtr studiosystem, System::ArrayPtr<uint8_t> path, COMMANDCAPTURE_FLAGS flags)
{
}

RESULT System::FMOD_Studio_System_StopCommandCapture(IntPtr studiosystem)
{
}

RESULT System::FMOD_Studio_System_LoadCommandReplay(IntPtr studiosystem, System::ArrayPtr<uint8_t> path, COMMANDREPLAY_FLAGS flags, IntPtr& commandReplay)
{
}

RESULT System::FMOD_Studio_System_GetBankCount(IntPtr studiosystem, int32_t& count)
{
}

RESULT System::FMOD_Studio_System_GetBankList(IntPtr studiosystem, System::ArrayPtr<IntPtr> array, int32_t capacity, int32_t& count)
{
}

RESULT System::FMOD_Studio_System_GetCPUUsage(IntPtr studiosystem, CPU_USAGE& usage)
{
}

RESULT System::FMOD_Studio_System_GetBufferUsage(IntPtr studiosystem, BUFFER_USAGE& usage)
{
}

RESULT System::FMOD_Studio_System_ResetBufferUsage(IntPtr studiosystem)
{
}

RESULT System::FMOD_Studio_System_SetCallback(IntPtr studiosystem, SYSTEM_CALLBACK callback, SYSTEM_CALLBACK_TYPE callbackmask)
{
}

RESULT System::FMOD_Studio_System_GetUserData(IntPtr studiosystem, IntPtr& userdata)
{
}

RESULT System::FMOD_Studio_System_SetUserData(IntPtr studiosystem, IntPtr userdata)
{
}

System::System(IntPtr raw) : HandleBase(raw)
{
}

bool System::isValidInternal()
{
    return System::FMOD_Studio_System_IsValid(this->rawPtr);
}

} // namespace Studio
} // namespace FMOD
