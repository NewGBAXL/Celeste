#include "FMOD/Studio/Bank.h"

#include <system/text/encoding.h>
#include <system/guid.h>

#include "FMOD/Studio/VCA.h"
#include "FMOD/Studio/LOADING_STATE.h"
#include "FMOD/Studio/EventDescription.h"
#include "FMOD/Studio/Bus.h"
#include "FMOD/RESULT.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(1740500014u, ::FMOD::Studio::Bank, ThisTypeBaseTypesInfo);

RESULT Bank::getID(System::Guid& id)
{
    return Bank::FMOD_Studio_Bank_GetID(this->rawPtr, id);
}

RESULT Bank::getPath(System::String& path)
{
    path.reset();
    System::ArrayPtr<uint8_t> array = System::MakeArray<uint8_t>(256, 0);
    int32_t num = 0;
    RESULT result = Bank::FMOD_Studio_Bank_GetPath(this->rawPtr, array, array->get_Length(), num);
    if (result == FMOD::RESULT::ERR_TRUNCATED)
    {
        array = System::MakeArray<uint8_t>(num, 0);
        result = Bank::FMOD_Studio_Bank_GetPath(this->rawPtr, array, array->get_Length(), num);
    }
    if (result == FMOD::RESULT::OK)
    {
        path = System::Text::Encoding::get_UTF8()->GetString(array, 0, num - 1);
    }
    return result;
}

RESULT Bank::unload()
{
    RESULT result = Bank::FMOD_Studio_Bank_Unload(this->rawPtr);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    this->rawPtr = IntPtrZero;
    return FMOD::RESULT::OK;
}

RESULT Bank::loadSampleData()
{
    return Bank::FMOD_Studio_Bank_LoadSampleData(this->rawPtr);
}

RESULT Bank::unloadSampleData()
{
    return Bank::FMOD_Studio_Bank_UnloadSampleData(this->rawPtr);
}

RESULT Bank::getLoadingState(LOADING_STATE& state)
{
    return Bank::FMOD_Studio_Bank_GetLoadingState(this->rawPtr, state);
}

RESULT Bank::getSampleLoadingState(LOADING_STATE& state)
{
    return Bank::FMOD_Studio_Bank_GetSampleLoadingState(this->rawPtr, state);
}

RESULT Bank::getStringCount(int32_t& count)
{
    return Bank::FMOD_Studio_Bank_GetStringCount(this->rawPtr, count);
}

RESULT Bank::getStringInfo(int32_t index, System::Guid& id, System::String& path)
{
    path.reset();
    System::ArrayPtr<uint8_t> array = System::MakeArray<uint8_t>(256, 0);
    int32_t num = 0;
    RESULT result = Bank::FMOD_Studio_Bank_GetStringInfo(this->rawPtr, index, id, array, array->get_Length(), num);
    if (result == FMOD::RESULT::ERR_TRUNCATED)
    {
        array = System::MakeArray<uint8_t>(num, 0);
        result = Bank::FMOD_Studio_Bank_GetStringInfo(this->rawPtr, index, id, array, array->get_Length(), num);
    }
    if (result == FMOD::RESULT::OK)
    {
        path = System::Text::Encoding::get_UTF8()->GetString(array, 0, num - 1);
    }
    return FMOD::RESULT::OK;
}

RESULT Bank::getEventCount(int32_t& count)
{
    return Bank::FMOD_Studio_Bank_GetEventCount(this->rawPtr, count);
}

RESULT Bank::getEventList(System::ArrayPtr<System::SharedPtr<EventDescription>>& array)
{
    array.reset();
    int32_t num;
    RESULT result = Bank::FMOD_Studio_Bank_GetEventCount(this->rawPtr, num);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    if (num == 0)
    {
        array = System::MakeArray<System::SharedPtr<FMOD::Studio::EventDescription>>(0);
        return result;
    }
    System::ArrayPtr<IntPtr> array2 = System::MakeArray<IntPtr>(num, IntPtrZero);
    int32_t num2;
    result = Bank::FMOD_Studio_Bank_GetEventList(this->rawPtr, array2, num, num2);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    if (num2 > num)
    {
        num2 = num;
    }
    array = System::MakeArray<System::SharedPtr<FMOD::Studio::EventDescription>>(num2);
    for (int32_t i = 0; i < num2; i++)
    {
        array[i] = System::MakeObject<EventDescription>(array2[i]);
    }
    return FMOD::RESULT::OK;
}

RESULT Bank::getBusCount(int32_t& count)
{
    return Bank::FMOD_Studio_Bank_GetBusCount(this->rawPtr, count);
}

RESULT Bank::getBusList(System::ArrayPtr<System::SharedPtr<Bus>>& array)
{
    array.reset();
    int32_t num;
    RESULT result = Bank::FMOD_Studio_Bank_GetBusCount(this->rawPtr, num);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    if (num == 0)
    {
        array = System::MakeArray<System::SharedPtr<FMOD::Studio::Bus>>(0);
        return result;
    }
    System::ArrayPtr<IntPtr> array2 = System::MakeArray<IntPtr>(num, IntPtrZero);
    int32_t num2;
    result = Bank::FMOD_Studio_Bank_GetBusList(this->rawPtr, array2, num, num2);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    if (num2 > num)
    {
        num2 = num;
    }
    array = System::MakeArray<System::SharedPtr<FMOD::Studio::Bus>>(num2);
    for (int32_t i = 0; i < num2; i++)
    {
        array[i] = System::MakeObject<Bus>(array2[i]);
    }
    return FMOD::RESULT::OK;
}

RESULT Bank::getVCACount(int32_t& count)
{
    return Bank::FMOD_Studio_Bank_GetVCACount(this->rawPtr, count);
}

RESULT Bank::getVCAList(System::ArrayPtr<System::SharedPtr<VCA>>& array)
{
    array.reset();
    int32_t num;
    RESULT result = Bank::FMOD_Studio_Bank_GetVCACount(this->rawPtr, num);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    if (num == 0)
    {
        array = System::MakeArray<System::SharedPtr<FMOD::Studio::VCA>>(0);
        return result;
    }
    System::ArrayPtr<IntPtr> array2 = System::MakeArray<IntPtr>(num, IntPtrZero);
    int32_t num2;
    result = Bank::FMOD_Studio_Bank_GetVCAList(this->rawPtr, array2, num, num2);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    if (num2 > num)
    {
        num2 = num;
    }
    array = System::MakeArray<System::SharedPtr<FMOD::Studio::VCA>>(num2);
    for (int32_t i = 0; i < num2; i++)
    {
        array[i] = System::MakeObject<VCA>(array2[i]);
    }
    return FMOD::RESULT::OK;
}

RESULT Bank::getUserData(IntPtr& userdata)
{
    return Bank::FMOD_Studio_Bank_GetUserData(this->rawPtr, userdata);
}

RESULT Bank::setUserData(IntPtr userdata)
{
    return Bank::FMOD_Studio_Bank_SetUserData(this->rawPtr, userdata);
}

bool Bank::FMOD_Studio_Bank_IsValid(IntPtr bank)
{
}

RESULT Bank::FMOD_Studio_Bank_GetID(IntPtr bank, System::Guid& id)
{
}

RESULT Bank::FMOD_Studio_Bank_GetPath(IntPtr bank, System::ArrayPtr<uint8_t> path, int32_t size, int32_t& retrieved)
{
}

RESULT Bank::FMOD_Studio_Bank_Unload(IntPtr bank)
{
}

RESULT Bank::FMOD_Studio_Bank_LoadSampleData(IntPtr bank)
{
}

RESULT Bank::FMOD_Studio_Bank_UnloadSampleData(IntPtr bank)
{
}

RESULT Bank::FMOD_Studio_Bank_GetLoadingState(IntPtr bank, LOADING_STATE& state)
{
}

RESULT Bank::FMOD_Studio_Bank_GetSampleLoadingState(IntPtr bank, LOADING_STATE& state)
{
}

RESULT Bank::FMOD_Studio_Bank_GetStringCount(IntPtr bank, int32_t& count)
{
}

RESULT Bank::FMOD_Studio_Bank_GetStringInfo(IntPtr bank, int32_t index, System::Guid& id, System::ArrayPtr<uint8_t> path, int32_t size, int32_t& retrieved)
{
}

RESULT Bank::FMOD_Studio_Bank_GetEventCount(IntPtr bank, int32_t& count)
{
}

RESULT Bank::FMOD_Studio_Bank_GetEventList(IntPtr bank, System::ArrayPtr<IntPtr> array, int32_t capacity, int32_t& count)
{
}

RESULT Bank::FMOD_Studio_Bank_GetBusCount(IntPtr bank, int32_t& count)
{
}

RESULT Bank::FMOD_Studio_Bank_GetBusList(IntPtr bank, System::ArrayPtr<IntPtr> array, int32_t capacity, int32_t& count)
{
}

RESULT Bank::FMOD_Studio_Bank_GetVCACount(IntPtr bank, int32_t& count)
{
}

RESULT Bank::FMOD_Studio_Bank_GetVCAList(IntPtr bank, System::ArrayPtr<IntPtr> array, int32_t capacity, int32_t& count)
{
}

RESULT Bank::FMOD_Studio_Bank_GetUserData(IntPtr studiosystem, IntPtr& userdata)
{
}

RESULT Bank::FMOD_Studio_Bank_SetUserData(IntPtr studiosystem, IntPtr userdata)
{
}

Bank::Bank(IntPtr raw) : HandleBase(raw)
{
}

bool Bank::isValidInternal()
{
    return Bank::FMOD_Studio_Bank_IsValid(this->rawPtr);
}

} // namespace Studio
} // namespace FMOD
